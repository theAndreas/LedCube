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

// Tests a filled box 3 voxels long along each axis, by a row at each of its
// ends and in its middle.
TEST(DrawBoxTest, LightsEveryVoxelOfAFilledBox) {
  Frame frame;

  EXPECT_EQ(DrawBox(frame, Voxel{1, 2, 3}, Voxel{3, 4, 5}, BoxStyle::kFilled),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(2, 3), 0x0E);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 4), 0x0E);
  EXPECT_EQ(frame.GetVoxelsXFast(4, 5), 0x0E);
}

// Tests the rows next to the filled box on each side along y and z, which stay
// dark.
TEST(DrawBoxTest, LightsNothingAroundTheBox) {
  Frame frame;

  EXPECT_EQ(DrawBox(frame, Voxel{1, 2, 3}, Voxel{3, 4, 5}, BoxStyle::kFilled),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(1, 3), 0x00);
  EXPECT_EQ(frame.GetVoxelsXFast(5, 3), 0x00);
  EXPECT_EQ(frame.GetVoxelsXFast(2, 2), 0x00);
  EXPECT_EQ(frame.GetVoxelsXFast(2, 6), 0x00);
}

// Tests the walls of the box: a row on a wall is lit whole, the row through the
// middle at its two ends alone, where it crosses the walls across x.
TEST(DrawBoxTest, LightsTheWallsButNotTheInside) {
  Frame frame;

  EXPECT_EQ(DrawBox(frame, Voxel{1, 2, 3}, Voxel{3, 4, 5}, BoxStyle::kWalls),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(2, 3), 0x0E);
  EXPECT_EQ(frame.GetVoxelsXFast(2, 4), 0x0E);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x0E);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 4), 0x0A);
}

/*
 * Tests the edges of the box by how many faces across y and z a row lies on:
 * - on two, a row along an edge, lit whole;
 * - on one, lit at its two ends alone, where it crosses two edges;
 * - on none, through the middle, dark.
 */
TEST(DrawBoxTest, LightsTheEdgesAlone) {
  Frame frame;

  EXPECT_EQ(DrawBox(frame, Voxel{1, 2, 3}, Voxel{3, 4, 5}, BoxStyle::kEdges),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(2, 3), 0x0E);
  EXPECT_EQ(frame.GetVoxelsXFast(4, 5), 0x0E);
  EXPECT_EQ(frame.GetVoxelsXFast(2, 4), 0x0A);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 5), 0x0A);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 4), 0x00);
}

// Tests the edges of the largest box, which lie at 0 and 7 along each axis, the
// first and the last bit of a row.
TEST(DrawBoxTest, LightsTheEdgesOfTheWholeCube) {
  Frame frame;

  EXPECT_EQ(DrawBox(frame, Voxel{0, 0, 0}, Voxel{7, 7, 7}, BoxStyle::kEdges),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0xFF);
  EXPECT_EQ(frame.GetVoxelsXFast(7, 7), 0xFF);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 3), 0x81);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x00);
}

// Tests the corners of the filled box swapped, the far one first.
TEST(DrawBoxTest, TakesTheCornersInEitherOrder) {
  Frame frame;

  EXPECT_EQ(DrawBox(frame, Voxel{3, 4, 5}, Voxel{1, 2, 3}, BoxStyle::kFilled),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(2, 3), 0x0E);
  EXPECT_EQ(frame.GetVoxelsXFast(4, 5), 0x0E);
}

// Tests a box of the one voxel at the far corner of the cube, whose row lies on
// every face of the box at once.
TEST(DrawBoxTest, LightsOneVoxelWhereBothCornersAreOne) {
  Frame frame;

  EXPECT_EQ(DrawBox(frame, Voxel{7, 7, 7}, Voxel{7, 7, 7}, BoxStyle::kEdges),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(7, 7), 0x80);
}

// Tests a filled box of the one voxel at 0, 0 and 0, the lowest bit of the
// first row.
TEST(DrawBoxTest, LightsOneVoxelAtTheOrigin) {
  Frame frame;

  EXPECT_EQ(DrawBox(frame, Voxel{0, 0, 0}, Voxel{0, 0, 0}, BoxStyle::kFilled),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x01);
}

