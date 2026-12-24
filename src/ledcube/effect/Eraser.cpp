// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Eraser.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/Wanderer.h"
#include "ledcube/effect/small_cube.h"

namespace ledcube {
namespace {

// Puts out the 2 x 2 x 2 voxels from `corner` on.
void ClearSmallCube(Frame& frame, Voxel corner) {
  for (uint_fast8_t z{0u}; z < 2u; z++) {
    for (uint_fast8_t y{0u}; y < 2u; y++) {
      auto const row{static_cast<uint8_t>(corner.y + y)};
      auto const layer{static_cast<uint8_t>(corner.z + z)};
      frame.ClearVoxel(corner.x, row, layer);
      frame.ClearVoxel(static_cast<uint8_t>(corner.x + 1u), row, layer);
    }
  }
}

}  // namespace

Eraser::Eraser(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {
  left_.SetVoxels();
}

void Eraser::Step() {
  if (!IsDone()) {
    step_++;
    corner_.Step(internal::kLastSmallCube);
    ClearSmallCube(left_, corner_.place());
  }
}

void Eraser::Draw(Frame& frame) const { frame = left_; }

}  // namespace ledcube
