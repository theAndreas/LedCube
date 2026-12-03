// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/draw.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Error.h"
#include "ledcube/Frame.h"

namespace ledcube {
namespace {

// A box from x 1 to 3, y 2 to 4 and z 3 to 5: along x the rows of its voxels
// are 0x0E, and of its two ends alone 0x0A.
constexpr Voxel kNear{1, 2, 3};
constexpr Voxel kFar{3, 4, 5};

TEST(DrawBoxTest, LightsEveryVoxelOfAFilledBox) {
  Frame frame;

  EXPECT_EQ(DrawBox(frame, kNear, kFar, BoxStyle::kFilled), Error::kNone);

  EXPECT_EQ(frame.GetVoxelsXFast(2, 3), 0x0E);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 4), 0x0E);
  EXPECT_EQ(frame.GetVoxelsXFast(4, 5), 0x0E);
}

TEST(DrawBoxTest, LightsNothingAroundTheBox) {
  Frame frame;

  EXPECT_EQ(DrawBox(frame, kNear, kFar, BoxStyle::kFilled), Error::kNone);

  EXPECT_EQ(frame.GetVoxelsXFast(1, 3), 0x00);
  EXPECT_EQ(frame.GetVoxelsXFast(5, 3), 0x00);
  EXPECT_EQ(frame.GetVoxelsXFast(2, 2), 0x00);
  EXPECT_EQ(frame.GetVoxelsXFast(2, 6), 0x00);
}

TEST(DrawBoxTest, LightsTheWallsButNotTheInside) {
  Frame frame;

  EXPECT_EQ(DrawBox(frame, kNear, kFar, BoxStyle::kWalls), Error::kNone);

  EXPECT_EQ(frame.GetVoxelsXFast(2, 3), 0x0E);
  EXPECT_EQ(frame.GetVoxelsXFast(2, 4), 0x0E);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x0E);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 4), 0x0A);
}

TEST(DrawBoxTest, LightsTheEdgesAlone) {
  Frame frame;

  EXPECT_EQ(DrawBox(frame, kNear, kFar, BoxStyle::kEdges), Error::kNone);

  EXPECT_EQ(frame.GetVoxelsXFast(2, 3), 0x0E);
  EXPECT_EQ(frame.GetVoxelsXFast(4, 5), 0x0E);
  EXPECT_EQ(frame.GetVoxelsXFast(2, 4), 0x0A);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 5), 0x0A);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 4), 0x00);
}

TEST(DrawBoxTest, LightsTheEdgesOfTheWholeCube) {
  Frame frame;

  EXPECT_EQ(DrawBox(frame, Voxel{0, 0, 0}, Voxel{7, 7, 7}, BoxStyle::kEdges),
            Error::kNone);

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0xFF);
  EXPECT_EQ(frame.GetVoxelsXFast(7, 7), 0xFF);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 3), 0x81);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x00);
}

TEST(DrawBoxTest, TakesTheCornersInEitherOrder) {
  Frame frame;

  EXPECT_EQ(DrawBox(frame, kFar, kNear, BoxStyle::kFilled), Error::kNone);

  EXPECT_EQ(frame.GetVoxelsXFast(2, 3), 0x0E);
  EXPECT_EQ(frame.GetVoxelsXFast(4, 5), 0x0E);
}

TEST(DrawBoxTest, LightsOneVoxelWhereBothCornersAreOne) {
  Frame frame;

  EXPECT_EQ(DrawBox(frame, Voxel{7, 7, 7}, Voxel{7, 7, 7}, BoxStyle::kEdges),
            Error::kNone);

  EXPECT_EQ(frame.GetVoxelsXFast(7, 7), 0x80);
}

TEST(DrawBoxTest, LightsOneVoxelAtTheOrigin) {
  Frame frame;

  EXPECT_EQ(DrawBox(frame, Voxel{0, 0, 0}, Voxel{0, 0, 0}, BoxStyle::kFilled),
            Error::kNone);

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x01);
}

TEST(DrawBoxTest, FillsABoxThinAlongXWithWalls) {
  Frame frame;

  EXPECT_EQ(DrawBox(frame, Voxel{2, 2, 3}, Voxel{2, 4, 5}, BoxStyle::kWalls),
            Error::kNone);

  EXPECT_EQ(frame.GetVoxelsXFast(2, 3), 0x04);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 4), 0x04);
}

TEST(DrawBoxTest, OutlinesABoxThinAlongXWithEdges) {
  Frame frame;

  EXPECT_EQ(DrawBox(frame, Voxel{2, 2, 3}, Voxel{2, 4, 5}, BoxStyle::kEdges),
            Error::kNone);

  EXPECT_EQ(frame.GetVoxelsXFast(2, 3), 0x04);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x04);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 4), 0x00);
}

