// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Dandelion.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/attributes.h>
#include <utl/bit.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/progress.h"
#include "ledcube/effect/random.h"
#include "ledcube/graphics/draw.h"
#include "ledcube/graphics/point.h"

namespace ledcube {
namespace {

using internal::kSeeds;
using internal::Point;
using Settings = internal::DandelionSettings;

constexpr uint8_t kStemLayers{4u};
constexpr uint8_t kHeartStart{(kLedsPerSide / 2u) - 1u};

/*
 * The ball, in half voxels from its center, which lies between two voxels along
 * each axis: for each of the eight directions of the signs three seeds far out
 * along one axis, and one between them.
 */
constexpr uint8_t kSigns{8u};
constexpr uint8_t kFar{5u};
constexpr uint8_t kNear{1u};
constexpr uint8_t kBetween{3u};

// The seeds go in steps of so many through their numbers: odd, so that each
// goes once.
constexpr uint8_t kSeedsApart{11u};
static_assert((kSeedsApart % 2u) == 1u, "each of the 32 seeds goes once");

// The coordinate `half_voxels` above or below the middle of the cube.
constexpr uint8_t Beside(uint8_t half_voxels, bool above) {
  return static_cast<uint8_t>((above ? (kLastCoordinate + half_voxels)
                                     : (kLastCoordinate - half_voxels)) /
                              2);
}

// Where the seed of number `seed` sits, 0 to 31.
Voxel PlaceOf(uint8_t seed) {
  auto const signs{static_cast<uint8_t>(seed % kSigns)};
  auto const group{static_cast<uint8_t>(seed / kSigns)};
  Point point{};
  for (uint_fast8_t i{0u}; i < internal::kAxes; i++) {
    auto const axis{static_cast<uint8_t>(i)};
    uint8_t const along{(group == axis) ? kFar : kNear};
    uint8_t const half_voxels{(group == internal::kAxes) ? kBetween : along};
    point[axis] = Beside(half_voxels, utl::Bit<uint8_t>::ReadBit(signs, axis));
  }
  // The ball lies a layer above the middle of the cube.
  return Voxel{point[0u], point[1u], static_cast<uint8_t>(point[2u] + 1u)};
}

void DrawPlant(Frame& frame) {
  for (uint_fast8_t z{0u}; z < kStemLayers; z++) {
    frame.SetVoxel(kHeartStart, kHeartStart, static_cast<uint8_t>(z));
  }
  // Cannot fail: both corners lie within the cube.
  utl::Discard(
      DrawBox(frame, Voxel{kHeartStart, kHeartStart, kStemLayers},
              Voxel{kHeartStart + 1u, kHeartStart + 1u, kStemLayers + 1u},
              BoxStyle::kFilled));
}

// Lights the seed that sat at `start`, `flown` steps after the wind took it,
// where it is within the cube.
void DrawSeed(Frame& frame, Voxel start, uint8_t flown) {
  auto const on{static_cast<uint8_t>(flown / Settings::kStepsPerVoxel)};
  auto const up{static_cast<uint8_t>(flown / Settings::kStepsPerLayer)};
  Voxel const now{start.x, static_cast<uint8_t>(start.y + on),
                  static_cast<uint8_t>(start.z + up)};
  if (internal::IsInside(now)) {
    frame.SetVoxel(now.x, now.y, now.z);
  }
}

}  // namespace

Dandelion::Dandelion(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void Dandelion::Step() {
  if (IsDone()) {
    return;
  }
  if (step_ == 0u) {
    first_ = internal::DrawnBelow(kSeeds);
  }
  step_++;
}

void Dandelion::Draw(Frame& frame) const {
  frame.ClearVoxels();
  DrawPlant(frame);
  for (uint_fast8_t turn{0u}; turn < kSeeds; turn++) {
    auto const seed{
        static_cast<uint8_t>((first_ + (turn * kSeedsApart)) % kSeeds)};
    auto const taken{static_cast<uint8_t>(
        Settings::kCalmSteps + (turn * Settings::kStepsBetweenSeeds))};
    uint8_t const flown{internal::StepsInto(
        step_, internal::Movement{taken, Settings::kFlightSteps})};
    DrawSeed(frame, PlaceOf(seed), flown);
  }
}

}  // namespace ledcube
