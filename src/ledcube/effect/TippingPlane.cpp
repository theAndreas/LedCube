// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/TippingPlane.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/graphics/draw.h"
#include "ledcube/math/sine.h"

namespace ledcube {
namespace {

using Settings = internal::TippingPlaneSettings;

// The voxel at `x` on the circle about the axis along x, at `angle`.
Voxel OnTheUprightCircle(uint8_t angle, uint8_t x) {
  return Voxel{x, ToCoordinate(Cosine(angle)), ToCoordinate(Sine(angle))};
}

}  // namespace

TippingPlane::TippingPlane(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void TippingPlane::Step() {
  angle_ = static_cast<uint8_t>(angle_ + Settings::kAnglePerStep);
}

void TippingPlane::Draw(Frame& frame) const {
  frame.ClearVoxels();
  auto const opposite{static_cast<uint8_t>(angle_ + kHalfTurn)};
  for (uint_fast8_t x{0u}; x < kLedsPerSide; x++) {
    auto const across{static_cast<uint8_t>(x)};
    // Cannot fail: both ends lie within the cube.
    DrawLine(frame, OnTheUprightCircle(angle_, across),
             OnTheUprightCircle(opposite, across));
  }
}

}  // namespace ledcube
