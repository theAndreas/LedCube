// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/graphics/draw.h"

#include <Utl.h>
#include <gtest/gtest.h>
#include <stdint.h>
#include <utl/status.h>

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

  EXPECT_EQ(DrawBox(frame, kNear, kFar, BoxStyle::kFilled), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(2, 3), 0x0E);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 4), 0x0E);
  EXPECT_EQ(frame.GetVoxelsXFast(4, 5), 0x0E);
}

TEST(DrawBoxTest, LightsNothingAroundTheBox) {
  Frame frame;

  EXPECT_EQ(DrawBox(frame, kNear, kFar, BoxStyle::kFilled), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(1, 3), 0x00);
  EXPECT_EQ(frame.GetVoxelsXFast(5, 3), 0x00);
  EXPECT_EQ(frame.GetVoxelsXFast(2, 2), 0x00);
  EXPECT_EQ(frame.GetVoxelsXFast(2, 6), 0x00);
}

TEST(DrawBoxTest, LightsTheWallsButNotTheInside) {
  Frame frame;

  EXPECT_EQ(DrawBox(frame, kNear, kFar, BoxStyle::kWalls), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(2, 3), 0x0E);
  EXPECT_EQ(frame.GetVoxelsXFast(2, 4), 0x0E);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x0E);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 4), 0x0A);
}

TEST(DrawBoxTest, LightsTheEdgesAlone) {
  Frame frame;

  EXPECT_EQ(DrawBox(frame, kNear, kFar, BoxStyle::kEdges), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(2, 3), 0x0E);
  EXPECT_EQ(frame.GetVoxelsXFast(4, 5), 0x0E);
  EXPECT_EQ(frame.GetVoxelsXFast(2, 4), 0x0A);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 5), 0x0A);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 4), 0x00);
}

TEST(DrawBoxTest, LightsTheEdgesOfTheWholeCube) {
  Frame frame;

  EXPECT_EQ(DrawBox(frame, Voxel{0, 0, 0}, Voxel{7, 7, 7}, BoxStyle::kEdges),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0xFF);
  EXPECT_EQ(frame.GetVoxelsXFast(7, 7), 0xFF);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 3), 0x81);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x00);
}

TEST(DrawBoxTest, TakesTheCornersInEitherOrder) {
  Frame frame;

  EXPECT_EQ(DrawBox(frame, kFar, kNear, BoxStyle::kFilled), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(2, 3), 0x0E);
  EXPECT_EQ(frame.GetVoxelsXFast(4, 5), 0x0E);
}

TEST(DrawBoxTest, LightsOneVoxelWhereBothCornersAreOne) {
  Frame frame;

  EXPECT_EQ(DrawBox(frame, Voxel{7, 7, 7}, Voxel{7, 7, 7}, BoxStyle::kEdges),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(7, 7), 0x80);
}

TEST(DrawBoxTest, LightsOneVoxelAtTheOrigin) {
  Frame frame;

  EXPECT_EQ(DrawBox(frame, Voxel{0, 0, 0}, Voxel{0, 0, 0}, BoxStyle::kFilled),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x01);
}

TEST(DrawBoxTest, FillsABoxThinAlongXWithWalls) {
  Frame frame;

  EXPECT_EQ(DrawBox(frame, Voxel{2, 2, 3}, Voxel{2, 4, 5}, BoxStyle::kWalls),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(2, 3), 0x04);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 4), 0x04);
}

TEST(DrawBoxTest, OutlinesABoxThinAlongXWithEdges) {
  Frame frame;

  EXPECT_EQ(DrawBox(frame, Voxel{2, 2, 3}, Voxel{2, 4, 5}, BoxStyle::kEdges),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(2, 3), 0x04);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x04);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 4), 0x00);
}

TEST(DrawBoxTest, FillsABoxThinAlongYWithWalls) {
  Frame frame;

  EXPECT_EQ(DrawBox(frame, Voxel{1, 3, 3}, Voxel{3, 3, 5}, BoxStyle::kWalls),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(3, 4), 0x0E);
}

