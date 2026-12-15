// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/graphics/VoxelOrderTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_GRAPHICS_VOXELORDERFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_GRAPHICS_VOXELORDERFIXTURE_H_

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/graphics/VoxelOrder.h"

namespace ledcube::internal {

// Lights the next `count` voxels of `order` on `frame`.
inline void LightNext(VoxelOrder& order, Frame& frame, uint16_t count) {
  for (uint16_t i{0u}; i < count; i++) {
    Voxel const voxel{order.Next()};
    frame.SetVoxelFast(voxel.x, voxel.y, voxel.z);
  }
}

}  // namespace ledcube::internal

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_GRAPHICS_VOXELORDERFIXTURE_H_