// Tests a box one voxel thick along x, a rectangle, whose walls across x meet,
// so that kWalls fills it, its middle too.
TEST(DrawBoxTest, FillsABoxThinAlongXWithWalls) {
  Frame frame;

  EXPECT_EQ(DrawBox(frame, Voxel{2, 2, 3}, Voxel{2, 4, 5}, BoxStyle::kWalls),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(2, 3), 0x04);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 4), 0x04);
}

// Tests the same rectangle with kEdges: its outline is lit, its middle at y 3
// and z 4 stays dark.
TEST(DrawBoxTest, OutlinesABoxThinAlongXWithEdges) {
  Frame frame;

  EXPECT_EQ(DrawBox(frame, Voxel{2, 2, 3}, Voxel{2, 4, 5}, BoxStyle::kEdges),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(2, 3), 0x04);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x04);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 4), 0x00);
}

// Tests a box one voxel thick along y, a rectangle, whose every row lies on its
// walls across y, so that kWalls fills it.
TEST(DrawBoxTest, FillsABoxThinAlongYWithWalls) {
  Frame frame;

  EXPECT_EQ(DrawBox(frame, Voxel{1, 3, 3}, Voxel{3, 3, 5}, BoxStyle::kWalls),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(3, 4), 0x0E);
}

// Tests the same rectangle with kEdges: its rows at z 3 and 5 are lit whole,
// the one between at its ends alone.
TEST(DrawBoxTest, OutlinesABoxThinAlongYWithEdges) {
  Frame frame;

  EXPECT_EQ(DrawBox(frame, Voxel{1, 3, 3}, Voxel{3, 3, 5}, BoxStyle::kEdges),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x0E);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 4), 0x0A);
}

// Tests a box of the whole layer at z 2, which kWalls lights whole, and nothing
// in the layer above.
TEST(DrawBoxTest, FillsABoxThinAlongZWithWalls) {
  Frame frame;

  EXPECT_EQ(DrawBox(frame, Voxel{0, 0, 2}, Voxel{7, 7, 2}, BoxStyle::kWalls),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(3, 2), 0xFF);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x00);
}

// Tests the same layer with kEdges: its rows at y 0 and 7 lit whole, those
// between at x 0 and 7 alone.
TEST(DrawBoxTest, OutlinesABoxThinAlongZWithEdges) {
  Frame frame;

  EXPECT_EQ(DrawBox(frame, Voxel{0, 0, 2}, Voxel{7, 7, 2}, BoxStyle::kEdges),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(0, 2), 0xFF);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 2), 0x81);
}

// Tests a voxel lit before in a row of the box beyond its end along x, and one
// outside it: both stay lit, as the box adds its voxels to a row.
TEST(DrawBoxTest, KeepsTheVoxelsLitBefore) {
  Frame frame;
  frame.SetVoxelsXFast(3, 4, 0x80);
  frame.SetVoxelsXFast(0, 0, 0x01);

  EXPECT_EQ(DrawBox(frame, Voxel{1, 2, 3}, Voxel{3, 4, 5}, BoxStyle::kFilled),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(3, 4), 0x8E);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x01);
}

// Tests a voxel lit before in the middle of a box with walls, which the walls
// leave lit rather than darken.
TEST(DrawBoxTest, KeepsTheVoxelsLitInsideAHollowBox) {
  Frame frame;
  frame.SetVoxelsXFast(3, 4, 0x04);

  EXPECT_EQ(DrawBox(frame, Voxel{1, 2, 3}, Voxel{3, 4, 5}, BoxStyle::kWalls),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(3, 4), 0x0E);
}

// Tests a corner at x 8, the first beyond the cube, and that nothing is lit.
TEST(DrawBoxTest, RefusesACornerBeyondTheCubeAlongX) {
  Frame frame;

  EXPECT_EQ(DrawBox(frame, Voxel{8, 0, 0}, Voxel{0, 0, 0}, BoxStyle::kFilled),
            Error::kOutOfRange);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x00);
}

// Tests a corner at y 8, the first beyond the cube, and that nothing is lit.
TEST(DrawBoxTest, RefusesACornerBeyondTheCubeAlongY) {
  Frame frame;

  EXPECT_EQ(DrawBox(frame, Voxel{0, 0, 0}, Voxel{0, 8, 0}, BoxStyle::kFilled),
            Error::kOutOfRange);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x00);
}