TEST(DrawBoxTest, OutlinesABoxThinAlongYWithEdges) {
  Frame frame;

  EXPECT_EQ(DrawBox(frame, Voxel{1, 3, 3}, Voxel{3, 3, 5}, BoxStyle::kEdges),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x0E);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 4), 0x0A);
}

TEST(DrawBoxTest, FillsABoxThinAlongZWithWalls) {
  Frame frame;

  EXPECT_EQ(DrawBox(frame, Voxel{0, 0, 2}, Voxel{7, 7, 2}, BoxStyle::kWalls),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(3, 2), 0xFF);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x00);
}

TEST(DrawBoxTest, OutlinesABoxThinAlongZWithEdges) {
  Frame frame;

  EXPECT_EQ(DrawBox(frame, Voxel{0, 0, 2}, Voxel{7, 7, 2}, BoxStyle::kEdges),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(0, 2), 0xFF);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 2), 0x81);
}

TEST(DrawBoxTest, KeepsTheVoxelsLitBefore) {
  Frame frame;
  frame.SetVoxelsXFast(3, 4, 0x80);
  frame.SetVoxelsXFast(0, 0, 0x01);

  EXPECT_EQ(DrawBox(frame, kNear, kFar, BoxStyle::kFilled), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(3, 4), 0x8E);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x01);
}

TEST(DrawBoxTest, KeepsTheVoxelsLitInsideAHollowBox) {
  Frame frame;
  frame.SetVoxelsXFast(3, 4, 0x04);

  EXPECT_EQ(DrawBox(frame, kNear, kFar, BoxStyle::kWalls), utl::Status::Ok());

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

  EXPECT_EQ(DrawSphere(frame, 1, SphereStyle::kFilled), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x00);
}

TEST(DrawSphereTest, LightsTheEightVoxelsAroundTheCenterWithARadiusOfTwo) {
  Frame frame;

  EXPECT_EQ(DrawSphere(frame, 2, SphereStyle::kFilled), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x18);
  EXPECT_EQ(frame.GetVoxelsXFast(4, 4), 0x18);
  EXPECT_EQ(frame.GetVoxelsXFast(2, 3), 0x00);
}

TEST(DrawSphereTest, LightsEachRowWithinTheRadius) {
  Frame frame;

  EXPECT_EQ(DrawSphere(frame, 7, SphereStyle::kFilled), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x7E);
  EXPECT_EQ(frame.GetVoxelsXFast(1, 3), 0x3C);
  EXPECT_EQ(frame.GetVoxelsXFast(2, 1), 0x3C);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 3), 0x00);
  EXPECT_EQ(frame.GetVoxelsXFast(1, 1), 0x00);
}

TEST(DrawSphereTest, LeavesTheCornersOutWithARadiusOfTwelve) {
  Frame frame;

  EXPECT_EQ(DrawSphere(frame, 12, SphereStyle::kFilled), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x7E);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 3), 0xFF);
}

TEST(DrawSphereTest, FillsTheCubeWithARadiusOfThirteen) {
  Frame frame;

  EXPECT_EQ(DrawSphere(frame, 13, SphereStyle::kFilled), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0xFF);
  EXPECT_EQ(frame.GetVoxelsXFast(7, 7), 0xFF);
}

TEST(DrawSphereTest, FillsTheCubeWithTheGreatestRadius) {
  Frame frame;

  EXPECT_EQ(DrawSphere(frame, 255, SphereStyle::kFilled), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0xFF);
}

TEST(DrawSphereTest, LightsTheShellButNotTheInside) {
  Frame frame;

  EXPECT_EQ(DrawSphere(frame, 7, SphereStyle::kShell), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x42);
  EXPECT_EQ(frame.GetVoxelsXFast(1, 3), 0x3C);
}

TEST(DrawSphereTest, LightsTheEightVoxelsAroundTheCenterAsTheShellOfTwo) {
  Frame frame;

  EXPECT_EQ(DrawSphere(frame, 2, SphereStyle::kShell), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x18);
}

