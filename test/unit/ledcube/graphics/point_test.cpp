// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/graphics/point.h"

#include <gtest/gtest.h>

#include "ledcube/Frame.h"

namespace ledcube::internal {
namespace {

/*!
 * Test that a voxel of three different coordinates gives each at the index of
 * its axis, so that two swapped show.
 */
TEST(PointOfTest, PutsXYAndZAtTheIndexOfTheirAxis) {
  EXPECT_EQ(PointOf(Voxel{1, 2, 3}), (Point{{1, 2, 3}}));
}

/*!
 * Test that the compiler computes z of a point, as PointOf() is constexpr.
 */
TEST(PointOfTest, IsComputedWhenCompiling) {
  constexpr Point kPoint{PointOf(Voxel{1, 2, 3})};

  static_assert(kPoint[2] == 3u, "z at the index of kZ");
}

/*!
 * Test that a point of three different coordinates gives the voxel at them, so
 * that two swapped show, when compiling as well.
 */
TEST(VoxelAtTest, TakesXYAndZFromTheIndexOfTheirAxis) {
  static_assert(VoxelAt(Point{{1, 2, 3}}).z == 3u, "known when compiling");
  EXPECT_TRUE(IsSame(VoxelAt(Point{{1, 2, 3}}), Voxel{1, 2, 3}));
}

/*!
 * Test that a voxel is the same as one of the same coordinates, and not as one
 * that differs in x, y or z alone.
 */
TEST(IsSameTest, ComparesEachCoordinate) {
  Voxel const voxel{1, 2, 3};

  EXPECT_TRUE(IsSame(voxel, Voxel{1, 2, 3}));
  EXPECT_FALSE(IsSame(voxel, Voxel{4, 2, 3}));
  EXPECT_FALSE(IsSame(voxel, Voxel{1, 4, 3}));
  EXPECT_FALSE(IsSame(voxel, Voxel{1, 2, 4}));
}

/*!
 * Test that the compiler compares two voxels, as IsSame() is constexpr.
 */
TEST(IsSameTest, IsComputedWhenCompiling) {
  static_assert(IsSame(Voxel{1, 2, 3}, Voxel{1, 2, 3}), "the same voxel");
}

/*!
 * Test that the plane at x 5 puts a voxel along its two axes, y and z, the two
 * after x.
 */
TEST(ToCubeTest, PutsAVoxelOfAPlaneAcrossXAlongYAndZ) {
  EXPECT_EQ(ToCube(Axis::kX, PlaneVoxel{1, 2}, 5), (Point{{5, 1, 2}}));
}

/*!
 * Test that the plane at y 5 puts a voxel along its two axes, z and then x, as
 * the order wraps round from z to x.
 */
TEST(ToCubeTest, PutsAVoxelOfAPlaneAcrossYAlongZAndX) {
  EXPECT_EQ(ToCube(Axis::kY, PlaneVoxel{1, 2}, 5), (Point{{2, 5, 1}}));
}

/*!
 * Test that the plane at z 5 puts a voxel along its two axes, x and y.
 */
TEST(ToCubeTest, PutsAVoxelOfAPlaneAcrossZAlongXAndY) {
  EXPECT_EQ(ToCube(Axis::kZ, PlaneVoxel{1, 2}, 5), (Point{{1, 2, 5}}));
}

/*!
 * Test that a point of three different coordinates lights its voxel and leaves
 * the voxel at them reversed dark, so that x and z are not swapped.
 */
TEST(LightTest, LightsTheVoxelAtThePoint) {
  Frame frame;

  Light(frame, Point{{1, 2, 3}}, true);

  EXPECT_EQ(frame.GetVoxel(1, 2, 3), 1u);
  EXPECT_EQ(frame.GetVoxel(3, 2, 1), 0u);
}

/*!
 * Test that `lit` false darkens a voxel lit before.
 */
TEST(LightTest, DarkensTheVoxelAtThePoint) {
  Frame frame;
  frame.SetVoxel(1, 2, 3);

  Light(frame, Point{{1, 2, 3}}, false);

  EXPECT_EQ(frame.GetVoxel(1, 2, 3), 0u);
}

/*!
 * Test that a lit voxel reads as lit, and the one at its coordinates reversed,
 * which is dark, as dark.
 */
TEST(IsLitTest, SaysWhetherTheVoxelAtThePointIsLit) {
  Frame frame;
  frame.SetVoxel(1, 2, 3);

  EXPECT_TRUE(IsLit(frame, Point{{1, 2, 3}}));
  EXPECT_FALSE(IsLit(frame, Point{{3, 2, 1}}));
}

}  // namespace
}  // namespace ledcube::internal
