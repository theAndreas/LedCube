// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/graphics/point.h"

#include <gtest/gtest.h>

#include "ledcube/Frame.h"

namespace ledcube::internal {
namespace {

TEST(PointOfTest, PutsXYAndZAtTheIndexOfTheirAxis) {
  EXPECT_EQ(PointOf(Voxel{1, 2, 3}), (Point{{1, 2, 3}}));
}

TEST(PointOfTest, IsComputedWhenCompiling) {
  constexpr Point kPoint{PointOf(Voxel{1, 2, 3})};

  static_assert(kPoint[2] == 3u, "z at the index of kZ");
}

TEST(ToCubeTest, PutsAVoxelOfAPlaneAcrossXAlongYAndZ) {
  EXPECT_EQ(ToCube(Axis::kX, PlaneVoxel{1, 2}, 5), (Point{{5, 1, 2}}));
}

TEST(ToCubeTest, PutsAVoxelOfAPlaneAcrossYAlongZAndX) {
  EXPECT_EQ(ToCube(Axis::kY, PlaneVoxel{1, 2}, 5), (Point{{2, 5, 1}}));
}

TEST(ToCubeTest, PutsAVoxelOfAPlaneAcrossZAlongXAndY) {
  EXPECT_EQ(ToCube(Axis::kZ, PlaneVoxel{1, 2}, 5), (Point{{1, 2, 5}}));
}

TEST(LightTest, LightsTheVoxelAtThePoint) {
  Frame frame;

  Light(frame, Point{{1, 2, 3}}, true);

  EXPECT_EQ(frame.GetVoxelFast(1, 2, 3), 1u);
  EXPECT_EQ(frame.GetVoxelFast(3, 2, 1), 0u);
}

TEST(LightTest, DarkensTheVoxelAtThePoint) {
  Frame frame;
  frame.SetVoxelFast(1, 2, 3);

  Light(frame, Point{{1, 2, 3}}, false);

  EXPECT_EQ(frame.GetVoxelFast(1, 2, 3), 0u);
}

TEST(IsLitTest, SaysWhetherTheVoxelAtThePointIsLit) {
  Frame frame;
  frame.SetVoxelFast(1, 2, 3);

  EXPECT_TRUE(IsLit(frame, Point{{1, 2, 3}}));
  EXPECT_FALSE(IsLit(frame, Point{{3, 2, 1}}));
}

}  // namespace
}  // namespace ledcube::internal
