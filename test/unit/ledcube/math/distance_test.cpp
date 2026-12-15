// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/math/distance.h"

#include <gtest/gtest.h>

namespace ledcube {
namespace {

// Tests the voxels at 3 and 4 on each axis, half a voxel from the center
// along each, as the center of a cube of 8 lies between voxels.
TEST(SquaredDistanceToCenterTest, IsLeastNextToTheCenter) {
  EXPECT_EQ(SquaredDistanceToCenter(3, 3, 3), 3u);
  EXPECT_EQ(SquaredDistanceToCenter(4, 4, 4), 3u);
}

// Tests two opposite corners, 7 half voxels from the center on each axis.
TEST(SquaredDistanceToCenterTest, IsGreatestAtACorner) {
  EXPECT_EQ(SquaredDistanceToCenter(0, 0, 0), 147u);
  EXPECT_EQ(SquaredDistanceToCenter(7, 7, 7), 147u);
}

// Tests a voxel 7, 1 and 1 half voxels from the center: 49 + 1 + 1.
TEST(SquaredDistanceToCenterTest, CountsHalfVoxels) {
  EXPECT_EQ(SquaredDistanceToCenter(0, 3, 4), 51u);
}

// Tests a voxel 7, 7 and 3 half voxels from the center: 49 + 49 + 9.
TEST(SquaredDistanceToCenterTest, AddsTheSquaresOfEachAxis) {
  EXPECT_EQ(SquaredDistanceToCenter(7, 0, 5), 107u);
}

// Tests a corner where the compiler computes it, as the function is constexpr.
TEST(SquaredDistanceToCenterTest, IsComputedWhenCompiling) {
  static_assert(SquaredDistanceToCenter(0, 0, 0) == 147u,
                "a corner is 7 half voxels from the center along each axis");
}

}  // namespace
}  // namespace ledcube
