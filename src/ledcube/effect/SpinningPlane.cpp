// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/SpinningPlane.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/circle.h"
#include "ledcube/graphics/draw.h"
#include "ledcube/math/sine.h"

namespace ledcube {
namespace {

using Settings = internal::SpinningPlaneSettings;

}  // namespace

SpinningPlane::SpinningPlane(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void SpinningPlane::Step() {
  angle_ = static_cast<uint8_t>(angle_ + Settings::kAnglePerStep);
}

void SpinningPlane::Draw(Frame& frame) const {
  frame.ClearVoxels();
  auto const opposite{static_cast<uint8_t>(angle_ + kHalfTurn)};
  for (uint_fast8_t z{0u}; z < kLedsPerSide; z++) {
    auto const layer{static_cast<uint8_t>(z)};
    // Cannot fail: both ends lie within the cube.
    DrawLine(frame, internal::OnTheCircle(angle_, layer),
             internal::OnTheCircle(opposite, layer));
  }
}

}  // namespace ledcube
