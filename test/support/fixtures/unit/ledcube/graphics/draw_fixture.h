// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/graphics/draw_test.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_GRAPHICS_DRAW_FIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_GRAPHICS_DRAW_FIXTURE_H_

#include "ledcube/Frame.h"

namespace ledcube {

// A box from x 1 to 3, y 2 to 4 and z 3 to 5: along x the rows of its voxels
// are 0x0E, and of its two ends alone 0x0A.
constexpr Voxel kNear{1, 2, 3};
constexpr Voxel kFar{3, 4, 5};

// The layer at z 3, which most circles are drawn in.
constexpr Plane kLayerThree{Axis::kZ, 3};

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_GRAPHICS_DRAW_FIXTURE_H_