TEST(DrawSphereTest, LightsNothingAsTheShellOfOne) {
  Frame frame;

  EXPECT_EQ(DrawSphere(frame, 1, SphereStyle::kShell), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x00);
}

TEST(DrawSphereTest, LightsNothingWithARadiusOfZero) {
  Frame frame;

  EXPECT_EQ(DrawSphere(frame, 0, SphereStyle::kFilled), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x00);
}

TEST(DrawSphereTest, LeavesTheShellOneVoxelThick) {
  Frame frame;

  EXPECT_EQ(DrawSphere(frame, 7, SphereStyle::kShell), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(2, 3), 0x42);
}

TEST(DrawSphereTest, LeavesTheEightVoxelsAroundTheCenterDarkInTheShellOfFour) {
  Frame frame;

  EXPECT_EQ(DrawSphere(frame, 4, SphereStyle::kShell), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x24);
}

TEST(DrawSphereTest, LightsTheCornersAloneAsTheShellOfFourteen) {
  Frame frame;

  EXPECT_EQ(DrawSphere(frame, 14, SphereStyle::kShell), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x81);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 3), 0x00);
}

TEST(DrawSphereTest, LightsNothingAsTheShellOfTheGreatestRadius) {
  Frame frame;

  EXPECT_EQ(DrawSphere(frame, 255, SphereStyle::kShell), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x00);
}

TEST(DrawSphereTest, KeepsTheVoxelsLitBefore) {
  Frame frame;
  frame.SetVoxelsXFast(3, 3, 0x81);
  frame.SetVoxelsXFast(0, 0, 0x01);

  EXPECT_EQ(DrawSphere(frame, 7, SphereStyle::kFilled), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0xFF);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x01);
}

TEST(DrawSphereTest, KeepsTheVoxelsLitInsideTheShell) {
  Frame frame;
  frame.SetVoxelsXFast(3, 3, 0x18);

  EXPECT_EQ(DrawSphere(frame, 7, SphereStyle::kShell), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x5A);
}

TEST(DrawSphereTest, RefusesAStyleNoEnumeratorNames) {
  Frame frame;

  EXPECT_EQ(DrawSphere(frame, 7, static_cast<SphereStyle>(2)),
            Error::kOutOfRange);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x00);
}

// Lines by Bresenham's steps: the longest axis steps each time, the others
// when their error says so.

TEST(DrawLineTest, LightsOneVoxelWhereBothEndsAreOne) {
  Frame frame;

  EXPECT_EQ(DrawLine(frame, Voxel{2, 3, 4}, Voxel{2, 3, 4}), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(3, 4), 0x04);
}

TEST(DrawLineTest, LightsALineAlongX) {
  Frame frame;

  EXPECT_EQ(DrawLine(frame, Voxel{1, 2, 3}, Voxel{5, 2, 3}), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(2, 3), 0x3E);
}

TEST(DrawLineTest, LightsALineAlongY) {
  Frame frame;

  EXPECT_EQ(DrawLine(frame, Voxel{2, 0, 3}, Voxel{2, 7, 3}), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(0, 3), 0x04);
  EXPECT_EQ(frame.GetVoxelsXFast(4, 3), 0x04);
  EXPECT_EQ(frame.GetVoxelsXFast(7, 3), 0x04);
  EXPECT_EQ(frame.GetVoxelsXFast(4, 4), 0x00);
}

TEST(DrawLineTest, LightsALineAlongZ) {
  Frame frame;

  EXPECT_EQ(DrawLine(frame, Voxel{2, 3, 0}, Voxel{2, 3, 7}), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(3, 0), 0x04);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 7), 0x04);
  EXPECT_EQ(frame.GetVoxelsXFast(4, 4), 0x00);
}

TEST(DrawLineTest, LightsTheDiagonalOfTheCube) {
  Frame frame;

  EXPECT_EQ(DrawLine(frame, Voxel{0, 0, 0}, Voxel{7, 7, 7}), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x01);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x08);
  EXPECT_EQ(frame.GetVoxelsXFast(7, 7), 0x80);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 4), 0x00);
}

