// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/CornerCubes.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/corner.h"
#include "ledcube/effect/small_cube.h"
#include "ledcube/graphics/point.h"

namespace ledcube {
namespace {

// The coordinate of a cube's corner: at the start of its edge, or at its end,
// `slid` voxels toward the other.
uint8_t Along(uint8_t corner, uint8_t slid) {
  return (corner == 0u) ? slid
                        : static_cast<uint8_t>(internal::kLastSmallCube - slid);
}

}  // namespace

CornerCubes::CornerCubes(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void CornerCubes::Step() {
  if (!IsDone()) {
    step_++;
  }
}

void CornerCubes::Draw(Frame& frame) const {
  frame.ClearVoxels();
  auto const sliding{static_cast<uint8_t>(step_ / internal::kLastSmallCube)};
  auto const slid{static_cast<uint8_t>(step_ % internal::kLastSmallCube)};
  for (uint_fast8_t number{0u}; number < internal::kCorners; number++) {
    internal::Point corner{
        internal::PointOf(internal::CornerVoxel(static_cast<uint8_t>(number)))};
    for (uint_fast8_t axis{0u}; axis < internal::kAxes; axis++) {
      corner[axis] =
          Along(corner[axis], (axis == sliding) ? slid : uint8_t{0u});
    }
    internal::DrawSmallCube(frame, Voxel{corner[0], corner[1], corner[2]});
  }
}

}  // namespace ledcube