// Tests a corner at z 8, the first beyond the cube, and that nothing is lit.
TEST(DrawBoxTest, RefusesACornerBeyondTheCubeAlongZ) {
  Frame frame;

  EXPECT_EQ(DrawBox(frame, Voxel{0, 0, 8}, Voxel{0, 0, 0}, BoxStyle::kFilled),
            Error::kOutOfRange);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x00);
}

// Tests the style 3, the first after kEdges, and that nothing is lit.
TEST(DrawBoxTest, RefusesAStyleNoEnumeratorNames) {
  Frame frame;

  EXPECT_EQ(
      DrawBox(frame, Voxel{1, 2, 3}, Voxel{3, 4, 5}, static_cast<BoxStyle>(3)),
      Error::kOutOfRange);
  EXPECT_EQ(frame.GetVoxelsXFast(2, 3), 0x00);
}

// Tests a radius of 1 half voxel, short of the voxels next to the center, which
// lie half a voxel from it along each axis, 3 squared.
TEST(DrawSphereTest, LightsNothingWithARadiusOfOne) {
  Frame frame;

  EXPECT_EQ(DrawSphere(frame, 1, SphereStyle::kFilled), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x00);
}

// Tests a radius of 2 half voxels, whose square 4 holds the eight voxels about
// the center, 3 squared from it, and no other, 11 at least.
TEST(DrawSphereTest, LightsTheEightVoxelsAroundTheCenterWithARadiusOfTwo) {
  Frame frame;

  EXPECT_EQ(DrawSphere(frame, 2, SphereStyle::kFilled), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x18);
  EXPECT_EQ(frame.GetVoxelsXFast(4, 4), 0x18);
  EXPECT_EQ(frame.GetVoxelsXFast(2, 3), 0x00);
}

/*
 * Tests a radius of 7 half voxels, 49 squared, by rows along x at a growing
 * squared distance across y and z:
 * - the row 2 from the center is lit from x 1 to 6;
 * - the rows 26 and 34 from it from x 2 to 5;
 * - the rows 50 from it, beyond the radius, not at all.
 */
TEST(DrawSphereTest, LightsEachRowWithinTheRadius) {
  Frame frame;

  EXPECT_EQ(DrawSphere(frame, 7, SphereStyle::kFilled), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x7E);
  EXPECT_EQ(frame.GetVoxelsXFast(1, 3), 0x3C);
  EXPECT_EQ(frame.GetVoxelsXFast(2, 1), 0x3C);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 3), 0x00);
  EXPECT_EQ(frame.GetVoxelsXFast(1, 1), 0x00);
}

// Tests a radius of 12, 144 squared, short of the corners at 147: the rows
// along the edges of the cube lack their two ends.
TEST(DrawSphereTest, LeavesTheCornersOutWithARadiusOfTwelve) {
  Frame frame;

  EXPECT_EQ(DrawSphere(frame, 12, SphereStyle::kFilled), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x7E);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 3), 0xFF);
}

// Tests 13, the least radius whose square, 169, holds the corners at 147.
TEST(DrawSphereTest, FillsTheCubeWithARadiusOfThirteen) {
  Frame frame;

  EXPECT_EQ(DrawSphere(frame, 13, SphereStyle::kFilled), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0xFF);
  EXPECT_EQ(frame.GetVoxelsXFast(7, 7), 0xFF);
}

// Tests 255, whose square no byte holds, which fills the cube as 13 does.
TEST(DrawSphereTest, FillsTheCubeWithTheGreatestRadius) {
  Frame frame;

  EXPECT_EQ(DrawSphere(frame, 255, SphereStyle::kFilled), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0xFF);
}

/*
 * Tests a shell of 7, whose inside of 5 stays dark: the row through the middle
 * is lit at x 1 and 6 alone, a row beyond the inside whole, as in the filled
 * sphere.
 */
TEST(DrawSphereTest, LightsTheShellButNotTheInside) {
  Frame frame;

  EXPECT_EQ(DrawSphere(frame, 7, SphereStyle::kShell), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x42);
  EXPECT_EQ(frame.GetVoxelsXFast(1, 3), 0x3C);
}

// Tests a shell of 2, which has no inside one voxel less, so that it is the
// filled sphere of 2.
TEST(DrawSphereTest, LightsTheEightVoxelsAroundTheCenterAsTheShellOfTwo) {
  Frame frame;

  EXPECT_EQ(DrawSphere(frame, 2, SphereStyle::kShell), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x18);
}