TEST(DrawBoxTest, FillsABoxThinAlongYWithWalls) {
  Frame frame;

  EXPECT_EQ(DrawBox(frame, Voxel{1, 3, 3}, Voxel{3, 3, 5}, BoxStyle::kWalls),
            Error::kNone);

  EXPECT_EQ(frame.GetVoxelsXFast(3, 4), 0x0E);
}

TEST(DrawBoxTest, OutlinesABoxThinAlongYWithEdges) {
  Frame frame;

  EXPECT_EQ(DrawBox(frame, Voxel{1, 3, 3}, Voxel{3, 3, 5}, BoxStyle::kEdges),
            Error::kNone);

  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x0E);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 4), 0x0A);
}

TEST(DrawBoxTest, FillsABoxThinAlongZWithWalls) {
  Frame frame;

  EXPECT_EQ(DrawBox(frame, Voxel{0, 0, 2}, Voxel{7, 7, 2}, BoxStyle::kWalls),
            Error::kNone);

  EXPECT_EQ(frame.GetVoxelsXFast(3, 2), 0xFF);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x00);
}

TEST(DrawBoxTest, OutlinesABoxThinAlongZWithEdges) {
  Frame frame;

  EXPECT_EQ(DrawBox(frame, Voxel{0, 0, 2}, Voxel{7, 7, 2}, BoxStyle::kEdges),
            Error::kNone);

  EXPECT_EQ(frame.GetVoxelsXFast(0, 2), 0xFF);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 2), 0x81);
}

TEST(DrawBoxTest, KeepsTheVoxelsLitBefore) {
  Frame frame;
  frame.SetVoxelsXFast(3, 4, 0x80);
  frame.SetVoxelsXFast(0, 0, 0x01);

  EXPECT_EQ(DrawBox(frame, kNear, kFar, BoxStyle::kFilled), Error::kNone);

  EXPECT_EQ(frame.GetVoxelsXFast(3, 4), 0x8E);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x01);
}

TEST(DrawBoxTest, KeepsTheVoxelsLitInsideAHollowBox) {
  Frame frame;
  frame.SetVoxelsXFast(3, 4, 0x04);

  EXPECT_EQ(DrawBox(frame, kNear, kFar, BoxStyle::kWalls), Error::kNone);

  EXPECT_EQ(frame.GetVoxelsXFast(3, 4), 0x0E);
}

TEST(DrawBoxTest, RefusesACornerBeyondTheCubeAlongX) {
  Frame frame;

  EXPECT_EQ(DrawBox(frame, Voxel{8, 0, 0}, Voxel{0, 0, 0}, BoxStyle::kFilled),
            Error::kOutOfRange);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x00);
}

TEST(DrawBoxTest, RefusesACornerBeyondTheCubeAlongY) {
  Frame frame;

  EXPECT_EQ(DrawBox(frame, Voxel{0, 0, 0}, Voxel{0, 8, 0}, BoxStyle::kFilled),
            Error::kOutOfRange);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x00);
}

TEST(DrawBoxTest, RefusesACornerBeyondTheCubeAlongZ) {
  Frame frame;

  EXPECT_EQ(DrawBox(frame, Voxel{0, 0, 8}, Voxel{0, 0, 0}, BoxStyle::kFilled),
            Error::kOutOfRange);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x00);
}

TEST(DrawBoxTest, RefusesAStyleNoEnumeratorNames) {
  Frame frame;

  EXPECT_EQ(DrawBox(frame, kNear, kFar, static_cast<BoxStyle>(3)),
            Error::kOutOfRange);
  EXPECT_EQ(frame.GetVoxelsXFast(2, 3), 0x00);
}

// A sphere about the center of the cube. Along each axis a coordinate lies
// 2 * c - 7 half voxels from the center: 1 at 3 and 4, 7 at 0 and 7.

TEST(DrawSphereTest, LightsNothingWithARadiusOfOne) {
  Frame frame;

  EXPECT_EQ(DrawSphere(frame, 1, SphereStyle::kFilled), Error::kNone);

  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x00);
}

TEST(DrawSphereTest, LightsTheEightVoxelsAroundTheCenterWithARadiusOfTwo) {
  Frame frame;

  EXPECT_EQ(DrawSphere(frame, 2, SphereStyle::kFilled), Error::kNone);

  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x18);
  EXPECT_EQ(frame.GetVoxelsXFast(4, 4), 0x18);
  EXPECT_EQ(frame.GetVoxelsXFast(2, 3), 0x00);
}

