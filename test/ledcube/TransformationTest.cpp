// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/Transformation.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "Arduino.h"
#include "ledcube/Error.h"
#include "ledcube/LedCube.h"

namespace ledcube {

// Every member, though no test calls one yet: gcov counts a member of a
// template only where it is instantiated, so without this Transformation
// would be missing from the coverage, not shown as a gap (ROADMAP T-12).
template class Transformation<LedCube<13, 11, 12>>;

namespace {

using Cube = LedCube<13, 11, 12>;

class TransformationTest : public ::testing::Test {
 protected:
  void TearDown() override { mock_pins = MockPins{}; }

  static void Start(Cube& cube) {
    cube.Begin();
    ASSERT_EQ(cube.Start(), Error::kNone);
  }

  // Shows the frame drawn since the last: marks it ready and its time
  // elapsed, and runs the tasks of the eight layers and the one that swaps.
  static void ShowNextFrame(Cube& cube) {
    ASSERT_EQ(cube.SetNextFrameReady(), Error::kNone);
    ASSERT_EQ(cube.SetNextFrameTimeElapsed(), Error::kNone);
    for (uint8_t i{0}; i < 9; ++i) {
      cube.Update();
    }
  }
};

TEST_F(TransformationTest, RefusesACircleBeyondTheCube) {
  Cube cube;
  Transformation<Cube> transformation{&cube};

  EXPECT_EQ(
      transformation.ShiftCircle(Axis::kZ, RotationDirection::kClockwise, 5),
      Error::kOutOfRange);
}

TEST_F(TransformationTest, ShiftsTheLastRowDownward) {
  Cube cube;
  Start(cube);
  cube.SetVoxelsXFast(7, 1, 0x08);
  ShowNextFrame(cube);
  Transformation<Cube> transformation{&cube};

  transformation.ShiftDownward();

  ShowNextFrame(cube);
  EXPECT_EQ(cube.GetVoxelsXFast(7, 0), 0x08);
  EXPECT_EQ(cube.GetVoxelsXFast(7, 1), 0x00);
}

TEST_F(TransformationTest, ShiftsAVoxelForward) {
  Cube cube;
  Start(cube);
  cube.SetVoxelsXFast(1, 0, 0x08);
  ShowNextFrame(cube);
  Transformation<Cube> transformation{&cube};

  transformation.ShiftForward();

  ShowNextFrame(cube);
  EXPECT_EQ(cube.GetVoxelsXFast(1, 0), 0x04);
}

TEST_F(TransformationTest, DropsTheFrontVoxelShiftingForward) {
  Cube cube;
  Start(cube);
  cube.SetVoxelsXFast(1, 0, 0x01);
  ShowNextFrame(cube);
  Transformation<Cube> transformation{&cube};

  transformation.ShiftForward();

  ShowNextFrame(cube);
  EXPECT_EQ(cube.GetVoxelsXFast(1, 0), 0x00);
}

TEST_F(TransformationTest, TurnsTheFrontVoxelToTheBackShiftingForward) {
  Cube cube;
  Start(cube);
  cube.SetVoxelsXFast(1, 0, 0x01);
  ShowNextFrame(cube);
  Transformation<Cube> transformation{&cube};

  transformation.ShiftForward(true);

  ShowNextFrame(cube);
  EXPECT_EQ(cube.GetVoxelsXFast(1, 0), 0x80);
}

TEST_F(TransformationTest, ShiftsAVoxelBackward) {
  Cube cube;
  Start(cube);
  cube.SetVoxelsXFast(1, 0, 0x08);
  ShowNextFrame(cube);
  Transformation<Cube> transformation{&cube};

  transformation.ShiftBackward();

  ShowNextFrame(cube);
  EXPECT_EQ(cube.GetVoxelsXFast(1, 0), 0x10);
}

TEST_F(TransformationTest, DropsTheBackVoxelShiftingBackward) {
  Cube cube;
  Start(cube);
  cube.SetVoxelsXFast(1, 0, 0x80);
  ShowNextFrame(cube);
  Transformation<Cube> transformation{&cube};

  transformation.ShiftBackward();

  ShowNextFrame(cube);
  EXPECT_EQ(cube.GetVoxelsXFast(1, 0), 0x00);
}

TEST_F(TransformationTest, TurnsTheBackVoxelToTheFrontShiftingBackward) {
  Cube cube;
  Start(cube);
  cube.SetVoxelsXFast(1, 0, 0x80);
  ShowNextFrame(cube);
  Transformation<Cube> transformation{&cube};

  transformation.ShiftBackward(true);

  ShowNextFrame(cube);
  EXPECT_EQ(cube.GetVoxelsXFast(1, 0), 0x01);
}

TEST_F(TransformationTest, ShiftsARowUpward) {
  Cube cube;
  Start(cube);
  cube.SetVoxelsXFast(1, 0, 0x08);
  ShowNextFrame(cube);
  Transformation<Cube> transformation{&cube};

  transformation.ShiftUpward();

  ShowNextFrame(cube);
  EXPECT_EQ(cube.GetVoxelsXFast(1, 1), 0x08);
  EXPECT_EQ(cube.GetVoxelsXFast(1, 0), 0x00);
}

TEST_F(TransformationTest, DropsTheTopRowShiftingUpward) {
  Cube cube;
  Start(cube);
  cube.SetVoxelsXFast(1, 7, 0x08);
  ShowNextFrame(cube);
  Transformation<Cube> transformation{&cube};

  transformation.ShiftUpward();

  ShowNextFrame(cube);
  EXPECT_EQ(cube.GetVoxelsXFast(1, 0), 0x00);
  EXPECT_EQ(cube.GetVoxelsXFast(1, 7), 0x00);
}

TEST_F(TransformationTest, TurnsTheTopRowToTheBottomShiftingUpward) {
  Cube cube;
  Start(cube);
  cube.SetVoxelsXFast(1, 7, 0x08);
  ShowNextFrame(cube);
  Transformation<Cube> transformation{&cube};

  transformation.ShiftUpward(true);

  ShowNextFrame(cube);
  EXPECT_EQ(cube.GetVoxelsXFast(1, 0), 0x08);
}

TEST_F(TransformationTest, ShiftsARowDownward) {
  Cube cube;
  Start(cube);
  cube.SetVoxelsXFast(1, 1, 0x08);
  ShowNextFrame(cube);
  Transformation<Cube> transformation{&cube};

  transformation.ShiftDownward();

  ShowNextFrame(cube);
  EXPECT_EQ(cube.GetVoxelsXFast(1, 0), 0x08);
  EXPECT_EQ(cube.GetVoxelsXFast(1, 1), 0x00);
}

TEST_F(TransformationTest, DropsTheBottomRowShiftingDownward) {
  Cube cube;
  Start(cube);
  cube.SetVoxelsXFast(1, 0, 0x08);
  ShowNextFrame(cube);
  Transformation<Cube> transformation{&cube};

  transformation.ShiftDownward();

  ShowNextFrame(cube);
  EXPECT_EQ(cube.GetVoxelsXFast(1, 0), 0x00);
  EXPECT_EQ(cube.GetVoxelsXFast(1, 7), 0x00);
}

TEST_F(TransformationTest, TurnsTheBottomRowToTheTopShiftingDownward) {
  Cube cube;
  Start(cube);
  cube.SetVoxelsXFast(1, 0, 0x08);
  ShowNextFrame(cube);
  Transformation<Cube> transformation{&cube};

  transformation.ShiftDownward(true);

  ShowNextFrame(cube);
  EXPECT_EQ(cube.GetVoxelsXFast(1, 7), 0x08);
}

TEST_F(TransformationTest, ShiftsARowLeft) {
  Cube cube;
  Start(cube);
  cube.SetVoxelsXFast(3, 0, 0x08);
  ShowNextFrame(cube);
  Transformation<Cube> transformation{&cube};

  transformation.ShiftLeft();

  ShowNextFrame(cube);
  EXPECT_EQ(cube.GetVoxelsXFast(2, 0), 0x08);
  EXPECT_EQ(cube.GetVoxelsXFast(3, 0), 0x00);
}

TEST_F(TransformationTest, DropsTheLeftRowShiftingLeft) {
  Cube cube;
  Start(cube);
  cube.SetVoxelsXFast(0, 0, 0x08);
  ShowNextFrame(cube);
  Transformation<Cube> transformation{&cube};

  transformation.ShiftLeft();

  ShowNextFrame(cube);
  EXPECT_EQ(cube.GetVoxelsXFast(0, 0), 0x00);
  EXPECT_EQ(cube.GetVoxelsXFast(7, 0), 0x00);
}

TEST_F(TransformationTest, TurnsTheLeftRowToTheRightShiftingLeft) {
  Cube cube;
  Start(cube);
  cube.SetVoxelsXFast(0, 0, 0x08);
  ShowNextFrame(cube);
  Transformation<Cube> transformation{&cube};

  transformation.ShiftLeft(true);

  ShowNextFrame(cube);
  EXPECT_EQ(cube.GetVoxelsXFast(7, 0), 0x08);
}

TEST_F(TransformationTest, ShiftsARowRight) {
  Cube cube;
  Start(cube);
  cube.SetVoxelsXFast(3, 0, 0x08);
  ShowNextFrame(cube);
  Transformation<Cube> transformation{&cube};

  transformation.ShiftRight();

  ShowNextFrame(cube);
  EXPECT_EQ(cube.GetVoxelsXFast(4, 0), 0x08);
  EXPECT_EQ(cube.GetVoxelsXFast(3, 0), 0x00);
}

TEST_F(TransformationTest, DropsTheRightRowShiftingRight) {
  Cube cube;
  Start(cube);
  cube.SetVoxelsXFast(7, 0, 0x08);
  ShowNextFrame(cube);
  Transformation<Cube> transformation{&cube};

  transformation.ShiftRight();

  ShowNextFrame(cube);
  EXPECT_EQ(cube.GetVoxelsXFast(0, 0), 0x00);
  EXPECT_EQ(cube.GetVoxelsXFast(7, 0), 0x00);
}

TEST_F(TransformationTest, TurnsTheRightRowToTheLeftShiftingRight) {
  Cube cube;
  Start(cube);
  cube.SetVoxelsXFast(7, 0, 0x08);
  ShowNextFrame(cube);
  Transformation<Cube> transformation{&cube};

  transformation.ShiftRight(true);

  ShowNextFrame(cube);
  EXPECT_EQ(cube.GetVoxelsXFast(0, 0), 0x08);
}

TEST_F(TransformationTest, ShiftsAVoxelForwardByTheRow) {
  Cube cube;
  Start(cube);
  cube.SetVoxelsXFast(1, 0, 0x08);
  ShowNextFrame(cube);
  Transformation<Cube> transformation{&cube};

  transformation.ShiftForwardFast();

  ShowNextFrame(cube);
  EXPECT_EQ(cube.GetVoxelsXFast(1, 0), 0x04);
}

TEST_F(TransformationTest, DropsTheFrontVoxelShiftingForwardByTheRow) {
  Cube cube;
  Start(cube);
  cube.SetVoxelsXFast(1, 0, 0x01);
  ShowNextFrame(cube);
  Transformation<Cube> transformation{&cube};

  transformation.ShiftForwardFast();

  ShowNextFrame(cube);
  EXPECT_EQ(cube.GetVoxelsXFast(1, 0), 0x00);
}

TEST_F(TransformationTest, TurnsTheFrontVoxelToTheBackShiftingForwardByTheRow) {
  Cube cube;
  Start(cube);
  cube.SetVoxelsXFast(1, 0, 0x01);
  ShowNextFrame(cube);
  Transformation<Cube> transformation{&cube};

  transformation.ShiftForwardFast(true);

  ShowNextFrame(cube);
  EXPECT_EQ(cube.GetVoxelsXFast(1, 0), 0x80);
}

TEST_F(TransformationTest, ShiftsAVoxelBackwardByTheRow) {
  Cube cube;
  Start(cube);
  cube.SetVoxelsXFast(1, 0, 0x08);
  ShowNextFrame(cube);
  Transformation<Cube> transformation{&cube};

  transformation.ShiftBackwardFast();

  ShowNextFrame(cube);
  EXPECT_EQ(cube.GetVoxelsXFast(1, 0), 0x10);
}

TEST_F(TransformationTest, DropsTheBackVoxelShiftingBackwardByTheRow) {
  Cube cube;
  Start(cube);
  cube.SetVoxelsXFast(1, 0, 0x80);
  ShowNextFrame(cube);
  Transformation<Cube> transformation{&cube};

  transformation.ShiftBackwardFast();

  ShowNextFrame(cube);
  EXPECT_EQ(cube.GetVoxelsXFast(1, 0), 0x00);
}

TEST_F(TransformationTest,
       TurnsTheBackVoxelToTheFrontShiftingBackwardByTheRow) {
  Cube cube;
  Start(cube);
  cube.SetVoxelsXFast(1, 0, 0x80);
  ShowNextFrame(cube);
  Transformation<Cube> transformation{&cube};

  transformation.ShiftBackwardFast(true);

  ShowNextFrame(cube);
  EXPECT_EQ(cube.GetVoxelsXFast(1, 0), 0x01);
}

TEST_F(TransformationTest, RefusesTheCircleZero) {
  Cube cube;
  Transformation<Cube> transformation{&cube};

  EXPECT_EQ(
      transformation.ShiftCircle(Axis::kZ, RotationDirection::kClockwise, 0),
      Error::kOutOfRange);
}

TEST_F(TransformationTest, TurnsTheOuterCircleClockwiseAboutZ) {
  Cube cube;
  Start(cube);
  cube.SetVoxelFast(0, 3, 0);
  ShowNextFrame(cube);
  Transformation<Cube> transformation{&cube};

  EXPECT_EQ(
      transformation.ShiftCircle(Axis::kZ, RotationDirection::kClockwise, 1),
      Error::kNone);

  ShowNextFrame(cube);
  EXPECT_EQ(cube.GetVoxelFast(0, 2, 0), 1);
  EXPECT_EQ(cube.GetVoxelFast(0, 3, 0), 0);
}

TEST_F(TransformationTest, TurnsACornerClockwiseAboutZ) {
  Cube cube;
  Start(cube);
  cube.SetVoxelFast(0, 0, 0);
  ShowNextFrame(cube);
  Transformation<Cube> transformation{&cube};

  EXPECT_EQ(
      transformation.ShiftCircle(Axis::kZ, RotationDirection::kClockwise, 1),
      Error::kNone);

  ShowNextFrame(cube);
  EXPECT_EQ(cube.GetVoxelFast(1, 0, 0), 1);
  EXPECT_EQ(cube.GetVoxelFast(0, 0, 0), 0);
}

TEST_F(TransformationTest, TurnsTheOuterCircleCounterclockwiseAboutZ) {
  Cube cube;
  Start(cube);
  cube.SetVoxelFast(3, 0, 0);
  ShowNextFrame(cube);
  Transformation<Cube> transformation{&cube};

  EXPECT_EQ(transformation.ShiftCircle(Axis::kZ,
                                       RotationDirection::kCounterclockwise, 1),
            Error::kNone);

  ShowNextFrame(cube);
  EXPECT_EQ(cube.GetVoxelFast(2, 0, 0), 1);
  EXPECT_EQ(cube.GetVoxelFast(3, 0, 0), 0);
}

TEST_F(TransformationTest, TurnsACornerCounterclockwiseAboutZ) {
  Cube cube;
  Start(cube);
  cube.SetVoxelFast(0, 0, 0);
  ShowNextFrame(cube);
  Transformation<Cube> transformation{&cube};

  EXPECT_EQ(transformation.ShiftCircle(Axis::kZ,
                                       RotationDirection::kCounterclockwise, 1),
            Error::kNone);

  ShowNextFrame(cube);
  EXPECT_EQ(cube.GetVoxelFast(0, 1, 0), 1);
  EXPECT_EQ(cube.GetVoxelFast(0, 0, 0), 0);
}

TEST_F(TransformationTest, TurnsTheInnerCircleAboutZ) {
  Cube cube;
  Start(cube);
  cube.SetVoxelFast(3, 4, 0);
  ShowNextFrame(cube);
  Transformation<Cube> transformation{&cube};

  EXPECT_EQ(
      transformation.ShiftCircle(Axis::kZ, RotationDirection::kClockwise, 4),
      Error::kNone);

  ShowNextFrame(cube);
  EXPECT_EQ(cube.GetVoxelFast(3, 3, 0), 1);
  EXPECT_EQ(cube.GetVoxelFast(3, 4, 0), 0);
}

TEST_F(TransformationTest, TurnsTheCircleOfEveryLayerAboutZ) {
  Cube cube;
  Start(cube);
  cube.SetVoxelFast(0, 3, 7);
  ShowNextFrame(cube);
  Transformation<Cube> transformation{&cube};

  EXPECT_EQ(
      transformation.ShiftCircle(Axis::kZ, RotationDirection::kClockwise, 1),
      Error::kNone);

  ShowNextFrame(cube);
  EXPECT_EQ(cube.GetVoxelFast(0, 2, 7), 1);
}

TEST_F(TransformationTest, TurnsTheOuterCircleClockwiseAboutX) {
  Cube cube;
  Start(cube);
  cube.SetVoxelFast(0, 0, 3);
  ShowNextFrame(cube);
  Transformation<Cube> transformation{&cube};

  EXPECT_EQ(
      transformation.ShiftCircle(Axis::kX, RotationDirection::kClockwise, 1),
      Error::kNone);

  ShowNextFrame(cube);
  EXPECT_EQ(cube.GetVoxelFast(0, 0, 2), 1);
  EXPECT_EQ(cube.GetVoxelFast(0, 0, 3), 0);
}

TEST_F(TransformationTest, TurnsACornerClockwiseAboutX) {
  Cube cube;
  Start(cube);
  cube.SetVoxelFast(0, 0, 0);
  ShowNextFrame(cube);
  Transformation<Cube> transformation{&cube};

  EXPECT_EQ(
      transformation.ShiftCircle(Axis::kX, RotationDirection::kClockwise, 1),
      Error::kNone);

  ShowNextFrame(cube);
  EXPECT_EQ(cube.GetVoxelFast(0, 1, 0), 1);
  EXPECT_EQ(cube.GetVoxelFast(0, 0, 0), 0);
}

TEST_F(TransformationTest, TurnsTheOuterCircleCounterclockwiseAboutX) {
  Cube cube;
  Start(cube);
  cube.SetVoxelFast(0, 3, 0);
  ShowNextFrame(cube);
  Transformation<Cube> transformation{&cube};

  EXPECT_EQ(transformation.ShiftCircle(Axis::kX,
                                       RotationDirection::kCounterclockwise, 1),
            Error::kNone);

  ShowNextFrame(cube);
  EXPECT_EQ(cube.GetVoxelFast(0, 2, 0), 1);
  EXPECT_EQ(cube.GetVoxelFast(0, 3, 0), 0);
}

TEST_F(TransformationTest, TurnsTheCircleOfEveryPlaneAboutX) {
  Cube cube;
  Start(cube);
  cube.SetVoxelFast(7, 0, 3);
  ShowNextFrame(cube);
  Transformation<Cube> transformation{&cube};

  EXPECT_EQ(
      transformation.ShiftCircle(Axis::kX, RotationDirection::kClockwise, 1),
      Error::kNone);

  ShowNextFrame(cube);
  EXPECT_EQ(cube.GetVoxelFast(7, 0, 2), 1);
  EXPECT_EQ(cube.GetVoxelFast(7, 0, 3), 0);
}

TEST_F(TransformationTest, TurnsTheOuterCircleClockwiseAboutY) {
  Cube cube;
  Start(cube);
  cube.SetVoxelFast(3, 0, 0);
  ShowNextFrame(cube);
  Transformation<Cube> transformation{&cube};

  EXPECT_EQ(
      transformation.ShiftCircle(Axis::kY, RotationDirection::kClockwise, 1),
      Error::kNone);

  ShowNextFrame(cube);
  EXPECT_EQ(cube.GetVoxelFast(2, 0, 0), 1);
  EXPECT_EQ(cube.GetVoxelFast(3, 0, 0), 0);
}

TEST_F(TransformationTest, TurnsACornerClockwiseAboutY) {
  Cube cube;
  Start(cube);
  cube.SetVoxelFast(0, 0, 0);
  ShowNextFrame(cube);
  Transformation<Cube> transformation{&cube};

  EXPECT_EQ(
      transformation.ShiftCircle(Axis::kY, RotationDirection::kClockwise, 1),
      Error::kNone);

  ShowNextFrame(cube);
  EXPECT_EQ(cube.GetVoxelFast(0, 0, 1), 1);
  EXPECT_EQ(cube.GetVoxelFast(0, 0, 0), 0);
}

TEST_F(TransformationTest, TurnsTheOuterCircleCounterclockwiseAboutY) {
  Cube cube;
  Start(cube);
  cube.SetVoxelFast(0, 0, 3);
  ShowNextFrame(cube);
  Transformation<Cube> transformation{&cube};

  EXPECT_EQ(transformation.ShiftCircle(Axis::kY,
                                       RotationDirection::kCounterclockwise, 1),
            Error::kNone);

  ShowNextFrame(cube);
  EXPECT_EQ(cube.GetVoxelFast(0, 0, 2), 1);
  EXPECT_EQ(cube.GetVoxelFast(0, 0, 3), 0);
}

TEST_F(TransformationTest, TurnsTheCircleOfEveryPlaneAboutY) {
  Cube cube;
  Start(cube);
  cube.SetVoxelFast(3, 7, 0);
  ShowNextFrame(cube);
  Transformation<Cube> transformation{&cube};

  EXPECT_EQ(
      transformation.ShiftCircle(Axis::kY, RotationDirection::kClockwise, 1),
      Error::kNone);

  ShowNextFrame(cube);
  EXPECT_EQ(cube.GetVoxelFast(2, 7, 0), 1);
  EXPECT_EQ(cube.GetVoxelFast(3, 7, 0), 0);
}

TEST_F(TransformationTest, RefusesAnAxisItDoesNotName) {
  Cube cube;
  Transformation<Cube> transformation{&cube};
  // A value no enumerator names, which ShiftCircle() refuses (CodingStyle
  // T-15); valid, as Axis has its underlying type, which the check ignores:
  // NOLINTNEXTLINE(clang-analyzer-optin.core.EnumCastOutOfRange)
  Axis const unnamed{static_cast<Axis>(3)};

  EXPECT_EQ(
      transformation.ShiftCircle(unnamed, RotationDirection::kClockwise, 1),
      Error::kOutOfRange);
}

TEST_F(TransformationTest, RefusesADirectionItDoesNotName) {
  Cube cube;
  Transformation<Cube> transformation{&cube};
  // As the axis above (CodingStyle T-15):
  // NOLINTNEXTLINE(clang-analyzer-optin.core.EnumCastOutOfRange)
  RotationDirection const unnamed{static_cast<RotationDirection>(2)};

  EXPECT_EQ(transformation.ShiftCircle(Axis::kZ, unnamed, 1),
            Error::kOutOfRange);
}

}  // namespace
}  // namespace ledcube
