// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/ConveyorBelt.h"

#include <stdint.h>
#include <utl/min_max.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/progress.h"

namespace ledcube {
namespace {

using Settings = internal::ConveyorBeltSettings;

using internal::Movement;
using internal::StepsInto;

/*
 * The belt from the side: a loop from x 0 to 5 and from layer 1 to 3, so many
 * voxels round, of which one in as many as lie between two boxes is a dark
 * seam.
 */
constexpr uint8_t kBeltLength{6u};
constexpr uint8_t kBottom{1u};
constexpr uint8_t kTop{3u};
constexpr uint8_t kLoop{(2u * kBeltLength) + 2u};
constexpr uint8_t kVoxelsPerBox{kBeltLength + 1u};
constexpr uint8_t kRound{kVoxelsPerBox * Settings::kStepsPerVoxel};
static_assert((kLoop % kVoxelsPerBox) == 0u,
              "seams that are where they were when the next box comes");

// The belt is 4 voxels wide, and a box 2 each way in its middle.
constexpr uint8_t kSide{2u};
constexpr uint8_t kOtherSide{5u};
constexpr uint8_t kBox{3u};
constexpr uint8_t kBoxSize{2u};

// A box falls from above the cube onto the belt, and at the belt's end, when
// the next one comes, out of the cube: twice as long and four times as far.
constexpr uint8_t kBoxes{2u};
constexpr uint8_t kFallsBy{kLedsPerSide - (kTop + 1u)};
constexpr Movement kOnto{0u, Settings::kFallSteps};
constexpr Movement kOff{kRound, 2u * Settings::kFallSteps};
static_assert((kOff.start + kOff.steps) <= (kBoxes * kRound),
              "a box that is gone when the second after it comes");
static_assert((kBoxes * kRound) <= UINT8_MAX,
              "a box whose age its counter counts");

// The place of a voxel of the belt, from the side.
struct Place {
  uint8_t x;
  uint8_t z;
};

// Where voxel `i` of the loop is: along the top toward x 5, down the end, back
// along the bottom, and up again at x 0.
Place PlaceOf(uint8_t i) {
  constexpr uint8_t kLast{kLoop - 1u};
  if (i < kBeltLength) {
    return Place{i, kTop};
  }
  if (i == kBeltLength) {
    return Place{kBeltLength - 1u, kTop - 1u};
  }
  if (i == kLast) {
    return Place{0u, kTop - 1u};
  }
  return Place{static_cast<uint8_t>((kLast - 1u) - i), kBottom};
}

void DrawBelt(Frame& frame, uint8_t run) {
  for (uint8_t i{0u}; i < kLoop; i++) {
    bool const is_seam{(i % kVoxelsPerBox) == 0u};
    if (!is_seam) {
      Place const place{PlaceOf(static_cast<uint8_t>((i + run) % kLoop))};
      for (uint8_t y{kSide}; y <= kOtherSide; y++) {
        frame.SetVoxel(place.x, y, place.z);
      }
    }
  }
}

// How many layers a box falls within `steps`, ever faster.
constexpr uint8_t FallenWithin(uint8_t steps) {
  return static_cast<uint8_t>((kFallsBy * (steps * steps)) /
                              (Settings::kFallSteps * Settings::kFallSteps));
}

// Draws a box, `age` steps after it began to fall onto the belt.
void DrawRidingBox(Frame& frame, uint8_t age) {
  uint8_t const onto{FallenWithin(StepsInto(age, kOnto))};
  uint8_t const off{FallenWithin(StepsInto(age, kOff))};
  auto const fallen{static_cast<uint8_t>(onto + off)};
  uint8_t const run{utl::Min(age, kRound)};
  // It rides along with the belt once this has run by a voxel.
  auto const ridden{static_cast<uint8_t>(run / Settings::kStepsPerVoxel)};
  uint8_t const x{(ridden > 0u) ? static_cast<uint8_t>(ridden - 1u)
                                : uint8_t{0u}};
  for (uint8_t up{0u}; up < kBoxSize; up++) {
    auto const from{static_cast<uint8_t>(kLedsPerSide + up)};
    // Its layer is counted from below, so that it wraps beyond the cube where
    // the box is out of it.
    auto const z{static_cast<uint8_t>(from - fallen)};
    if (z < kLedsPerSide) {
      for (uint8_t i{0u}; i < (kBoxSize * kBoxSize); i++) {
        frame.SetVoxel(static_cast<uint8_t>(x + (i % kBoxSize)),
                       static_cast<uint8_t>(kBox + (i / kBoxSize)), z);
      }
    }
  }
}

}  // namespace

ConveyorBelt::ConveyorBelt(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void ConveyorBelt::Step() {
  step_++;
  if (step_ == kRound) {
    step_ = 0u;
  }
}

void ConveyorBelt::Draw(Frame& frame) const {
  frame.ClearVoxels();
  DrawBelt(frame, static_cast<uint8_t>(step_ / Settings::kStepsPerVoxel));
  DrawRidingBox(frame, step_);
  DrawRidingBox(frame, static_cast<uint8_t>(step_ + kRound));
}

}  // namespace ledcube