TEST(DrawSphereTest, LightsEachRowWithinTheRadius) {
  Frame frame;

  EXPECT_EQ(DrawSphere(frame, 7, SphereStyle::kFilled), Error::kNone);

  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x7E);
  EXPECT_EQ(frame.GetVoxelsXFast(1, 3), 0x3C);
  EXPECT_EQ(frame.GetVoxelsXFast(2, 1), 0x3C);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 3), 0x00);
  EXPECT_EQ(frame.GetVoxelsXFast(1, 1), 0x00);
}

TEST(DrawSphereTest, LeavesTheCornersOutWithARadiusOfTwelve) {
  Frame frame;

  EXPECT_EQ(DrawSphere(frame, 12, SphereStyle::kFilled), Error::kNone);

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x7E);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 3), 0xFF);
}

TEST(DrawSphereTest, FillsTheCubeWithARadiusOfThirteen) {
  Frame frame;

  EXPECT_EQ(DrawSphere(frame, 13, SphereStyle::kFilled), Error::kNone);

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0xFF);
  EXPECT_EQ(frame.GetVoxelsXFast(7, 7), 0xFF);
}

TEST(DrawSphereTest, FillsTheCubeWithTheGreatestRadius) {
  Frame frame;

  EXPECT_EQ(DrawSphere(frame, 255, SphereStyle::kFilled), Error::kNone);

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0xFF);
}

TEST(DrawSphereTest, LightsTheShellButNotTheInside) {
  Frame frame;

  EXPECT_EQ(DrawSphere(frame, 7, SphereStyle::kShell), Error::kNone);

  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x42);
  EXPECT_EQ(frame.GetVoxelsXFast(1, 3), 0x3C);
}

TEST(DrawSphereTest, LightsTheEightVoxelsAroundTheCenterAsTheShellOfTwo) {
  Frame frame;

  EXPECT_EQ(DrawSphere(frame, 2, SphereStyle::kShell), Error::kNone);

  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x18);
}

TEST(DrawSphereTest, LightsNothingAsTheShellOfOne) {
  Frame frame;

  EXPECT_EQ(DrawSphere(frame, 1, SphereStyle::kShell), Error::kNone);

  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x00);
}

TEST(DrawSphereTest, LightsNothingWithARadiusOfZero) {
  Frame frame;

  EXPECT_EQ(DrawSphere(frame, 0, SphereStyle::kFilled), Error::kNone);

  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x00);
}

TEST(DrawSphereTest, LeavesTheShellOneVoxelThick) {
  Frame frame;

  EXPECT_EQ(DrawSphere(frame, 7, SphereStyle::kShell), Error::kNone);

  EXPECT_EQ(frame.GetVoxelsXFast(2, 3), 0x42);
}

TEST(DrawSphereTest, LeavesTheEightVoxelsAroundTheCenterDarkInTheShellOfFour) {
  Frame frame;

  EXPECT_EQ(DrawSphere(frame, 4, SphereStyle::kShell), Error::kNone);

  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x24);
}

TEST(DrawSphereTest, LightsTheCornersAloneAsTheShellOfFourteen) {
  Frame frame;

  EXPECT_EQ(DrawSphere(frame, 14, SphereStyle::kShell), Error::kNone);

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x81);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 3), 0x00);
}

TEST(DrawSphereTest, LightsNothingAsTheShellOfTheGreatestRadius) {
  Frame frame;

  EXPECT_EQ(DrawSphere(frame, 255, SphereStyle::kShell), Error::kNone);

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x00);
}

TEST(DrawSphereTest, KeepsTheVoxelsLitBefore) {
  Frame frame;
  frame.SetVoxelsXFast(3, 3, 0x81);
  frame.SetVoxelsXFast(0, 0, 0x01);

  EXPECT_EQ(DrawSphere(frame, 7, SphereStyle::kFilled), Error::kNone);

  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0xFF);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x01);
}

TEST(DrawSphereTest, KeepsTheVoxelsLitInsideTheShell) {
  Frame frame;
  frame.SetVoxelsXFast(3, 3, 0x18);

  EXPECT_EQ(DrawSphere(frame, 7, SphereStyle::kShell), Error::kNone);

  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x5A);
}

TEST(DrawSphereTest, RefusesAStyleNoEnumeratorNames) {
  Frame frame;

  EXPECT_EQ(DrawSphere(frame, 7, static_cast<SphereStyle>(2)),
            Error::kOutOfRange);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x00);
}

}  // namespace
}  // namespace ledcube