// Tests a shell of 1, as empty as the sphere of 1.
TEST(DrawSphereTest, LightsNothingAsTheShellOfOne) {
  Frame frame;

  EXPECT_EQ(DrawSphere(frame, 1, SphereStyle::kShell), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x00);
}

// Tests a radius of 0, which holds not even the voxels next to the center.
TEST(DrawSphereTest, LightsNothingWithARadiusOfZero) {
  Frame frame;

  EXPECT_EQ(DrawSphere(frame, 0, SphereStyle::kFilled), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x00);
}

// Tests a row of the shell of 7 beside the middle, 10 squared across, which the
// inside of 5 still reaches: one voxel at each end stays lit.
TEST(DrawSphereTest, LeavesTheShellOneVoxelThick) {
  Frame frame;

  EXPECT_EQ(DrawSphere(frame, 7, SphereStyle::kShell), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(2, 3), 0x42);
}

// Tests a shell of 4, whose inside of 2 holds the eight voxels about the
// center, which stay dark.
TEST(DrawSphereTest, LeavesTheEightVoxelsAroundTheCenterDarkInTheShellOfFour) {
  Frame frame;

  EXPECT_EQ(DrawSphere(frame, 4, SphereStyle::kShell), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x24);
}

// Tests a shell of 14, mostly beyond the cube, whose inside of 12 holds all of
// it but the corners.
TEST(DrawSphereTest, LightsTheCornersAloneAsTheShellOfFourteen) {
  Frame frame;

  EXPECT_EQ(DrawSphere(frame, 14, SphereStyle::kShell), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x81);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 3), 0x00);
}

// Tests a shell of 255, whose inside, as every radius from 13 on, holds the
// whole cube.
TEST(DrawSphereTest, LightsNothingAsTheShellOfTheGreatestRadius) {
  Frame frame;

  EXPECT_EQ(DrawSphere(frame, 255, SphereStyle::kShell), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x00);
}

// Tests voxels lit before at the ends of a row of the sphere and at a corner
// beyond it: all stay lit.
TEST(DrawSphereTest, KeepsTheVoxelsLitBefore) {
  Frame frame;
  frame.SetVoxelsXFast(3, 3, 0x81);
  frame.SetVoxelsXFast(0, 0, 0x01);

  EXPECT_EQ(DrawSphere(frame, 7, SphereStyle::kFilled), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0xFF);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x01);
}

// Tests the voxels next to the center lit before inside a shell of 7, which
// stay lit.
TEST(DrawSphereTest, KeepsTheVoxelsLitInsideTheShell) {
  Frame frame;
  frame.SetVoxelsXFast(3, 3, 0x18);

  EXPECT_EQ(DrawSphere(frame, 7, SphereStyle::kShell), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x5A);
}

// Tests the style 2, the first after kShell, and that nothing is lit.
TEST(DrawSphereTest, RefusesAStyleNoEnumeratorNames) {
  Frame frame;

  EXPECT_EQ(DrawSphere(frame, 7, static_cast<SphereStyle>(2)),
            Error::kOutOfRange);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x00);
}

// Tests a line from a voxel to itself, of no step.
TEST(DrawLineTest, LightsOneVoxelWhereBothEndsAreOne) {
  Frame frame;

  EXPECT_EQ(DrawLine(frame, Voxel{2, 3, 4}, Voxel{2, 3, 4}), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(3, 4), 0x04);
}

// Tests a line along x alone, whose other axes never step.
TEST(DrawLineTest, LightsALineAlongX) {
  Frame frame;

  EXPECT_EQ(DrawLine(frame, Voxel{1, 2, 3}, Voxel{5, 2, 3}), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(2, 3), 0x3E);
}

// Tests a line through the whole cube along y, at both its ends and in its
// middle, and not beside it.
TEST(DrawLineTest, LightsALineAlongY) {
  Frame frame;

  EXPECT_EQ(DrawLine(frame, Voxel{2, 0, 3}, Voxel{2, 7, 3}), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(0, 3), 0x04);
  EXPECT_EQ(frame.GetVoxelsXFast(4, 3), 0x04);
  EXPECT_EQ(frame.GetVoxelsXFast(7, 3), 0x04);
  EXPECT_EQ(frame.GetVoxelsXFast(4, 4), 0x00);
}

