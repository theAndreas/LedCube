// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Lighthouse.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/attributes.h>

#include "ledcube/Frame.h"
#include "ledcube/graphics/draw.h"
#include "ledcube/math/distance.h"
#include "ledcube/math/sine.h"
#include "ledcube/math/turn.h"

namespace ledcube {
namespace {

using Settings = internal::LighthouseSettings;

constexpr Voxel kFootOfTheTower{3u, 3u, 0u};
constexpr Voxel kTopOfTheTower{4u, 4u, 6u};

/*
 * Places are in eighths of half a voxel from the axis, fine enough to turn
 * them. The beam is as wide to each side as kHalfWidth and a third of the way
 * it has come from the axis: behind the axis it narrows to nothing within the
 * tower.
 */
constexpr int16_t kParts{8};
constexpr int8_t kHalfWidth{6};
constexpr int16_t kWayPerWidth{3};
// The layers it lights, from the lower one on.
constexpr uint8_t kLowestOfTheBeam{5u};

// The sea: where its wave, along the diagonal, is higher than this.
constexpr int8_t kWaveLine{38};
constexpr uint8_t kAnglePerVoxel{(2u * kHalfTurn) / kLedsPerSide};

int16_t FromTheAxis(uint8_t coordinate) {
  return static_cast<int16_t>(internal::HalfVoxelsFromCenter(coordinate) *
                              kParts);
}

// Whether the beam at `angle` lies over the column at `x` and `y` of `column`,
// whose z is not read.
bool IsInTheBeam(Voxel column, uint8_t angle) {
  internal::PlanePoint const place{FromTheAxis(column.x),
                                   FromTheAxis(column.y)};
  // Turned back by the angle, the beam lies along u.
  auto const back{static_cast<uint8_t>((2u * kHalfTurn) - angle)};
  internal::PlanePoint const along{internal::Turned(place, back)};
  auto const width{static_cast<int16_t>(kHalfWidth + (along.u / kWayPerWidth))};
  return (along.v <= width) && (along.v >= -width);
}

// Whether the sea is high at the column at `x` and `y` of `column`.
bool IsAWave(Voxel column, uint8_t phase) {
  auto const angle{
      static_cast<uint8_t>(((column.x + column.y) * kAnglePerVoxel) + phase)};
  return Sine(angle) > kWaveLine;
}

}  // namespace

Lighthouse::Lighthouse(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void Lighthouse::Step() {
  angle_ = static_cast<uint8_t>(angle_ + Settings::kAnglePerStep);
}

void Lighthouse::Draw(Frame& frame) const {
  frame.ClearVoxels();
  // Cannot fail: the tower lies within the cube.
  utl::Discard(
      DrawBox(frame, kFootOfTheTower, kTopOfTheTower, BoxStyle::kFilled));
  for (uint8_t y{0u}; y < kLedsPerSide; y++) {
    for (uint8_t x{0u}; x < kLedsPerSide; x++) {
      Voxel const column{x, y, 0u};
      if (IsAWave(column, angle_)) {
        frame.SetVoxel(x, y, 0u);
      }
      if (IsInTheBeam(column, angle_)) {
        frame.SetVoxel(x, y, kLowestOfTheBeam);
        frame.SetVoxel(x, y, kLowestOfTheBeam + 1u);
      }
    }
  }
}

}  // namespace ledcube
