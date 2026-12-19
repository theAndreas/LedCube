// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/graphics/transform.h"

#include <Utl.h>
#include <gtest/gtest.h>
#include <stdint.h>
#include <utl/status.h>

#include "ledcube/Error.h"
#include "ledcube/Frame.h"

namespace ledcube {
namespace {

/*!
 * Test that the circle 5, the first after the innermost, 4, is refused.
 */
TEST(TransformTest, RefusesACircleBeyondTheCube) {
  Frame frame;

  EXPECT_EQ(ShiftCircle(frame, Axis::kZ, RotationDirection::kClockwise, 5),
            Error::kOutOfRange);
}

/*!
 * Test that the row at y 7, the last of the rows that each layer moves down,
 * moves from z 1 to 0.
 */
TEST(TransformTest, ShiftsTheLastRowDownward) {
  Frame frame;
  frame.SetVoxelsX(7, 1, 0x08);

  ShiftDownward(frame);

  EXPECT_EQ(frame.GetVoxelsX(7, 0), 0x08);
  EXPECT_EQ(frame.GetVoxelsX(7, 1), 0x00);
}

/*!
 * Test that a voxel in the middle of a row, at x 3, which neither end of the
 * row touches, moves to x 2.
 */
TEST(TransformTest, ShiftsAVoxelForward) {
  Frame frame;
  frame.SetVoxelsX(1, 0, 0x08);

  ShiftForward(frame);

  EXPECT_EQ(frame.GetVoxelsX(1, 0), 0x04);
}

/*!
 * Test that the voxel at x 0 leaves the cube without rotate.
 */
TEST(TransformTest, DropsTheFrontVoxelShiftingForward) {
  Frame frame;
  frame.SetVoxelsX(1, 0, 0x01);

  ShiftForward(frame);

  EXPECT_EQ(frame.GetVoxelsX(1, 0), 0x00);
}

/*!
 * Test that the voxel at x 0 comes in again at x 7 with rotate.
 */
TEST(TransformTest, TurnsTheFrontVoxelToTheBackShiftingForward) {
  Frame frame;
  frame.SetVoxelsX(1, 0, 0x01);

  ShiftForward(frame, true);

  EXPECT_EQ(frame.GetVoxelsX(1, 0), 0x80);
}

/*!
 * Test that a voxel in the middle of a row, at x 3, which neither end of the
 * row touches, moves to x 4.
 */
TEST(TransformTest, ShiftsAVoxelBackward) {
  Frame frame;
  frame.SetVoxelsX(1, 0, 0x08);

  ShiftBackward(frame);

  EXPECT_EQ(frame.GetVoxelsX(1, 0), 0x10);
}

/*!
 * Test that the voxel at x 7 leaves the cube without rotate.
 */
TEST(TransformTest, DropsTheBackVoxelShiftingBackward) {
  Frame frame;
  frame.SetVoxelsX(1, 0, 0x80);

  ShiftBackward(frame);

  EXPECT_EQ(frame.GetVoxelsX(1, 0), 0x00);
}

/*!
 * Test that the voxel at x 7 comes in again at x 0 with rotate.
 */
TEST(TransformTest, TurnsTheBackVoxelToTheFrontShiftingBackward) {
  Frame frame;
  frame.SetVoxelsX(1, 0, 0x80);

  ShiftBackward(frame, true);

  EXPECT_EQ(frame.GetVoxelsX(1, 0), 0x01);
}

/*!
 * Test that a row at z 0 moves to z 1 and no farther.
 */
TEST(TransformTest, ShiftsARowUpward) {
  Frame frame;
  frame.SetVoxelsX(1, 0, 0x08);

  ShiftUpward(frame);

  EXPECT_EQ(frame.GetVoxelsX(1, 1), 0x08);
  EXPECT_EQ(frame.GetVoxelsX(1, 0), 0x00);
  EXPECT_EQ(frame.GetVoxelsX(1, 2), 0x00);
}

/*!
 * Test that two shifts in turn move a row from z 0 to 2, the second moving what
 * the first moved.
 */
TEST(TransformTest, AddsTwoShiftsUp) {
  Frame frame;
  frame.SetVoxelsX(1, 0, 0x08);

  ShiftUpward(frame);
  ShiftUpward(frame);

  EXPECT_EQ(frame.GetVoxelsX(1, 2), 0x08);
  EXPECT_EQ(frame.GetVoxelsX(1, 1), 0x00);
}

/*!
 * Test that the row at z 7 leaves the cube without rotate and comes in nowhere.
 */
TEST(TransformTest, DropsTheTopRowShiftingUpward) {
  Frame frame;
  frame.SetVoxelsX(1, 7, 0x08);

  ShiftUpward(frame);

  EXPECT_EQ(frame.GetVoxelsX(1, 0), 0x00);
  EXPECT_EQ(frame.GetVoxelsX(1, 7), 0x00);
}

/*!
 * Test that the row at z 7 comes in again at z 0 with rotate.
 */
TEST(TransformTest, TurnsTheTopRowToTheBottomShiftingUpward) {
  Frame frame;
  frame.SetVoxelsX(1, 7, 0x08);

  ShiftUpward(frame, true);

  EXPECT_EQ(frame.GetVoxelsX(1, 0), 0x08);
}

/*!
 * Test that a row at z 1 moves to z 0.
 */
TEST(TransformTest, ShiftsARowDownward) {
  Frame frame;
  frame.SetVoxelsX(1, 1, 0x08);

  ShiftDownward(frame);

  EXPECT_EQ(frame.GetVoxelsX(1, 0), 0x08);
  EXPECT_EQ(frame.GetVoxelsX(1, 1), 0x00);
}

/*!
 * Test that the row at z 0 leaves the cube without rotate and comes in nowhere.
 */
TEST(TransformTest, DropsTheBottomRowShiftingDownward) {
  Frame frame;
  frame.SetVoxelsX(1, 0, 0x08);

  ShiftDownward(frame);

  EXPECT_EQ(frame.GetVoxelsX(1, 0), 0x00);
  EXPECT_EQ(frame.GetVoxelsX(1, 7), 0x00);
}

/*!
 * Test that the row at z 0 comes in again at z 7 with rotate.
 */
TEST(TransformTest, TurnsTheBottomRowToTheTopShiftingDownward) {
  Frame frame;
  frame.SetVoxelsX(1, 0, 0x08);

  ShiftDownward(frame, true);

  EXPECT_EQ(frame.GetVoxelsX(1, 7), 0x08);
}

/*!
 * Test that a row at y 3 moves to y 2.
 */
TEST(TransformTest, ShiftsARowLeft) {
  Frame frame;
  frame.SetVoxelsX(3, 0, 0x08);

  ShiftLeft(frame);

  EXPECT_EQ(frame.GetVoxelsX(2, 0), 0x08);
  EXPECT_EQ(frame.GetVoxelsX(3, 0), 0x00);
}

/*!
 * Test that the row at y 0 leaves the cube without rotate and comes in nowhere.
 */
TEST(TransformTest, DropsTheLeftRowShiftingLeft) {
  Frame frame;
  frame.SetVoxelsX(0, 0, 0x08);

  ShiftLeft(frame);

  EXPECT_EQ(frame.GetVoxelsX(0, 0), 0x00);
  EXPECT_EQ(frame.GetVoxelsX(7, 0), 0x00);
}

/*!
 * Test that the row at y 0 comes in again at y 7 with rotate.
 */
TEST(TransformTest, TurnsTheLeftRowToTheRightShiftingLeft) {
  Frame frame;
  frame.SetVoxelsX(0, 0, 0x08);

  ShiftLeft(frame, true);

  EXPECT_EQ(frame.GetVoxelsX(7, 0), 0x08);
}

/*!
 * Test that a row at y 3 moves to y 4 and no farther.
 */
TEST(TransformTest, ShiftsARowRight) {
  Frame frame;
  frame.SetVoxelsX(3, 0, 0x08);

  ShiftRight(frame);

  EXPECT_EQ(frame.GetVoxelsX(4, 0), 0x08);
  EXPECT_EQ(frame.GetVoxelsX(3, 0), 0x00);
  EXPECT_EQ(frame.GetVoxelsX(5, 0), 0x00);
}

/*!
 * Test that the row at y 7 leaves the cube without rotate and comes in nowhere.
 */
TEST(TransformTest, DropsTheRightRowShiftingRight) {
  Frame frame;
  frame.SetVoxelsX(7, 0, 0x08);

  ShiftRight(frame);

  EXPECT_EQ(frame.GetVoxelsX(0, 0), 0x00);
  EXPECT_EQ(frame.GetVoxelsX(7, 0), 0x00);
}

/*!
 * Test that the row at y 7 comes in again at y 0 with rotate.
 */
TEST(TransformTest, TurnsTheRightRowToTheLeftShiftingRight) {
  Frame frame;
  frame.SetVoxelsX(7, 0, 0x08);

  ShiftRight(frame, true);

  EXPECT_EQ(frame.GetVoxelsX(0, 0), 0x08);
}

/*!
 * Test that the circle 0, before the outermost, 1, is refused.
 */
TEST(TransformTest, RefusesTheCircleZero) {
  Frame frame;

  EXPECT_EQ(ShiftCircle(frame, Axis::kZ, RotationDirection::kClockwise, 0),
            Error::kOutOfRange);
}

/*!
 * Test that a voxel on the edge at x 0 of the outer circle moves one voxel
 * along it, from y 3 to 2.
 */
TEST(TransformTest, TurnsTheOuterCircleClockwiseAboutZ) {
  Frame frame;
  frame.SetVoxel(0, 3, 0);

  EXPECT_EQ(ShiftCircle(frame, Axis::kZ, RotationDirection::kClockwise, 1),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxel(0, 2, 0), 1);
  EXPECT_EQ(frame.GetVoxel(0, 3, 0), 0);
}

/*!
 * Test that two turns in turn move a voxel from y 3 to 1, the second moving
 * what the first moved.
 */
TEST(TransformTest, AddsTwoTurnsOfACircleUp) {
  Frame frame;
  frame.SetVoxel(0, 3, 0);

  EXPECT_EQ(ShiftCircle(frame, Axis::kZ, RotationDirection::kClockwise, 1),
            utl::Status::Ok());
  EXPECT_EQ(ShiftCircle(frame, Axis::kZ, RotationDirection::kClockwise, 1),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxel(0, 1, 0), 1);
  EXPECT_EQ(frame.GetVoxel(0, 2, 0), 0);
  EXPECT_EQ(frame.GetVoxel(0, 3, 0), 0);
}

/*!
 * Test that the corner at x 0 and y 0, the first voxel of the circle, goes
 * round to its last, at x 1.
 */
TEST(TransformTest, TurnsACornerClockwiseAboutZ) {
  Frame frame;
  frame.SetVoxel(0, 0, 0);

  EXPECT_EQ(ShiftCircle(frame, Axis::kZ, RotationDirection::kClockwise, 1),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxel(1, 0, 0), 1);
  EXPECT_EQ(frame.GetVoxel(0, 0, 0), 0);
}

/*!
 * Test that a voxel on the edge at y 0 of the outer circle moves the other way
 * along it, from x 3 to 2.
 */
TEST(TransformTest, TurnsTheOuterCircleCounterclockwiseAboutZ) {
  Frame frame;
  frame.SetVoxel(3, 0, 0);

  EXPECT_EQ(
      ShiftCircle(frame, Axis::kZ, RotationDirection::kCounterclockwise, 1),
      utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxel(2, 0, 0), 1);
  EXPECT_EQ(frame.GetVoxel(3, 0, 0), 0);
}

/*!
 * Test that the corner at x 0 and y 0 moves the other way, up its first edge to
 * y 1.
 */
TEST(TransformTest, TurnsACornerCounterclockwiseAboutZ) {
  Frame frame;
  frame.SetVoxel(0, 0, 0);

  EXPECT_EQ(
      ShiftCircle(frame, Axis::kZ, RotationDirection::kCounterclockwise, 1),
      utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxel(0, 1, 0), 1);
  EXPECT_EQ(frame.GetVoxel(0, 0, 0), 0);
}

/*!
 * Test that a voxel of the innermost circle, 4, of 2 by 2 voxels, whose edges
 * are one step long, moves from y 4 to 3.
 */
TEST(TransformTest, TurnsTheInnerCircleAboutZ) {
  Frame frame;
  frame.SetVoxel(3, 4, 0);

  EXPECT_EQ(ShiftCircle(frame, Axis::kZ, RotationDirection::kClockwise, 4),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxel(3, 3, 0), 1);
  EXPECT_EQ(frame.GetVoxel(3, 4, 0), 0);
}

/*!
 * Test that a voxel in the layer at z 7, the last, moves too, so that every
 * plane across the axis turns, not the first alone.
 */
TEST(TransformTest, TurnsTheCircleOfEveryLayerAboutZ) {
  Frame frame;
  frame.SetVoxel(0, 3, 7);

  EXPECT_EQ(ShiftCircle(frame, Axis::kZ, RotationDirection::kClockwise, 1),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxel(0, 2, 7), 1);
}

/*!
 * Test that a voxel on the edge at y 0 of the outer circle across x moves along
 * z from 3 to 2.
 */
TEST(TransformTest, TurnsTheOuterCircleClockwiseAboutX) {
  Frame frame;
  frame.SetVoxel(0, 0, 3);

  EXPECT_EQ(ShiftCircle(frame, Axis::kX, RotationDirection::kClockwise, 1),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxel(0, 0, 2), 1);
  EXPECT_EQ(frame.GetVoxel(0, 0, 3), 0);
}

/*!
 * Test that the corner at y 0 and z 0, the first voxel of the circle, goes
 * round to its last, at y 1.
 */
TEST(TransformTest, TurnsACornerClockwiseAboutX) {
  Frame frame;
  frame.SetVoxel(0, 0, 0);

  EXPECT_EQ(ShiftCircle(frame, Axis::kX, RotationDirection::kClockwise, 1),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxel(0, 1, 0), 1);
  EXPECT_EQ(frame.GetVoxel(0, 0, 0), 0);
}

/*!
 * Test that a voxel on the edge at z 0 of the outer circle across x moves the
 * other way, from y 3 to 2.
 */
TEST(TransformTest, TurnsTheOuterCircleCounterclockwiseAboutX) {
  Frame frame;
  frame.SetVoxel(0, 3, 0);

  EXPECT_EQ(
      ShiftCircle(frame, Axis::kX, RotationDirection::kCounterclockwise, 1),
      utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxel(0, 2, 0), 1);
  EXPECT_EQ(frame.GetVoxel(0, 3, 0), 0);
}

/*!
 * Test that a voxel in the plane at x 7, the last, moves too, so that every
 * plane across the axis turns.
 */
TEST(TransformTest, TurnsTheCircleOfEveryPlaneAboutX) {
  Frame frame;
  frame.SetVoxel(7, 0, 3);

  EXPECT_EQ(ShiftCircle(frame, Axis::kX, RotationDirection::kClockwise, 1),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxel(7, 0, 2), 1);
  EXPECT_EQ(frame.GetVoxel(7, 0, 3), 0);
}

/*!
 * Test that a voxel on the edge at z 0 of the outer circle across y moves along
 * x from 3 to 2.
 */
TEST(TransformTest, TurnsTheOuterCircleClockwiseAboutY) {
  Frame frame;
  frame.SetVoxel(3, 0, 0);

  EXPECT_EQ(ShiftCircle(frame, Axis::kY, RotationDirection::kClockwise, 1),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxel(2, 0, 0), 1);
  EXPECT_EQ(frame.GetVoxel(3, 0, 0), 0);
}

/*!
 * Test that the corner at z 0 and x 0, the first voxel of the circle, goes
 * round to its last, at z 1.
 */
TEST(TransformTest, TurnsACornerClockwiseAboutY) {
  Frame frame;
  frame.SetVoxel(0, 0, 0);

  EXPECT_EQ(ShiftCircle(frame, Axis::kY, RotationDirection::kClockwise, 1),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxel(0, 0, 1), 1);
  EXPECT_EQ(frame.GetVoxel(0, 0, 0), 0);
}

/*!
 * Test that a voxel on the edge at x 0 of the outer circle across y moves the
 * other way, from z 3 to 2.
 */
TEST(TransformTest, TurnsTheOuterCircleCounterclockwiseAboutY) {
  Frame frame;
  frame.SetVoxel(0, 0, 3);

  EXPECT_EQ(
      ShiftCircle(frame, Axis::kY, RotationDirection::kCounterclockwise, 1),
      utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxel(0, 0, 2), 1);
  EXPECT_EQ(frame.GetVoxel(0, 0, 3), 0);
}

/*!
 * Test that a voxel in the plane at y 7, the last, moves too, so that every
 * plane across the axis turns.
 */
TEST(TransformTest, TurnsTheCircleOfEveryPlaneAboutY) {
  Frame frame;
  frame.SetVoxel(3, 7, 0);

  EXPECT_EQ(ShiftCircle(frame, Axis::kY, RotationDirection::kClockwise, 1),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxel(2, 7, 0), 1);
  EXPECT_EQ(frame.GetVoxel(3, 7, 0), 0);
}

/*!
 * Test that the axis 3, the first value after kZ, is refused.
 */
TEST(TransformTest, RefusesAnAxisItDoesNotName) {
  Frame frame;
  // A value no enumerator names, which ShiftCircle() refuses (coding-style.md
  // T-15).
  Axis const unnamed{static_cast<Axis>(3)};

  EXPECT_EQ(ShiftCircle(frame, unnamed, RotationDirection::kClockwise, 1),
            Error::kOutOfRange);
}

/*!
 * Test that the direction 2, the first value after kCounterclockwise, is
 * refused.
 */
TEST(TransformTest, RefusesADirectionItDoesNotName) {
  Frame frame;
  // As the axis above (coding-style.md T-15).
  RotationDirection const unnamed{static_cast<RotationDirection>(2)};

  EXPECT_EQ(ShiftCircle(frame, Axis::kZ, unnamed, 1), Error::kOutOfRange);
}

/*!
 * Test that the outer circle of the layer at z 0, the first, turns, the voxel
 * on its edge at x 0 moving from y 3 to 2, as in a turn of every layer.
 */
TEST(TransformTest, TurnsTheCircleOfOnePlane) {
  Frame frame;
  frame.SetVoxel(0, 3, 0);

  EXPECT_EQ(
      ShiftCircle(frame, Plane{Axis::kZ, 0}, RotationDirection::kClockwise, 1),
      utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxel(0, 2, 0), 1);
  EXPECT_EQ(frame.GetVoxel(0, 3, 0), 0);
}

/*!
 * Test that the voxels of the layers beside the one turned, at z 3 and 5, stay
 * where they are.
 */
TEST(TransformTest, TurnsTheCircleOfThePlaneAlone) {
  Frame frame;
  frame.SetVoxel(0, 3, 3);
  frame.SetVoxel(0, 3, 5);

  EXPECT_EQ(
      ShiftCircle(frame, Plane{Axis::kZ, 4}, RotationDirection::kClockwise, 1),
      utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxel(0, 3, 3), 1);
  EXPECT_EQ(frame.GetVoxel(0, 3, 5), 1);
}

/*!
 * Test that the innermost circle of the plane at x 7, the last, turns the
 * other way: the voxel at y 3 and z 4 moves to y 4.
 */
TEST(TransformTest, TurnsTheInnerCircleOfTheLastPlaneCounterclockwise) {
  Frame frame;
  frame.SetVoxel(7, 3, 4);

  EXPECT_EQ(ShiftCircle(frame, Plane{Axis::kX, 7},
                        RotationDirection::kCounterclockwise, 4),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxel(7, 4, 4), 1);
  EXPECT_EQ(frame.GetVoxel(7, 3, 4), 0);
}

/*!
 * Test that the plane at y 8, the first beyond the cube, is refused and the
 * frame is left as it was.
 */
TEST(TransformTest, RefusesToTurnTheCircleOfAPlaneBeyondTheCube) {
  Frame frame;
  frame.SetVoxel(0, 7, 3);

  EXPECT_EQ(
      ShiftCircle(frame, Plane{Axis::kY, 8}, RotationDirection::kClockwise, 1),
      Error::kOutOfRange);

  EXPECT_EQ(frame.GetVoxel(0, 7, 3), 1);
}

/*!
 * Test that a plane across the axis 3, the first value after kZ, is refused
 * and the frame is left as it was.
 */
TEST(TransformTest, RefusesToTurnTheCircleOfAPlaneAcrossNoAxis) {
  Frame frame;
  frame.SetVoxel(0, 3, 0);
  // A value no enumerator names, which ShiftCircle() refuses (coding-style.md
  // T-15).
  Axis const unnamed{static_cast<Axis>(3)};

  EXPECT_EQ(
      ShiftCircle(frame, Plane{unnamed, 0}, RotationDirection::kClockwise, 1),
      Error::kOutOfRange);

  EXPECT_EQ(frame.GetVoxel(0, 3, 0), 1);
}

/*!
 * Test that the direction 2, the first value after kCounterclockwise, is
 * refused for the circle of a plane and the frame is left as it was.
 */
TEST(TransformTest, RefusesToTurnTheCircleOfAPlaneInNoDirection) {
  Frame frame;
  frame.SetVoxel(0, 3, 0);
  // As the axis above (coding-style.md T-15).
  RotationDirection const unnamed{static_cast<RotationDirection>(2)};

  EXPECT_EQ(ShiftCircle(frame, Plane{Axis::kZ, 0}, unnamed, 1),
            Error::kOutOfRange);

  EXPECT_EQ(frame.GetVoxel(0, 3, 0), 1);
}

/*!
 * Test that the circle 0, the first before the outermost, 1, is refused for the
 * circle of a plane and the frame is left as it was.
 */
TEST(TransformTest, RefusesTheCircleBeforeTheOuterOfAPlane) {
  Frame frame;
  frame.SetVoxel(0, 3, 0);

  EXPECT_EQ(
      ShiftCircle(frame, Plane{Axis::kZ, 0}, RotationDirection::kClockwise, 0),
      Error::kOutOfRange);

  EXPECT_EQ(frame.GetVoxel(0, 3, 0), 1);
}

/*!
 * Test that the circle 5, the first after the innermost, 4, is refused for the
 * circle of a plane and the frame is left as it was.
 */
TEST(TransformTest, RefusesTheCircleBeyondTheInnerOfAPlane) {
  Frame frame;
  frame.SetVoxel(3, 3, 0);

  EXPECT_EQ(
      ShiftCircle(frame, Plane{Axis::kZ, 0}, RotationDirection::kClockwise, 5),
      Error::kOutOfRange);

  EXPECT_EQ(frame.GetVoxel(3, 3, 0), 1);
}

/*!
 * Test that a quarter turn takes a voxel on the edge at x 0 to the edge at y 0,
 * from y 3 to x 4.
 */
TEST(TransformTest, RotatesAboutZClockwise) {
  Frame frame;
  frame.SetVoxel(0, 3, 4);

  EXPECT_EQ(Rotate(frame, Axis::kZ, RotationDirection::kClockwise),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxel(4, 0, 4), 1);
  EXPECT_EQ(frame.GetVoxel(0, 3, 4), 0);
}

/*!
 * Test that a quarter turn the other way takes the same voxel to the edge at y
 * 7, at x 3.
 */
TEST(TransformTest, RotatesAboutZCounterclockwise) {
  Frame frame;
  frame.SetVoxel(0, 3, 4);

  EXPECT_EQ(Rotate(frame, Axis::kZ, RotationDirection::kCounterclockwise),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxel(3, 7, 4), 1);
  EXPECT_EQ(frame.GetVoxel(0, 3, 4), 0);
}

/*!
 * Test that a quarter turn takes a voxel on the edge at y 0 of the plane at x 5
 * to the edge at z 0, from z 3 to y 4.
 */
TEST(TransformTest, RotatesAboutXClockwise) {
  Frame frame;
  frame.SetVoxel(5, 0, 3);

  EXPECT_EQ(Rotate(frame, Axis::kX, RotationDirection::kClockwise),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxel(5, 4, 0), 1);
  EXPECT_EQ(frame.GetVoxel(5, 0, 3), 0);
}

/*!
 * Test that a quarter turn takes a voxel on the edge at z 0 of the plane at y 6
 * to the edge at x 0, from x 3 to z 4.
 */
TEST(TransformTest, RotatesAboutYClockwise) {
  Frame frame;
  frame.SetVoxel(3, 6, 0);

  EXPECT_EQ(Rotate(frame, Axis::kY, RotationDirection::kClockwise),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxel(0, 6, 4), 1);
  EXPECT_EQ(frame.GetVoxel(3, 6, 0), 0);
}

/*!
 * Test that a turn leaves the whole cube lit whole, as it moves every voxel to
 * another and loses none.
 */
TEST(TransformTest, KeepsEveryVoxelLitWhenItRotates) {
  Frame frame;
  frame.SetVoxels();

  EXPECT_EQ(Rotate(frame, Axis::kY, RotationDirection::kClockwise),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsX(0, 0), 0xFF);
  EXPECT_EQ(frame.GetVoxelsX(7, 7), 0xFF);
}

/*!
 * Test that four quarter turns about x give a few voxels back where they were.
 *
 * - The first three quarter turns move them on.
 * - The fourth brings each back where it was.
 */
TEST(TransformTest, GivesTheFrameBackAfterFourQuarterTurns) {
  Frame frame;
  frame.SetVoxelsX(1, 2, 0x35);
  frame.SetVoxelsX(6, 7, 0x81);
  ASSERT_EQ(Rotate(frame, Axis::kX, RotationDirection::kClockwise),
            utl::Status::Ok());
  ASSERT_EQ(Rotate(frame, Axis::kX, RotationDirection::kClockwise),
            utl::Status::Ok());
  ASSERT_EQ(Rotate(frame, Axis::kX, RotationDirection::kClockwise),
            utl::Status::Ok());

  EXPECT_EQ(Rotate(frame, Axis::kX, RotationDirection::kClockwise),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsX(1, 2), 0x35);
  EXPECT_EQ(frame.GetVoxelsX(6, 7), 0x81);
}

/*!
 * Test that the axis 3, the first value after kZ, is refused and the frame is
 * left as it was.
 */
TEST(TransformTest, RefusesToRotateAboutAnAxisItDoesNotName) {
  Frame frame;
  frame.SetVoxel(0, 3, 4);
  // A value no enumerator names, which Rotate() refuses (coding-style.md T-15).
  Axis const unnamed{static_cast<Axis>(3)};

  EXPECT_EQ(Rotate(frame, unnamed, RotationDirection::kClockwise),
            Error::kOutOfRange);

  EXPECT_EQ(frame.GetVoxel(0, 3, 4), 1);
}

/*!
 * Test that the direction 2, the first value after kCounterclockwise, is
 * refused and the frame is left as it was.
 */
TEST(TransformTest, RefusesToRotateInADirectionItDoesNotName) {
  Frame frame;
  frame.SetVoxel(0, 3, 4);
  // A value no enumerator names, which Rotate() refuses (coding-style.md T-15).
  RotationDirection const unnamed{static_cast<RotationDirection>(2)};

  EXPECT_EQ(Rotate(frame, Axis::kZ, unnamed), Error::kOutOfRange);

  EXPECT_EQ(frame.GetVoxel(0, 3, 4), 1);
}

/*!
 * Test that a quarter turn of the layer at z 4 takes a voxel on its edge at x 0
 * to the edge at y 0, from y 3 to x 4, as a turn of the whole frame.
 */
TEST(TransformTest, RotatesAPlane) {
  Frame frame;
  frame.SetVoxel(0, 3, 4);

  EXPECT_EQ(Rotate(frame, Plane{Axis::kZ, 4}, RotationDirection::kClockwise),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxel(4, 0, 4), 1);
  EXPECT_EQ(frame.GetVoxel(0, 3, 4), 0);
}

/*!
 * Test that the voxels of the layers beside the one turned, at z 3 and 5, stay
 * where they are.
 */
TEST(TransformTest, RotatesThePlaneAlone) {
  Frame frame;
  frame.SetVoxel(0, 3, 3);
  frame.SetVoxel(0, 3, 5);

  EXPECT_EQ(Rotate(frame, Plane{Axis::kZ, 4}, RotationDirection::kClockwise),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxel(0, 3, 3), 1);
  EXPECT_EQ(frame.GetVoxel(0, 3, 5), 1);
}

/*!
 * Test that a quarter turn the other way of the plane at y 7, the last, takes
 * a voxel of its innermost circle at x 3 and z 3 to x 4.
 */
TEST(TransformTest, RotatesTheInnerVoxelsOfTheLastPlaneCounterclockwise) {
  Frame frame;
  frame.SetVoxel(3, 7, 3);

  EXPECT_EQ(
      Rotate(frame, Plane{Axis::kY, 7}, RotationDirection::kCounterclockwise),
      utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxel(4, 7, 3), 1);
  EXPECT_EQ(frame.GetVoxel(3, 7, 3), 0);
}

/*!
 * Test that a quarter turn of a plane leaves the whole cube lit whole, as it
 * moves every voxel of the plane to another and loses none.
 */
TEST(TransformTest, KeepsEveryVoxelLitWhenAPlaneRotates) {
  Frame frame;
  frame.SetVoxels();

  EXPECT_EQ(Rotate(frame, Plane{Axis::kX, 2}, RotationDirection::kClockwise),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsX(0, 0), 0xFF);
  EXPECT_EQ(frame.GetVoxelsX(3, 3), 0xFF);
  EXPECT_EQ(frame.GetVoxelsX(4, 3), 0xFF);
  EXPECT_EQ(frame.GetVoxelsX(3, 4), 0xFF);
  EXPECT_EQ(frame.GetVoxelsX(4, 4), 0xFF);
  EXPECT_EQ(frame.GetVoxelsX(7, 7), 0xFF);
}

/*!
 * Test that four quarter turns of the plane at x 0, the first, give its voxels
 * back where they were.
 *
 * - The first three quarter turns move them on.
 * - The fourth brings each back where it was.
 */
TEST(TransformTest, GivesThePlaneBackAfterFourQuarterTurns) {
  Frame frame;
  frame.SetVoxelsX(1, 2, 0x01);
  frame.SetVoxelsX(6, 7, 0x01);
  Plane const plane{Axis::kX, 0};
  ASSERT_EQ(Rotate(frame, plane, RotationDirection::kClockwise),
            utl::Status::Ok());
  ASSERT_EQ(Rotate(frame, plane, RotationDirection::kClockwise),
            utl::Status::Ok());
  ASSERT_EQ(Rotate(frame, plane, RotationDirection::kClockwise),
            utl::Status::Ok());

  EXPECT_EQ(Rotate(frame, plane, RotationDirection::kClockwise),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsX(1, 2), 0x01);
  EXPECT_EQ(frame.GetVoxelsX(6, 7), 0x01);
}

/*!
 * Test that the plane at z 8, the first beyond the cube, is refused and the
 * frame is left as it was.
 */
TEST(TransformTest, RefusesToRotateAPlaneBeyondTheCube) {
  Frame frame;
  frame.SetVoxel(0, 3, 7);

  EXPECT_EQ(Rotate(frame, Plane{Axis::kZ, 8}, RotationDirection::kClockwise),
            Error::kOutOfRange);

  EXPECT_EQ(frame.GetVoxel(0, 3, 7), 1);
}

/*!
 * Test that a plane across the axis 3, the first value after kZ, is refused
 * and the frame is left as it was.
 */
TEST(TransformTest, RefusesToRotateAPlaneAcrossNoAxis) {
  Frame frame;
  frame.SetVoxel(0, 3, 0);
  // A value no enumerator names, which Rotate() refuses (coding-style.md T-15).
  Axis const unnamed{static_cast<Axis>(3)};

  EXPECT_EQ(Rotate(frame, Plane{unnamed, 0}, RotationDirection::kClockwise),
            Error::kOutOfRange);

  EXPECT_EQ(frame.GetVoxel(0, 3, 0), 1);
}

/*!
 * Test that the direction 2, the first value after kCounterclockwise, is
 * refused and the plane is left as it was.
 */
TEST(TransformTest, RefusesToRotateAPlaneInNoDirection) {
  Frame frame;
  frame.SetVoxel(0, 3, 4);
  // A value no enumerator names, which Rotate() refuses (coding-style.md T-15).
  RotationDirection const unnamed{static_cast<RotationDirection>(2)};

  EXPECT_EQ(Rotate(frame, Plane{Axis::kZ, 4}, unnamed), Error::kOutOfRange);

  EXPECT_EQ(frame.GetVoxel(0, 3, 4), 1);
}

/*!
 * Test that a voxel at x 1 goes to x 6, as far from the other end.
 */
TEST(TransformTest, MirrorsAcrossX) {
  Frame frame;
  frame.SetVoxel(1, 2, 3);

  EXPECT_EQ(Mirror(frame, Axis::kX), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxel(6, 2, 3), 1);
  EXPECT_EQ(frame.GetVoxel(1, 2, 3), 0);
}

/*!
 * Test that a voxel at y 2 goes to y 5, as far from the other end.
 */
TEST(TransformTest, MirrorsAcrossY) {
  Frame frame;
  frame.SetVoxel(1, 2, 3);

  EXPECT_EQ(Mirror(frame, Axis::kY), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxel(1, 5, 3), 1);
  EXPECT_EQ(frame.GetVoxel(1, 2, 3), 0);
}

/*!
 * Test that a voxel at z 3, next to the middle, goes to z 4, across it.
 */
TEST(TransformTest, MirrorsAcrossZ) {
  Frame frame;
  frame.SetVoxel(1, 2, 3);

  EXPECT_EQ(Mirror(frame, Axis::kZ), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxel(1, 2, 4), 1);
  EXPECT_EQ(frame.GetVoxel(1, 2, 3), 0);
}

/*!
 * Test that a voxel at x 7, in the far half, goes to x 0, so that the halves
 * change places both ways.
 */
TEST(TransformTest, MirrorsTheVoxelsAtTheFarEdgeAsWell) {
  Frame frame;
  frame.SetVoxel(7, 0, 0);

  EXPECT_EQ(Mirror(frame, Axis::kX), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxel(0, 0, 0), 1);
  EXPECT_EQ(frame.GetVoxel(7, 0, 0), 0);
}

/*!
 * Test that the axis 3, the first value after kZ, is refused and the frame is
 * left as it was.
 */
TEST(TransformTest, RefusesToMirrorAcrossAnAxisItDoesNotName) {
  Frame frame;
  frame.SetVoxel(1, 2, 3);
  // A value no enumerator names, which Mirror() refuses (coding-style.md T-15).
  Axis const unnamed{static_cast<Axis>(3)};

  EXPECT_EQ(Mirror(frame, unnamed), Error::kOutOfRange);

  EXPECT_EQ(frame.GetVoxel(1, 2, 3), 1);
}

}  // namespace
}  // namespace ledcube
