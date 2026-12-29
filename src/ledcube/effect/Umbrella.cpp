// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Umbrella.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/attributes.h>
#include <utl/limits.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/progress.h"
#include "ledcube/graphics/draw.h"
#include "ledcube/math/sine.h"
#include "ledcube/math/turn.h"

namespace ledcube {
namespace {

using Settings = internal::UmbrellaSettings;

constexpr uint8_t kMoving{Settings::kMovingSteps};
constexpr uint8_t kClosingStart{Settings::kClosedSteps + kMoving +
                                Settings::kOpenSteps};
constexpr uint16_t kStepsPerRound{Settings::kClosedSteps + (2u * kMoving) +
                                  Settings::kOpenSteps};
static_assert(kStepsPerRound <= utl::numeric_limits<uint8_t>::Max(),
              "a round whose steps fit their counter");

// Places are in eighths of half a voxel from the center, fine enough to turn
// them.
constexpr int16_t kParts{8};
constexpr int16_t kWidth{kLedsPerSide * kParts};

constexpr uint8_t kRibs{8u};
constexpr uint8_t kAnglePerRib{(2u * kHalfTurn) / kRibs};
constexpr int16_t kRibLength{63};
static_assert(kRibLength < kWidth, "a rib within the cube at any angle");
constexpr uint8_t kPointsPerRib{12u};
// The top of the stick, from which the ribs hang.
constexpr int16_t kTop{kLastCoordinate * kParts};

// The angle between the stick and a rib of the closed umbrella, and by how much
// it is wider open.
constexpr uint8_t kClosedAngle{6u};
constexpr uint8_t kOpening{47u};

// The stick, and the crook it ends in.
constexpr Voxel kFootOfTheStick{4u, 4u, 1u};
constexpr Voxel kTopOfTheStick{4u, 4u, kLastCoordinate};
constexpr Voxel kBottomOfTheCrook{3u, 4u, 0u};
constexpr Voxel kEndOfTheCrook{2u, 4u, 1u};

// The angle between the stick and the ribs at `step`.
uint8_t SpreadAt(uint8_t step) {
  uint8_t const opened{internal::StepsInto(
      step, internal::Movement{Settings::kClosedSteps, kMoving})};
  uint8_t const closed{
      internal::StepsInto(step, internal::Movement{kClosingStart, kMoving})};
  auto const open{static_cast<uint8_t>(opened - closed)};
  return static_cast<uint8_t>(kClosedAngle + ((open * kOpening) / kMoving));
}

// The voxel's coordinate at `place` from the center.
constexpr uint8_t ToVoxelAt(int16_t place) {
  return static_cast<uint8_t>((place + kWidth) / (2 * kParts));
}

// How the ribs stand: their angle to the stick, and that of the first about it.
struct Ribs {
  uint8_t spread;
  uint8_t angle;
};

// Lights the ribs, which hang from the top of the stick.
void DrawRibs(Frame& frame, Ribs ribs) {
  for (uint_fast8_t point{0u}; point <= kPointsPerRib; point++) {
    auto const drop{
        static_cast<int16_t>((point * -kRibLength) / kPointsPerRib)};
    // Hanging from the top: u away from the stick, v upward.
    internal::PlanePoint const down{0, drop};
    internal::PlanePoint const hanging{internal::Turned(down, ribs.spread)};
    uint8_t const z{ToVoxelAt(static_cast<int16_t>(kTop + hanging.v))};
    // From above: out from the stick, and about it to each rib.
    internal::PlanePoint const out{hanging.u, 0};
    for (uint_fast8_t rib{0u}; rib < kRibs; rib++) {
      auto const about{static_cast<uint8_t>(ribs.angle + (rib * kAnglePerRib))};
      internal::PlanePoint const place{internal::Turned(out, about)};
      frame.SetVoxel(ToVoxelAt(place.u), ToVoxelAt(place.v), z);
    }
  }
}

}  // namespace

Umbrella::Umbrella(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void Umbrella::Step() {
  angle_ = static_cast<uint8_t>(angle_ + Settings::kAnglePerStep);
  step_++;
  if (step_ == kStepsPerRound) {
    step_ = 0u;
  }
}

void Umbrella::Draw(Frame& frame) const {
  frame.ClearVoxels();
  // Cannot fail: the stick lies within the cube.
  utl::Discard(
      DrawBox(frame, kFootOfTheStick, kTopOfTheStick, BoxStyle::kFilled));
  frame.SetVoxel(kBottomOfTheCrook.x, kBottomOfTheCrook.y, kBottomOfTheCrook.z);
  frame.SetVoxel(kEndOfTheCrook.x, kEndOfTheCrook.y, kEndOfTheCrook.z);
  DrawRibs(frame, Ribs{SpreadAt(step_), angle_});
}

}  // namespace ledcube
