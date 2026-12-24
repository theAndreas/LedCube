// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/graphics/hilbert_test.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_GRAPHICS_HILBERT_FIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_GRAPHICS_HILBERT_FIXTURE_H_

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/graphics/hilbert.h"
#include "test/support/voxels.h"

namespace ledcube::internal {

// The voxels of the curve that do not touch the one before at a face.
inline uint16_t CountJumps() {
  uint16_t jumps{0u};
  for (uint16_t index{1u}; index < kVoxelsOnHilbertCurve; index++) {
    Voxel const before{VoxelOnHilbertCurve(static_cast<uint16_t>(index - 1u))};
    bool const touches{DistanceBetween(before, VoxelOnHilbertCurve(index)) ==
                       1};
    jumps = static_cast<uint16_t>(jumps + (touches ? 0u : 1u));
  }
  return jumps;
}

// The voxels the whole curve lights.
inline Frame WholeCurve() {
  Frame frame;
  for (uint16_t index{0u}; index < kVoxelsOnHilbertCurve; index++) {
    Voxel const voxel{VoxelOnHilbertCurve(index)};
    frame.SetVoxel(voxel.x, voxel.y, voxel.z);
  }
  return frame;
}

}  // namespace ledcube::internal

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_GRAPHICS_HILBERT_FIXTURE_H_
