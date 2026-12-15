// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/graphics/point.h"

#include <gtest/gtest.h>

#include "ledcube/Frame.h"

namespace ledcube::internal {
namespace {

// Tests a voxel of three different coordinates, so that two swapped show.
TEST(PointOfTest, PutsXYAndZAtTheIndexOfTheirAxis) {
  EXPECT_EQ(PointOf(Voxel{1, 2, 3}), (Point{{1, 2, 3}}));
}

// Tests z where the compiler computes it, as PointOf() is constexpr.
TEST(PointOfTest, IsComputedWhenCompiling) {
  constexpr Point kPoint{PointOf(Voxel{1, 2, 3})};

  static_assert(kPoint[2] == 3u, "z at the index of kZ");
}

// Tests the plane at x 5, whose two axes are y and z, the two after x.
TEST(ToCubeTest, PutsAVoxelOfAPlaneAcrossXAlongYAndZ) {
  EXPECT_EQ(ToCube(Axis::kX, PlaneVoxel{1, 2}, 5), (Point{{5, 1, 2}}));
}

// Tests the plane at y 5, whose two axes are z and then x, as the order wraps
// round from z to x.
TEST(ToCubeTest, PutsAVoxelOfAPlaneAcrossYAlongZAndX) {
  EXPECT_EQ(ToCube(Axis::kY, PlaneVoxel{1, 2}, 5), (Point{{2, 5, 1}}));
}

// Tests the plane at z 5, whose two axes are x and y.
TEST(ToCubeTest, PutsAVoxelOfAPlaneAcrossZAlongXAndY) {
  EXPECT_EQ(ToCube(Axis::kZ, PlaneVoxel{1, 2}, 5), (Point{{1, 2, 5}}));
}

// Tests a point of three different coordinates, and that the voxel at them
// reversed stays dark, so that x and z are not swapped.
TEST(LightTest, LightsTheVoxelAtThePoint) {
  Frame frame;

  Light(frame, Point{{1, 2, 3}}, true);

  EXPECT_EQ(frame.GetVoxelFast(1, 2, 3), 1u);
  EXPECT_EQ(frame.GetVoxelFast(3, 2, 1), 0u);
}

// Tests a voxel lit before, which `lit` false darkens.
TEST(LightTest, DarkensTheVoxelAtThePoint) {
  Frame frame;
  frame.SetVoxelFast(1, 2, 3);

  Light(frame, Point{{1, 2, 3}}, false);

  EXPECT_EQ(frame.GetVoxelFast(1, 2, 3), 0u);
}

// Tests a lit voxel, and the one at its coordinates reversed, which is dark.
TEST(IsLitTest, SaysWhetherTheVoxelAtThePointIsLit) {
  Frame frame;
  frame.SetVoxelFast(1, 2, 3);

  EXPECT_TRUE(IsLit(frame, Point{{1, 2, 3}}));
  EXPECT_FALSE(IsLit(frame, Point{{3, 2, 1}}));
}

}  // namespace
}  // namespace ledcube::internal
