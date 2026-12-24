// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// Measures voxels for the tests that follow a path through the cube.

#ifndef LEDCUBE_TEST_SUPPORT_VOXELS_H_
#define LEDCUBE_TEST_SUPPORT_VOXELS_H_

#include <cstdlib>

#include "ledcube/Frame.h"

namespace ledcube {

// The steps along the axes from `a` to `b`.
inline int DistanceBetween(Voxel a, Voxel b) {
  return std::abs(a.x - b.x) + std::abs(a.y - b.y) + std::abs(a.z - b.z);
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_VOXELS_H_
