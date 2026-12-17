// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/math/distance.h"

#include <gtest/gtest.h>

namespace ledcube {
namespace {

/*!
 * Test that the voxels at 3 and 4 on each axis, half a voxel from the center
 * along each, as the center of a cube of 8 lies between voxels, are the
 * nearest, 3 squared half voxels away.
 */
TEST(SquaredDistanceToCenterTest, IsLeastNextToTheCenter) {
  EXPECT_EQ(SquaredDistanceToCenter(3, 3, 3), 3u);
  EXPECT_EQ(SquaredDistanceToCenter(4, 4, 4), 3u);
}

/*!
 * Test that two opposite corners, 7 half voxels from the center on each axis,
 * are the farthest, 147 squared half voxels away.
 */
TEST(SquaredDistanceToCenterTest, IsGreatestAtACorner) {
  EXPECT_EQ(SquaredDistanceToCenter(0, 0, 0), 147u);
  EXPECT_EQ(SquaredDistanceToCenter(7, 7, 7), 147u);
}

/*!
 * Test that a voxel 7, 1 and 1 half voxels from the center is 49 + 1 + 1
 * squared half voxels away.
 */
TEST(SquaredDistanceToCenterTest, CountsHalfVoxels) {
  EXPECT_EQ(SquaredDistanceToCenter(0, 3, 4), 51u);
}

/*!
 * Test that a voxel 7, 7 and 3 half voxels from the center is 49 + 49 + 9
 * squared half voxels away.
 */
TEST(SquaredDistanceToCenterTest, AddsTheSquaresOfEachAxis) {
  EXPECT_EQ(SquaredDistanceToCenter(7, 0, 5), 107u);
}

/*!
 * Test that the distance of a corner is computed by the compiler, as the
 * function is constexpr.
 */
TEST(SquaredDistanceToCenterTest, IsComputedWhenCompiling) {
  static_assert(SquaredDistanceToCenter(0, 0, 0) == 147u,
                "a corner is 7 half voxels from the center along each axis");
}

}  // namespace
}  // namespace ledcube
