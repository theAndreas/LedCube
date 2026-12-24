// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/SpinningFrame.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/circle.h"
#include "ledcube/math/sine.h"

namespace ledcube {
namespace {

using Settings = internal::SpinningFrameSettings;

// Lights the ends of the line of layer `z` from `angle` to the angle opposite.
void DrawEnds(Frame& frame, uint8_t angle, uint8_t z) {
  auto const opposite{static_cast<uint8_t>(angle + kHalfTurn)};
  Voxel const end{internal::OnTheCircle(angle, z)};
  Voxel const other_end{internal::OnTheCircle(opposite, z)};
  frame.SetVoxel(end.x, end.y, end.z);
  frame.SetVoxel(other_end.x, other_end.y, other_end.z);
}

}  // namespace

SpinningFrame::SpinningFrame(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void SpinningFrame::Step() {
  angle_ = static_cast<uint8_t>(angle_ + Settings::kAnglePerStep);
}

void SpinningFrame::Draw(Frame& frame) const {
  frame.ClearVoxels();
  internal::DrawDiameter(frame, angle_, 0u);
  for (uint_fast8_t z{1u}; z < kLastCoordinate; z++) {
    DrawEnds(frame, angle_, static_cast<uint8_t>(z));
  }
  internal::DrawDiameter(frame, angle_, kLastCoordinate);
}

}  // namespace ledcube