// Tests a line through the whole cube along z, at both its ends, and not beside
// it.
TEST(DrawLineTest, LightsALineAlongZ) {
  Frame frame;

  EXPECT_EQ(DrawLine(frame, Voxel{2, 3, 0}, Voxel{2, 3, 7}), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(3, 0), 0x04);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 7), 0x04);
  EXPECT_EQ(frame.GetVoxelsXFast(4, 4), 0x00);
}

// Tests the diagonal of the cube, whose three axes step each time.
TEST(DrawLineTest, LightsTheDiagonalOfTheCube) {
  Frame frame;

  EXPECT_EQ(DrawLine(frame, Voxel{0, 0, 0}, Voxel{7, 7, 7}), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x01);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x08);
  EXPECT_EQ(frame.GetVoxelsXFast(7, 7), 0x80);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 4), 0x00);
}

// Tests a line 7 long along x and 3 along y: y steps at every second voxel, so
// that each row it crosses holds two.
TEST(DrawLineTest, StepsTheShorterAxisByItsError) {
  Frame frame;

  EXPECT_EQ(DrawLine(frame, Voxel{0, 0, 0}, Voxel{7, 3, 0}), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x03);
  EXPECT_EQ(frame.GetVoxelsXFast(1, 0), 0x0C);
  EXPECT_EQ(frame.GetVoxelsXFast(2, 0), 0x30);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 0), 0xC0);
}

// Tests a line that y, the longest axis, runs down by 7 while x and z run up by
// 4, so that each axis steps by its own error in its own direction.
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

/*
 * Tests the ends swapped: from 0, 0, 0 Bresenham lights 1, 1, 0, from 2, 1, 0
 * the other way 1, 0, 0; the ends are put in order first, so that the line is
 * the same.
 */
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

// Tests ends of the same x, the later first: from 0, 0, 0 Bresenham lights 0,
// 1, 1, from 0, 1, 2 the other way 0, 0, 1; the ends are put in order by y.
TEST(DrawLineTest, LightsTheSameLineInEitherOrderWithTheSameX) {
  Frame frame;

  EXPECT_EQ(DrawLine(frame, Voxel{0, 1, 2}, Voxel{0, 0, 0}), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x01);
  EXPECT_EQ(frame.GetVoxelsXFast(1, 1), 0x01);
  EXPECT_EQ(frame.GetVoxelsXFast(1, 2), 0x01);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 1), 0x00);
}

// Tests a voxel lit before in the row of a line along x, beyond its end, which
// stays lit.
TEST(DrawLineTest, KeepsTheVoxelsLitBefore) {
  Frame frame;
  frame.SetVoxelsXFast(2, 3, 0x80);

  EXPECT_EQ(DrawLine(frame, Voxel{1, 2, 3}, Voxel{5, 2, 3}), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(2, 3), 0xBE);
}

// Tests a first end at x 8, the first beyond the cube, and that nothing is lit.
TEST(DrawLineTest, RefusesAnEndBeyondTheCubeAlongX) {
  Frame frame;

  EXPECT_EQ(DrawLine(frame, Voxel{8, 0, 0}, Voxel{0, 0, 0}),
            Error::kOutOfRange);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x00);
}

// Tests a second end at y 8, the first beyond the cube, and that nothing is
// lit.
TEST(DrawLineTest, RefusesAnEndBeyondTheCubeAlongY) {
  Frame frame;

  EXPECT_EQ(DrawLine(frame, Voxel{0, 0, 0}, Voxel{0, 8, 0}),
            Error::kOutOfRange);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x00);
}

// Tests a first end at z 8, the first beyond the cube, and that nothing is lit.
TEST(DrawLineTest, RefusesAnEndBeyondTheCubeAlongZ) {
  Frame frame;

  EXPECT_EQ(DrawLine(frame, Voxel{0, 0, 8}, Voxel{0, 0, 0}),
            Error::kOutOfRange);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x00);
}

/*
 * Tests a disc of 7 half voxels, 49 squared, about the central axis in the
 * layer at z 3, by each of its rows along x:
 * - at y 2 to 5, near the middle, lit from x 1 to 6;
 * - at y 1 and 6, 25 squared from it, from x 2 to 5;
 * - at y 0 and 7, 49 squared from it, not at all.
 */