TEST(DrawLineTest, StepsTheShorterAxisByItsError) {
  Frame frame;

  EXPECT_EQ(DrawLine(frame, Voxel{0, 0, 0}, Voxel{7, 3, 0}), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x03);
  EXPECT_EQ(frame.GetVoxelsXFast(1, 0), 0x0C);
  EXPECT_EQ(frame.GetVoxelsXFast(2, 0), 0x30);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 0), 0xC0);
}

TEST(DrawLineTest, StepsEveryAxisOfALineThroughTheCube) {
  Frame frame;

  EXPECT_EQ(DrawLine(frame, Voxel{0, 7, 1}, Voxel{4, 0, 5}), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(7, 1), 0x01);
  EXPECT_EQ(frame.GetVoxelsXFast(6, 2), 0x02);
  EXPECT_EQ(frame.GetVoxelsXFast(5, 2), 0x02);
  EXPECT_EQ(frame.GetVoxelsXFast(4, 3), 0x04);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x04);
  EXPECT_EQ(frame.GetVoxelsXFast(2, 4), 0x08);
  EXPECT_EQ(frame.GetVoxelsXFast(1, 4), 0x08);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 5), 0x10);
}

// From (0, 0, 0) Bresenham lights (1, 1, 0), from (2, 1, 0) the other way
// (1, 0, 0): the ends are put in order first, so that the line is the same.
TEST(DrawLineTest, LightsTheSameLineInEitherOrder) {
  Frame forward;
  Frame backward;

  EXPECT_EQ(DrawLine(forward, Voxel{0, 0, 0}, Voxel{2, 1, 0}),
            utl::Status::Ok());
  EXPECT_EQ(DrawLine(backward, Voxel{2, 1, 0}, Voxel{0, 0, 0}),
            utl::Status::Ok());

  EXPECT_EQ(forward.GetVoxelsXFast(0, 0), 0x01);
  EXPECT_EQ(forward.GetVoxelsXFast(1, 0), 0x06);
  EXPECT_EQ(backward.GetVoxelsXFast(0, 0), 0x01);
  EXPECT_EQ(backward.GetVoxelsXFast(1, 0), 0x06);
}

// From (0, 0, 0) Bresenham lights (0, 1, 1), from (0, 1, 2) the other way
// (0, 0, 1): with the same x, the ends are put in order by y.
TEST(DrawLineTest, LightsTheSameLineInEitherOrderWithTheSameX) {
  Frame frame;

  EXPECT_EQ(DrawLine(frame, Voxel{0, 1, 2}, Voxel{0, 0, 0}), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x01);
  EXPECT_EQ(frame.GetVoxelsXFast(1, 1), 0x01);
  EXPECT_EQ(frame.GetVoxelsXFast(1, 2), 0x01);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 1), 0x00);
}

TEST(DrawLineTest, KeepsTheVoxelsLitBefore) {
  Frame frame;
  frame.SetVoxelsXFast(2, 3, 0x80);

  EXPECT_EQ(DrawLine(frame, Voxel{1, 2, 3}, Voxel{5, 2, 3}), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(2, 3), 0xBE);
}

TEST(DrawLineTest, RefusesAnEndBeyondTheCubeAlongX) {
  Frame frame;

  EXPECT_EQ(DrawLine(frame, Voxel{8, 0, 0}, Voxel{0, 0, 0}),
            Error::kOutOfRange);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x00);
}

TEST(DrawLineTest, RefusesAnEndBeyondTheCubeAlongY) {
  Frame frame;

  EXPECT_EQ(DrawLine(frame, Voxel{0, 0, 0}, Voxel{0, 8, 0}),
            Error::kOutOfRange);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x00);
}

TEST(DrawLineTest, RefusesAnEndBeyondTheCubeAlongZ) {
  Frame frame;

  EXPECT_EQ(DrawLine(frame, Voxel{0, 0, 8}, Voxel{0, 0, 0}),
            Error::kOutOfRange);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x00);
}

// A circle about the cube's central axis, in the plane given: within the
// plane, a coordinate lies 2 * c - 7 half voxels from the center.

constexpr Plane kLayerThree{Axis::kZ, 3};

