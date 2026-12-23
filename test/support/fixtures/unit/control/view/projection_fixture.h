// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/control/view/projection_test.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_CONTROL_VIEW_PROJECTION_FIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_CONTROL_VIEW_PROJECTION_FIXTURE_H_

#include <stdint.h>

#include <vector>

#include "extras/control/view/projection.h"

namespace control {

// A quarter and a half turn, in radians.
inline constexpr float kQuarterTurn{1.5707964F};
inline constexpr float kHalfTurn{3.1415927F};

inline constexpr Viewport kSquare{400, 400};

// The voxel at `x`, `y` and `z` among `voxels`.
inline ProjectedVoxel const& VoxelAt(std::vector<ProjectedVoxel> const& voxels,
                                     uint8_t x, uint8_t y, uint8_t z) {
  for (ProjectedVoxel const& voxel : voxels) {
    bool const here{(voxel.voxel_x == x) && (voxel.voxel_y == y) &&
                    (voxel.voxel_z == z)};
    if (here) {
      return voxel;
    }
  }
  return voxels.front();
}

// Whether `voxels` run from the farthest to the nearest.
inline bool RunFromTheBack(std::vector<ProjectedVoxel> const& voxels) {
  for (size_t i{1u}; i < voxels.size(); ++i) {
    if (voxels[i].distance > voxels[i - 1u].distance) {
      return false;
    }
  }
  return true;
}

}  // namespace control

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_CONTROL_VIEW_PROJECTION_FIXTURE_H_
