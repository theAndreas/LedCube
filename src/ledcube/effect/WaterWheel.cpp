// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/WaterWheel.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/attributes.h>

#include "ledcube/Frame.h"
#include "ledcube/graphics/draw.h"
#include "ledcube/math/sine.h"

namespace ledcube {
namespace {

using Settings = internal::WaterWheelSettings;

// The wheel stands upright along x, 2 voxels thick, from x 1 to 6: its paddles
// end on a circle of this diameter.
constexpr uint8_t kDiameter{5u};
constexpr uint8_t kNearSide{3u};
constexpr uint8_t kFarSide{4u};
// Half of its paddles, as each lies opposite another.
constexpr uint8_t kPairsOfPaddles{3u};

// The rows of the water along y: 4 of them.
constexpr uint8_t kFirstRow{2u};
constexpr uint8_t kLastRow{5u};

// Every fourth voxel of the water is a gap, so that it is seen to run.
constexpr uint8_t kSpacing{4u};

// The way of the water: along the ceiling, down at the far side, and back along
// the floor.
constexpr uint8_t kEndOfTheCeiling{kLedsPerSide};
constexpr uint8_t kEndOfTheFall{kEndOfTheCeiling + kLedsPerSide - 2u};
constexpr uint8_t kWay{kEndOfTheFall + kLedsPerSide};

// The voxel `along` the way of the water, in the first row.
Voxel OnTheWay(uint8_t along) {
  if (along < kEndOfTheCeiling) {
    return Voxel{along, kFirstRow, kLastCoordinate};
  }
  if (along < kEndOfTheFall) {
    return Voxel{kLastCoordinate, kFirstRow,
                 static_cast<uint8_t>(kEndOfTheFall - along)};
  }
  return Voxel{static_cast<uint8_t>((kWay - 1u) - along), kFirstRow, 0u};
}

void DrawTheWater(Frame& frame, uint8_t step) {
  for (uint8_t along{0u}; along < kWay; along++) {
    // The gaps run on with the water.
    auto const from_the_gap{static_cast<uint8_t>((along - step) % kSpacing)};
    Voxel const first{OnTheWay(along)};
    for (uint8_t y{kFirstRow}; (from_the_gap != 0u) && (y <= kLastRow); y++) {
      frame.SetVoxel(first.x, y, first.z);
    }
  }
}

// Draws the paddle at `angle` and the one opposite, at `y`.
void DrawPaddles(Frame& frame, uint8_t angle, uint8_t y) {
  auto const opposite{static_cast<uint8_t>(angle + kHalfTurn)};
  Voxel const from{ToCoordinateOnACircle(Cosine(angle), kDiameter), y,
                   ToCoordinateOnACircle(Sine(angle), kDiameter)};
  Voxel const to{ToCoordinateOnACircle(Cosine(opposite), kDiameter), y,
                 ToCoordinateOnACircle(Sine(opposite), kDiameter)};
  // Cannot fail: the wheel lies within the cube.
  utl::Discard(DrawLine(frame, from, to));
}

}  // namespace

WaterWheel::WaterWheel(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void WaterWheel::Step() { step_++; }

void WaterWheel::Draw(Frame& frame) const {
  frame.ClearVoxels();
  DrawTheWater(frame, step_);
  // Down where the water falls: against the angle from x toward z.
  auto const turned{static_cast<uint8_t>((2 * kHalfTurn) -
                                         (step_ * Settings::kAnglePerStep))};
  for (uint8_t paddle{0u}; paddle < kPairsOfPaddles; paddle++) {
    auto const apart{
        static_cast<uint8_t>((paddle * kHalfTurn) / kPairsOfPaddles)};
    auto const angle{static_cast<uint8_t>(turned + apart)};
    DrawPaddles(frame, angle, kNearSide);
    DrawPaddles(frame, angle, kFarSide);
  }
}

}  // namespace ledcube
