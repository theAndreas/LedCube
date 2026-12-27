// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/TwistingSurface.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/graphics/draw.h"
#include "ledcube/math/sine.h"

namespace ledcube {
namespace {

using Settings = internal::TwistingSurfaceSettings;

}  // namespace

TwistingSurface::TwistingSurface(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void TwistingSurface::Step() {
  phase_ = static_cast<uint8_t>(phase_ + Settings::kPhasePerStep);
}

void TwistingSurface::Draw(Frame& frame) const {
  frame.ClearVoxels();
  for (uint_fast8_t line{0u}; line < kLedsPerSide; line++) {
    auto const x{static_cast<uint8_t>(line)};
    auto const ahead{line * Settings::kPhasePerLine};
    auto const left{
        static_cast<uint8_t>((phase_ * Settings::kSwingsOnTheLeft) + ahead)};
    auto const right{
        static_cast<uint8_t>((phase_ * Settings::kSwingsOnTheRight) + ahead)};
    // Cannot fail: both ends lie within the cube.
    DrawLine(frame, Voxel{x, 0u, ToCoordinate(Sine(left))},
             Voxel{x, kLastCoordinate, ToCoordinate(Sine(right))});
  }
}

}  // namespace ledcube
