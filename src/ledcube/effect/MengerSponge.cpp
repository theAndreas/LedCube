// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/MengerSponge.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/attributes.h>
#include <utl/bit.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/columns.h"
#include "ledcube/effect/progress.h"

namespace ledcube {
namespace {

using Settings = internal::MengerSpongeSettings;

using internal::Movement;
using internal::StepsInto;
using utl::Bit;

// The coordinates that lie in the middle of three parts, a bit each: of the
// parts of the whole side, and of those of its outer parts.
constexpr uint8_t kMiddleOfTheSide{0x18u};
constexpr uint8_t kMiddlesOfTheOuterParts{0x42u};

// A cut goes on by a voxel a step.
constexpr uint8_t kCutsPerLevel{3u};
constexpr uint8_t kLevels{2u};
constexpr uint8_t kCutSteps{kLevels * kCutsPerLevel * kLedsPerSide};

constexpr Movement kCut{0u, kCutSteps};
constexpr uint8_t kInsideOut{kCutSteps + Settings::kSpongeSteps};
constexpr Movement kDrawOut{kInsideOut + Settings::kTunnelSteps, kCutSteps};
constexpr Movement kFill{kDrawOut.start + kCutSteps, kLedsPerSide};
constexpr uint8_t kSteps{kFill.start + kLedsPerSide + Settings::kWholeSteps};
static_assert(((2u * kCutSteps) + Settings::kSpongeSteps +
               Settings::kTunnelSteps + kLedsPerSide + Settings::kWholeSteps) <=
                  UINT8_MAX,
              "a round that its counter counts");

// The cuts of a level: the coordinates they go through, a bit each, and how far
// they have come, in voxels, along one axis after another.
struct Cuts {
  uint8_t middles;
  uint8_t cut;
};

void LightTunnels(Frame& frame, Cuts cuts) {
  uint8_t const along_x{
      internal::LowestLayers(StepsInto(cuts.cut, Movement{0u, kLedsPerSide}))};
  uint8_t const along_y{internal::LowestLayers(
      StepsInto(cuts.cut, Movement{kLedsPerSide, kLedsPerSide}))};
  uint8_t const along_z{internal::LowestLayers(
      StepsInto(cuts.cut, Movement{2u * kLedsPerSide, kLedsPerSide}))};
  for (uint8_t a{0u}; a < kLedsPerSide; a++) {
    for (uint8_t b{0u}; b < kLedsPerSide; b++) {
      bool const is_in{Bit<uint8_t>::ReadBit(cuts.middles, a) &&
                       Bit<uint8_t>::ReadBit(cuts.middles, b)};
      if (is_in) {
        frame.SetVoxelsX(
            a, b, Bit<uint8_t>::Combine(frame.GetVoxelsX(a, b), along_x));
        frame.SetVoxelsY(
            a, b, Bit<uint8_t>::Combine(frame.GetVoxelsY(a, b), along_y));
        frame.SetVoxelsZ(
            a, b, Bit<uint8_t>::Combine(frame.GetVoxelsZ(a, b), along_z));
      }
    }
  }
}

void TurnInsideOut(Frame& frame) {
  for (uint8_t z{0u}; z < kLedsPerSide; z++) {
    for (uint8_t y{0u}; y < kLedsPerSide; y++) {
      frame.SetVoxelsX(y, z, Bit<uint8_t>::Invert(frame.GetVoxelsX(y, z)));
    }
  }
}

}  // namespace

MengerSponge::MengerSponge(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void MengerSponge::Step() {
  step_++;
  if (step_ == kSteps) {
    step_ = 0u;
  }
}

void MengerSponge::Draw(Frame& frame) const {
  frame.ClearVoxels();
  auto const cut{static_cast<uint8_t>(StepsInto(step_, kCut) -
                                      StepsInto(step_, kDrawOut))};
  constexpr uint8_t kFirstLevel{kCutsPerLevel * kLedsPerSide};
  LightTunnels(frame, Cuts{kMiddleOfTheSide, cut});
  uint8_t const next{
      internal::StepsSinceStartOf(Movement{kFirstLevel, kFirstLevel}, cut)};
  LightTunnels(frame, Cuts{kMiddlesOfTheOuterParts, next});
  if (step_ < kInsideOut) {
    TurnInsideOut(frame);
  }
  uint8_t const filled{StepsInto(step_, kFill)};
  for (uint8_t z{0u}; z < filled; z++) {
    // Cannot fail: the layer lies within the cube.
    utl::Discard(frame.SetPlane(Plane{Axis::kZ, z}));
  }
}

}  // namespace ledcube