TEST(DrawCircleTest, LightsEachRowOfALayerWithinTheRadius) {
  Frame frame;

  EXPECT_EQ(DrawCircle(frame, kLayerThree, 7, CircleStyle::kFilled),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(0, 3), 0x00);
  EXPECT_EQ(frame.GetVoxelsXFast(1, 3), 0x3C);
  EXPECT_EQ(frame.GetVoxelsXFast(2, 3), 0x7E);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x7E);
  EXPECT_EQ(frame.GetVoxelsXFast(4, 3), 0x7E);
  EXPECT_EQ(frame.GetVoxelsXFast(5, 3), 0x7E);
  EXPECT_EQ(frame.GetVoxelsXFast(6, 3), 0x3C);
  EXPECT_EQ(frame.GetVoxelsXFast(7, 3), 0x00);
}

TEST(DrawCircleTest, LightsNothingBeyondItsPlane) {
  Frame frame;

  EXPECT_EQ(DrawCircle(frame, kLayerThree, 7, CircleStyle::kFilled),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(3, 4), 0x00);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 2), 0x00);
}

TEST(DrawCircleTest, LightsACircleAcrossX) {
  Frame frame;

  EXPECT_EQ(DrawCircle(frame, Plane{Axis::kX, 2}, 7, CircleStyle::kFilled),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x04);
  EXPECT_EQ(frame.GetVoxelsXFast(1, 3), 0x04);
  EXPECT_EQ(frame.GetVoxelsXFast(6, 4), 0x04);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 3), 0x00);
  EXPECT_EQ(frame.GetVoxelsXFast(7, 4), 0x00);
  EXPECT_EQ(frame.GetVoxelsXFast(1, 1), 0x00);
  EXPECT_EQ(frame.GetVoxelsXFast(6, 6), 0x00);
}

TEST(DrawCircleTest, LightsACircleAcrossY) {
  Frame frame;

  EXPECT_EQ(DrawCircle(frame, Plane{Axis::kY, 5}, 7, CircleStyle::kFilled),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(5, 3), 0x7E);
  EXPECT_EQ(frame.GetVoxelsXFast(5, 6), 0x3C);
  EXPECT_EQ(frame.GetVoxelsXFast(5, 0), 0x00);
  EXPECT_EQ(frame.GetVoxelsXFast(5, 7), 0x00);
  EXPECT_EQ(frame.GetVoxelsXFast(4, 3), 0x00);
}

TEST(DrawCircleTest, LightsACircleInTheLastPlane) {
  Frame frame;

  EXPECT_EQ(DrawCircle(frame, Plane{Axis::kZ, 7}, 7, CircleStyle::kFilled),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(3, 7), 0x7E);
}

TEST(DrawCircleTest, LightsNothingWithARadiusOfZero) {
  Frame frame;

  EXPECT_EQ(DrawCircle(frame, kLayerThree, 0, CircleStyle::kFilled),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x00);
}

TEST(DrawCircleTest, LightsNothingWithARadiusOfOne) {
  Frame frame;

  EXPECT_EQ(DrawCircle(frame, kLayerThree, 1, CircleStyle::kFilled),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x00);
}

TEST(DrawCircleTest, LightsTheFourVoxelsAroundTheCenterWithARadiusOfTwo) {
  Frame frame;

  EXPECT_EQ(DrawCircle(frame, kLayerThree, 2, CircleStyle::kFilled),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x18);
  EXPECT_EQ(frame.GetVoxelsXFast(4, 3), 0x18);
  EXPECT_EQ(frame.GetVoxelsXFast(2, 3), 0x00);
}

TEST(DrawCircleTest, LeavesTheCornersOfThePlaneOutWithARadiusOfNine) {
  Frame frame;

  EXPECT_EQ(DrawCircle(frame, Plane{Axis::kZ, 0}, 9, CircleStyle::kFilled),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x7E);
  EXPECT_EQ(frame.GetVoxelsXFast(7, 0), 0x7E);
}