TEST(DrawCircleTest, LightsEachRowOfALayerWithinTheRadius) {
  Frame frame;

  EXPECT_EQ(DrawCircle(frame, Plane{Axis::kZ, 3}, 7, CircleStyle::kFilled),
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

// Tests the layers right above and below the disc at z 3, which stay dark.
TEST(DrawCircleTest, LightsNothingBeyondItsPlane) {
  Frame frame;

  EXPECT_EQ(DrawCircle(frame, Plane{Axis::kZ, 3}, 7, CircleStyle::kFilled),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(3, 4), 0x00);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 2), 0x00);
}

/*
 * Tests a disc of 7 in the plane at x 2, whose axes are y and z: x 2 alone is
 * lit, in the rows 26 squared from the center or nearer, not in those 50 from
 * it.
 */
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

// Tests a disc of 7 in the plane at y 5, whose axes are z and x: its rows along
// x as in a layer, and nothing at y 4 beside it.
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

// Tests the plane at z 7, the last within the cube.
TEST(DrawCircleTest, LightsACircleInTheLastPlane) {
  Frame frame;

  EXPECT_EQ(DrawCircle(frame, Plane{Axis::kZ, 7}, 7, CircleStyle::kFilled),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(3, 7), 0x7E);
}

// Tests a radius of 0, which holds not even the voxels next to the center.
TEST(DrawCircleTest, LightsNothingWithARadiusOfZero) {
  Frame frame;

  EXPECT_EQ(DrawCircle(frame, Plane{Axis::kZ, 3}, 0, CircleStyle::kFilled),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x00);
}

// Tests a radius of 1, short of the voxels next to the center, which lie 2
// squared half voxels from it in a plane.
TEST(DrawCircleTest, LightsNothingWithARadiusOfOne) {
  Frame frame;

  EXPECT_EQ(DrawCircle(frame, Plane{Axis::kZ, 3}, 1, CircleStyle::kFilled),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x00);
}

// Tests a radius of 2, whose square 4 holds the four voxels about the center, 2
// squared from it, and no other, 10 at least.
TEST(DrawCircleTest, LightsTheFourVoxelsAroundTheCenterWithARadiusOfTwo) {
  Frame frame;

  EXPECT_EQ(DrawCircle(frame, Plane{Axis::kZ, 3}, 2, CircleStyle::kFilled),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x18);
  EXPECT_EQ(frame.GetVoxelsXFast(4, 3), 0x18);
  EXPECT_EQ(frame.GetVoxelsXFast(2, 3), 0x00);
}

// Tests a radius of 9, 81 squared, short of the plane's corners at 98: the rows
// at its edges lack their two ends.
TEST(DrawCircleTest, LeavesTheCornersOfThePlaneOutWithARadiusOfNine) {
  Frame frame;

  EXPECT_EQ(DrawCircle(frame, Plane{Axis::kZ, 0}, 9, CircleStyle::kFilled),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x7E);
  EXPECT_EQ(frame.GetVoxelsXFast(7, 0), 0x7E);
}

// Tests 10, the least radius whose square, 100, holds the plane's corners at
// 98.
TEST(DrawCircleTest, FillsThePlaneWithARadiusOfTen) {
  Frame frame;

  EXPECT_EQ(DrawCircle(frame, Plane{Axis::kZ, 0}, 10, CircleStyle::kFilled),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0xFF);
  EXPECT_EQ(frame.GetVoxelsXFast(7, 0), 0xFF);
}

// Tests 255, whose square no byte holds, which fills the plane as 10 does.
TEST(DrawCircleTest, FillsThePlaneWithTheGreatestRadius) {
  Frame frame;

  EXPECT_EQ(DrawCircle(frame, Plane{Axis::kZ, 0}, 255, CircleStyle::kFilled),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0xFF);
}

/*
 * Tests a ring of 7, whose inside of 5 stays dark: the rows near the middle are
 * lit at x 1 and 6 alone, those at y 1 and 6, beyond the inside, whole as in
 * the disc.
 */
