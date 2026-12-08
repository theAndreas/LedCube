// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/SpinningPlane.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/graphics/draw.h"
#include "ledcube/math/sine.h"

namespace ledcube {
namespace {

constexpr uint8_t kAnglePerStep{4u};
constexpr uint8_t kHalfTurn{2u * kQuarterTurn};

// The voxel of layer `z` on the circle about the axis at `angle`.
Voxel OnTheCircle(uint8_t angle, uint8_t z) {
  return Voxel{ToCoordinate(Cosine(angle)), ToCoordinate(Sine(angle)), z};
}

}  // namespace

void SpinningPlane::Step() {
  angle_ = static_cast<uint8_t>(angle_ + kAnglePerStep);
}

void SpinningPlane::Draw(Frame& frame) const {
  frame.ClearVoxels();
  auto const opposite{static_cast<uint8_t>(angle_ + kHalfTurn)};
  for (uint_fast8_t z{0u}; z < kLedsPerSide; z++) {
    auto const layer{static_cast<uint8_t>(z)};
    // Cannot fail: both ends lie within the cube.
    DrawLine(frame, OnTheCircle(angle_, layer), OnTheCircle(opposite, layer));
  }
}

}  // namespace ledcube