TEST(DrawCircleTest, FillsThePlaneWithARadiusOfTen) {
  Frame frame;

  EXPECT_EQ(DrawCircle(frame, Plane{Axis::kZ, 0}, 10, CircleStyle::kFilled),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0xFF);
  EXPECT_EQ(frame.GetVoxelsXFast(7, 0), 0xFF);
}

TEST(DrawCircleTest, FillsThePlaneWithTheGreatestRadius) {
  Frame frame;

  EXPECT_EQ(DrawCircle(frame, Plane{Axis::kZ, 0}, 255, CircleStyle::kFilled),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0xFF);
}

TEST(DrawCircleTest, LightsTheRingButNotTheInside) {
  Frame frame;

  EXPECT_EQ(DrawCircle(frame, kLayerThree, 7, CircleStyle::kRing),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x42);
  EXPECT_EQ(frame.GetVoxelsXFast(2, 3), 0x42);
  EXPECT_EQ(frame.GetVoxelsXFast(1, 3), 0x3C);
  EXPECT_EQ(frame.GetVoxelsXFast(5, 3), 0x42);
  EXPECT_EQ(frame.GetVoxelsXFast(6, 3), 0x3C);
}

TEST(DrawCircleTest, LightsTheFourVoxelsAroundTheCenterAsTheRingOfTwo) {
  Frame frame;

  EXPECT_EQ(DrawCircle(frame, kLayerThree, 2, CircleStyle::kRing),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x18);
}

TEST(DrawCircleTest, LightsNothingAsTheRingOfOne) {
  Frame frame;

  EXPECT_EQ(DrawCircle(frame, kLayerThree, 1, CircleStyle::kRing),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x00);
}

TEST(DrawCircleTest, LightsTheCornersAndTheirNeighboursAsTheRingOfTen) {
  Frame frame;

  EXPECT_EQ(DrawCircle(frame, Plane{Axis::kZ, 0}, 10, CircleStyle::kRing),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0xC3);
}

TEST(DrawCircleTest, LightsTheCornersAloneAsTheRingOfEleven) {
  Frame frame;

  EXPECT_EQ(DrawCircle(frame, Plane{Axis::kZ, 0}, 11, CircleStyle::kRing),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x81);
  EXPECT_EQ(frame.GetVoxelsXFast(7, 0), 0x81);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 0), 0x00);
}

TEST(DrawCircleTest, LightsNothingAsTheRingOfTwelve) {
  Frame frame;

  EXPECT_EQ(DrawCircle(frame, Plane{Axis::kZ, 0}, 12, CircleStyle::kRing),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x00);
}

TEST(DrawCircleTest, LightsNothingAsTheRingOfTheGreatestRadius) {
  Frame frame;

  EXPECT_EQ(DrawCircle(frame, Plane{Axis::kZ, 0}, 255, CircleStyle::kRing),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x00);
}

TEST(DrawCircleTest, KeepsTheVoxelsLitBefore) {
  Frame frame;
  frame.SetVoxelsXFast(3, 3, 0x18);
  frame.SetVoxelsXFast(0, 3, 0x01);

  EXPECT_EQ(DrawCircle(frame, kLayerThree, 7, CircleStyle::kRing),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x5A);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 3), 0x01);
}

TEST(DrawCircleTest, RefusesAnAxisNoEnumeratorNames) {
  Frame frame;

  EXPECT_EQ(DrawCircle(frame, Plane{static_cast<Axis>(3), 3}, 7,
                       CircleStyle::kFilled),
            Error::kOutOfRange);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x00);
}

TEST(DrawCircleTest, RefusesAPlaneBeyondTheCube) {
  Frame frame;

  EXPECT_EQ(DrawCircle(frame, Plane{Axis::kZ, 8}, 7, CircleStyle::kFilled),
            Error::kOutOfRange);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x00);
}

TEST(DrawCircleTest, RefusesAStyleNoEnumeratorNames) {
  Frame frame;

  EXPECT_EQ(DrawCircle(frame, kLayerThree, 7, static_cast<CircleStyle>(2)),
            Error::kOutOfRange);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x00);
}

}  // namespace
}  // namespace ledcube