TEST(DrawCircleTest, LightsTheRingButNotTheInside) {
  Frame frame;

  EXPECT_EQ(DrawCircle(frame, Plane{Axis::kZ, 3}, 7, CircleStyle::kRing),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x42);
  EXPECT_EQ(frame.GetVoxelsXFast(2, 3), 0x42);
  EXPECT_EQ(frame.GetVoxelsXFast(1, 3), 0x3C);
  EXPECT_EQ(frame.GetVoxelsXFast(5, 3), 0x42);
  EXPECT_EQ(frame.GetVoxelsXFast(6, 3), 0x3C);
}

// Tests a ring of 2, which has no inside one voxel less, so that it is the disc
// of 2.
TEST(DrawCircleTest, LightsTheFourVoxelsAroundTheCenterAsTheRingOfTwo) {
  Frame frame;

  EXPECT_EQ(DrawCircle(frame, Plane{Axis::kZ, 3}, 2, CircleStyle::kRing),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x18);
}

// Tests a ring of 1, as empty as the disc of 1.
TEST(DrawCircleTest, LightsNothingAsTheRingOfOne) {
  Frame frame;

  EXPECT_EQ(DrawCircle(frame, Plane{Axis::kZ, 3}, 1, CircleStyle::kRing),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x00);
}

// Tests a ring of 10, whose inside of 8, 64 squared, holds the row at the edge
// y 0 but for its two voxels at each end.
TEST(DrawCircleTest, LightsTheCornersAndTheirNeighboursAsTheRingOfTen) {
  Frame frame;

  EXPECT_EQ(DrawCircle(frame, Plane{Axis::kZ, 0}, 10, CircleStyle::kRing),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0xC3);
}

// Tests a ring of 11, whose inside of 9, 81 squared, holds the plane but for
// its four corners at 98.
TEST(DrawCircleTest, LightsTheCornersAloneAsTheRingOfEleven) {
  Frame frame;

  EXPECT_EQ(DrawCircle(frame, Plane{Axis::kZ, 0}, 11, CircleStyle::kRing),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x81);
  EXPECT_EQ(frame.GetVoxelsXFast(7, 0), 0x81);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 0), 0x00);
}

// Tests a ring of 12, whose inside of 10 holds the whole plane.
TEST(DrawCircleTest, LightsNothingAsTheRingOfTwelve) {
  Frame frame;

  EXPECT_EQ(DrawCircle(frame, Plane{Axis::kZ, 0}, 12, CircleStyle::kRing),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x00);
}

// Tests a ring of 255, whose inside, as every radius from 10 on, holds the
// whole plane.
TEST(DrawCircleTest, LightsNothingAsTheRingOfTheGreatestRadius) {
  Frame frame;

  EXPECT_EQ(DrawCircle(frame, Plane{Axis::kZ, 0}, 255, CircleStyle::kRing),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x00);
}

// Tests voxels lit before inside the ring of 7 and beyond it, at the edge of
// its layer: all stay lit.
TEST(DrawCircleTest, KeepsTheVoxelsLitBefore) {
  Frame frame;
  frame.SetVoxelsXFast(3, 3, 0x18);
  frame.SetVoxelsXFast(0, 3, 0x01);

  EXPECT_EQ(DrawCircle(frame, Plane{Axis::kZ, 3}, 7, CircleStyle::kRing),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x5A);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 3), 0x01);
}

// Tests the axis 3, the first after kZ, and that nothing is lit.
TEST(DrawCircleTest, RefusesAnAxisNoEnumeratorNames) {
  Frame frame;

  EXPECT_EQ(DrawCircle(frame, Plane{static_cast<Axis>(3), 3}, 7,
                       CircleStyle::kFilled),
            Error::kOutOfRange);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x00);
}

// Tests the plane at z 8, the first beyond the cube, and that nothing is lit.
TEST(DrawCircleTest, RefusesAPlaneBeyondTheCube) {
  Frame frame;

  EXPECT_EQ(DrawCircle(frame, Plane{Axis::kZ, 8}, 7, CircleStyle::kFilled),
            Error::kOutOfRange);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x00);
}

// Tests the style 2, the first after kRing, and that nothing is lit.
TEST(DrawCircleTest, RefusesAStyleNoEnumeratorNames) {
  Frame frame;

  EXPECT_EQ(
      DrawCircle(frame, Plane{Axis::kZ, 3}, 7, static_cast<CircleStyle>(2)),
      Error::kOutOfRange);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x00);
}

}  // namespace
}  // namespace ledcube
