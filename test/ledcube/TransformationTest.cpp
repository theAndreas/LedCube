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

// A cube of static storage, as a sketch's global one, and its transformations:
// they compile only where the constructor is constexpr, as a global object's
// has to be (CodingStyle M-5).
Cube global_cube;
constexpr Transformation<Cube> kGlobalTransformation{global_cube};

class TransformationTest : public ::testing::Test {
 protected:
  void TearDown() override { mock_pins = MockPins{}; }

  static void Start(Cube& cube) {
    cube.Begin();
    ASSERT_EQ(cube.Start(), Error::kNone);
  }

  // Shows the frame drawn since the last: marks it ready, and runs the tasks
  // of the eight layers and the one that swaps.
  static void ShowNextFrame(Cube& cube) {
    ASSERT_EQ(cube.SetNextFrameReady(), Error::kNone);
    for (uint8_t i{0}; i < 9; ++i) {
      cube.Update();
    }
  }

  // Starts the cube and marks its next frame ready, which Update() has not
  // shown yet: until it does, it may copy into the next frame at any time.
  static void MarkTheNextFrameReady(Cube& cube) {
    Start(cube);
    ASSERT_EQ(cube.SetNextFrameReady(), Error::kNone);
  }
};

TEST_F(TransformationTest, RefusesACircleBeyondTheCube) {
  Cube cube;
  Transformation<Cube> transformation{cube};

  EXPECT_EQ(
      transformation.ShiftCircle(Axis::kZ, RotationDirection::kClockwise, 5),
      Error::kOutOfRange);
}

TEST_F(TransformationTest, TransformsTheCubeItIsMadeWithWhenCompiling) {
  Start(global_cube);
  global_cube.SetVoxelsXFast(1, 0, 0x08);
  ShowNextFrame(global_cube);
  Transformation<Cube> transformation{kGlobalTransformation};

  EXPECT_EQ(transformation.ShiftForward(), Error::kNone);

  ShowNextFrame(global_cube);
  EXPECT_EQ(global_cube.GetVoxelsXFast(1, 0), 0x04);
}

TEST_F(TransformationTest, ShiftsTheLastRowDownward) {
  Cube cube;
  Start(cube);
  cube.SetVoxelsXFast(7, 1, 0x08);
  ShowNextFrame(cube);
  Transformation<Cube> transformation{cube};

  EXPECT_EQ(transformation.ShiftDownward(), Error::kNone);

  ShowNextFrame(cube);
  EXPECT_EQ(cube.GetVoxelsXFast(7, 0), 0x08);
  EXPECT_EQ(cube.GetVoxelsXFast(7, 1), 0x00);
}

TEST_F(TransformationTest, ShiftsAVoxelForward) {
  Cube cube;
  Start(cube);
  cube.SetVoxelsXFast(1, 0, 0x08);
  ShowNextFrame(cube);
  Transformation<Cube> transformation{cube};

  EXPECT_EQ(transformation.ShiftForward(), Error::kNone);

  ShowNextFrame(cube);
  EXPECT_EQ(cube.GetVoxelsXFast(1, 0), 0x04);
}

TEST_F(TransformationTest, DropsTheFrontVoxelShiftingForward) {
  Cube cube;
  Start(cube);
  cube.SetVoxelsXFast(1, 0, 0x01);
  ShowNextFrame(cube);
  Transformation<Cube> transformation{cube};

  EXPECT_EQ(transformation.ShiftForward(), Error::kNone);

  ShowNextFrame(cube);
  EXPECT_EQ(cube.GetVoxelsXFast(1, 0), 0x00);
}

TEST_F(TransformationTest, TurnsTheFrontVoxelToTheBackShiftingForward) {
  Cube cube;
  Start(cube);
  cube.SetVoxelsXFast(1, 0, 0x01);
  ShowNextFrame(cube);
  Transformation<Cube> transformation{cube};

  EXPECT_EQ(transformation.ShiftForward(true), Error::kNone);

  ShowNextFrame(cube);
  EXPECT_EQ(cube.GetVoxelsXFast(1, 0), 0x80);
}

TEST_F(TransformationTest, ShiftsAVoxelBackward) {
  Cube cube;
  Start(cube);
  cube.SetVoxelsXFast(1, 0, 0x08);
  ShowNextFrame(cube);
  Transformation<Cube> transformation{cube};

  EXPECT_EQ(transformation.ShiftBackward(), Error::kNone);

  ShowNextFrame(cube);
  EXPECT_EQ(cube.GetVoxelsXFast(1, 0), 0x10);
}

TEST_F(TransformationTest, DropsTheBackVoxelShiftingBackward) {
  Cube cube;
  Start(cube);
  cube.SetVoxelsXFast(1, 0, 0x80);
  ShowNextFrame(cube);
  Transformation<Cube> transformation{cube};

  EXPECT_EQ(transformation.ShiftBackward(), Error::kNone);

  ShowNextFrame(cube);
  EXPECT_EQ(cube.GetVoxelsXFast(1, 0), 0x00);
}

TEST_F(TransformationTest, TurnsTheBackVoxelToTheFrontShiftingBackward) {
  Cube cube;
  Start(cube);
  cube.SetVoxelsXFast(1, 0, 0x80);
  ShowNextFrame(cube);
  Transformation<Cube> transformation{cube};

  EXPECT_EQ(transformation.ShiftBackward(true), Error::kNone);

  ShowNextFrame(cube);
  EXPECT_EQ(cube.GetVoxelsXFast(1, 0), 0x01);
}

TEST_F(TransformationTest, ShiftsARowUpward) {
  Cube cube;
  Start(cube);
  cube.SetVoxelsXFast(1, 0, 0x08);
  ShowNextFrame(cube);
  Transformation<Cube> transformation{cube};

  EXPECT_EQ(transformation.ShiftUpward(), Error::kNone);

  ShowNextFrame(cube);
  EXPECT_EQ(cube.GetVoxelsXFast(1, 1), 0x08);
  EXPECT_EQ(cube.GetVoxelsXFast(1, 0), 0x00);
  EXPECT_EQ(cube.GetVoxelsXFast(1, 2), 0x00);
}

TEST_F(TransformationTest, ShiftsTwiceBeforeAFrameIsShown) {
  Cube cube;
  cube.SetVoxelsXFast(1, 0, 0x08);
  Transformation<Cube> transformation{cube};

  EXPECT_EQ(transformation.ShiftUpward(), Error::kNone);
  EXPECT_EQ(transformation.ShiftUpward(), Error::kNone);

  EXPECT_EQ(cube.GetVoxelsXFast(1, 2), 0x08);
  EXPECT_EQ(cube.GetVoxelsXFast(1, 1), 0x00);
}

TEST_F(TransformationTest, DropsTheTopRowShiftingUpward) {
  Cube cube;
  Start(cube);
  cube.SetVoxelsXFast(1, 7, 0x08);
  ShowNextFrame(cube);
  Transformation<Cube> transformation{cube};

  EXPECT_EQ(transformation.ShiftUpward(), Error::kNone);

  ShowNextFrame(cube);
  EXPECT_EQ(cube.GetVoxelsXFast(1, 0), 0x00);
  EXPECT_EQ(cube.GetVoxelsXFast(1, 7), 0x00);
}

TEST_F(TransformationTest, TurnsTheTopRowToTheBottomShiftingUpward) {
  Cube cube;
  Start(cube);
  cube.SetVoxelsXFast(1, 7, 0x08);
  ShowNextFrame(cube);
  Transformation<Cube> transformation{cube};

  EXPECT_EQ(transformation.ShiftUpward(true), Error::kNone);

  ShowNextFrame(cube);
  EXPECT_EQ(cube.GetVoxelsXFast(1, 0), 0x08);
}

TEST_F(TransformationTest, ShiftsARowDownward) {
  Cube cube;
  Start(cube);
  cube.SetVoxelsXFast(1, 1, 0x08);
  ShowNextFrame(cube);
  Transformation<Cube> transformation{cube};

  EXPECT_EQ(transformation.ShiftDownward(), Error::kNone);

  ShowNextFrame(cube);
  EXPECT_EQ(cube.GetVoxelsXFast(1, 0), 0x08);
  EXPECT_EQ(cube.GetVoxelsXFast(1, 1), 0x00);
}

TEST_F(TransformationTest, DropsTheBottomRowShiftingDownward) {
  Cube cube;
  Start(cube);
  cube.SetVoxelsXFast(1, 0, 0x08);
  ShowNextFrame(cube);
  Transformation<Cube> transformation{cube};

  EXPECT_EQ(transformation.ShiftDownward(), Error::kNone);

  ShowNextFrame(cube);
  EXPECT_EQ(cube.GetVoxelsXFast(1, 0), 0x00);
  EXPECT_EQ(cube.GetVoxelsXFast(1, 7), 0x00);
}

TEST_F(TransformationTest, TurnsTheBottomRowToTheTopShiftingDownward) {
  Cube cube;
  Start(cube);
  cube.SetVoxelsXFast(1, 0, 0x08);
  ShowNextFrame(cube);
  Transformation<Cube> transformation{cube};

  EXPECT_EQ(transformation.ShiftDownward(true), Error::kNone);

  ShowNextFrame(cube);
  EXPECT_EQ(cube.GetVoxelsXFast(1, 7), 0x08);
}

TEST_F(TransformationTest, ShiftsARowLeft) {
  Cube cube;
  Start(cube);
  cube.SetVoxelsXFast(3, 0, 0x08);
  ShowNextFrame(cube);
  Transformation<Cube> transformation{cube};

  EXPECT_EQ(transformation.ShiftLeft(), Error::kNone);

  ShowNextFrame(cube);
  EXPECT_EQ(cube.GetVoxelsXFast(2, 0), 0x08);
  EXPECT_EQ(cube.GetVoxelsXFast(3, 0), 0x00);
}

TEST_F(TransformationTest, DropsTheLeftRowShiftingLeft) {
  Cube cube;
  Start(cube);
  cube.SetVoxelsXFast(0, 0, 0x08);
  ShowNextFrame(cube);
  Transformation<Cube> transformation{cube};

  EXPECT_EQ(transformation.ShiftLeft(), Error::kNone);

  ShowNextFrame(cube);
  EXPECT_EQ(cube.GetVoxelsXFast(0, 0), 0x00);
  EXPECT_EQ(cube.GetVoxelsXFast(7, 0), 0x00);
}

TEST_F(TransformationTest, TurnsTheLeftRowToTheRightShiftingLeft) {
  Cube cube;
  Start(cube);
  cube.SetVoxelsXFast(0, 0, 0x08);
  ShowNextFrame(cube);
  Transformation<Cube> transformation{cube};

  EXPECT_EQ(transformation.ShiftLeft(true), Error::kNone);

  ShowNextFrame(cube);
  EXPECT_EQ(cube.GetVoxelsXFast(7, 0), 0x08);
}

TEST_F(TransformationTest, ShiftsARowRight) {
  Cube cube;
  Start(cube);
  cube.SetVoxelsXFast(3, 0, 0x08);
  ShowNextFrame(cube);
  Transformation<Cube> transformation{cube};

  EXPECT_EQ(transformation.ShiftRight(), Error::kNone);

  ShowNextFrame(cube);
  EXPECT_EQ(cube.GetVoxelsXFast(4, 0), 0x08);
  EXPECT_EQ(cube.GetVoxelsXFast(3, 0), 0x00);
  EXPECT_EQ(cube.GetVoxelsXFast(5, 0), 0x00);
}

TEST_F(TransformationTest, DropsTheRightRowShiftingRight) {
  Cube cube;
  Start(cube);
  cube.SetVoxelsXFast(7, 0, 0x08);
  ShowNextFrame(cube);
  Transformation<Cube> transformation{cube};

  EXPECT_EQ(transformation.ShiftRight(), Error::kNone);

  ShowNextFrame(cube);
  EXPECT_EQ(cube.GetVoxelsXFast(0, 0), 0x00);
  EXPECT_EQ(cube.GetVoxelsXFast(7, 0), 0x00);
}

TEST_F(TransformationTest, TurnsTheRightRowToTheLeftShiftingRight) {
  Cube cube;
  Start(cube);
  cube.SetVoxelsXFast(7, 0, 0x08);
  ShowNextFrame(cube);
  Transformation<Cube> transformation{cube};

  EXPECT_EQ(transformation.ShiftRight(true), Error::kNone);

  ShowNextFrame(cube);
  EXPECT_EQ(cube.GetVoxelsXFast(0, 0), 0x08);
}

TEST_F(TransformationTest, RefusesTheCircleZero) {
  Cube cube;
  Transformation<Cube> transformation{cube};

  EXPECT_EQ(
      transformation.ShiftCircle(Axis::kZ, RotationDirection::kClockwise, 0),
      Error::kOutOfRange);
}

TEST_F(TransformationTest, TurnsTheOuterCircleClockwiseAboutZ) {
  Cube cube;
  Start(cube);
  cube.SetVoxelFast(0, 3, 0);
  ShowNextFrame(cube);
  Transformation<Cube> transformation{cube};

  EXPECT_EQ(
      transformation.ShiftCircle(Axis::kZ, RotationDirection::kClockwise, 1),
      Error::kNone);

  ShowNextFrame(cube);
  EXPECT_EQ(cube.GetVoxelFast(0, 2, 0), 1);
  EXPECT_EQ(cube.GetVoxelFast(0, 3, 0), 0);
}

TEST_F(TransformationTest, TurnsTwiceBeforeAFrameIsShown) {
  Cube cube;
  cube.SetVoxelFast(0, 3, 0);
  Transformation<Cube> transformation{cube};

  EXPECT_EQ(
      transformation.ShiftCircle(Axis::kZ, RotationDirection::kClockwise, 1),
      Error::kNone);
  EXPECT_EQ(
      transformation.ShiftCircle(Axis::kZ, RotationDirection::kClockwise, 1),
      Error::kNone);

  EXPECT_EQ(cube.GetVoxelFast(0, 1, 0), 1);
  EXPECT_EQ(cube.GetVoxelFast(0, 2, 0), 0);
  EXPECT_EQ(cube.GetVoxelFast(0, 3, 0), 0);
}

TEST_F(TransformationTest, TurnsACornerClockwiseAboutZ) {
  Cube cube;
  Start(cube);
  cube.SetVoxelFast(0, 0, 0);
  ShowNextFrame(cube);
  Transformation<Cube> transformation{cube};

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
  Transformation<Cube> transformation{cube};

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
  Transformation<Cube> transformation{cube};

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
  Transformation<Cube> transformation{cube};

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
  Transformation<Cube> transformation{cube};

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
  Transformation<Cube> transformation{cube};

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
  Transformation<Cube> transformation{cube};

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
  Transformation<Cube> transformation{cube};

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
  Transformation<Cube> transformation{cube};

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
  Transformation<Cube> transformation{cube};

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
  Transformation<Cube> transformation{cube};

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
  Transformation<Cube> transformation{cube};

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
  Transformation<Cube> transformation{cube};

  EXPECT_EQ(
      transformation.ShiftCircle(Axis::kY, RotationDirection::kClockwise, 1),
      Error::kNone);

  ShowNextFrame(cube);
  EXPECT_EQ(cube.GetVoxelFast(2, 7, 0), 1);
  EXPECT_EQ(cube.GetVoxelFast(3, 7, 0), 0);
}

TEST_F(TransformationTest, RefusesAnAxisItDoesNotName) {
  Cube cube;
  Transformation<Cube> transformation{cube};
  // A value no enumerator names, which ShiftCircle() refuses (CodingStyle
  // T-15).
  Axis const unnamed{static_cast<Axis>(3)};

  EXPECT_EQ(
      transformation.ShiftCircle(unnamed, RotationDirection::kClockwise, 1),
      Error::kOutOfRange);
}

TEST_F(TransformationTest, RefusesADirectionItDoesNotName) {
  Cube cube;
  Transformation<Cube> transformation{cube};
  // As the axis above (CodingStyle T-15).
  RotationDirection const unnamed{static_cast<RotationDirection>(2)};

  EXPECT_EQ(transformation.ShiftCircle(Axis::kZ, unnamed, 1),
            Error::kOutOfRange);
}

TEST_F(TransformationTest, RefusesToShiftForwardWhileTheNextFrameIsReady) {
  Cube cube;
  cube.SetVoxelsXFast(1, 1, 0x08);
  MarkTheNextFrameReady(cube);
  Transformation<Cube> transformation{cube};

  EXPECT_EQ(transformation.ShiftForward(), Error::kWrongState);

  EXPECT_EQ(cube.GetVoxelsXFast(1, 1), 0x08);
}

TEST_F(TransformationTest, RefusesToShiftBackwardWhileTheNextFrameIsReady) {
  Cube cube;
  cube.SetVoxelsXFast(1, 1, 0x08);
  MarkTheNextFrameReady(cube);
  Transformation<Cube> transformation{cube};

  EXPECT_EQ(transformation.ShiftBackward(), Error::kWrongState);

  EXPECT_EQ(cube.GetVoxelsXFast(1, 1), 0x08);
}

TEST_F(TransformationTest, RefusesToShiftUpwardWhileTheNextFrameIsReady) {
  Cube cube;
  cube.SetVoxelsXFast(1, 1, 0x08);
  MarkTheNextFrameReady(cube);
  Transformation<Cube> transformation{cube};

  EXPECT_EQ(transformation.ShiftUpward(), Error::kWrongState);

  EXPECT_EQ(cube.GetVoxelsXFast(1, 1), 0x08);
}

TEST_F(TransformationTest, RefusesToShiftDownwardWhileTheNextFrameIsReady) {
  Cube cube;
  cube.SetVoxelsXFast(1, 1, 0x08);
  MarkTheNextFrameReady(cube);
  Transformation<Cube> transformation{cube};

  EXPECT_EQ(transformation.ShiftDownward(), Error::kWrongState);

  EXPECT_EQ(cube.GetVoxelsXFast(1, 1), 0x08);
}

TEST_F(TransformationTest, RefusesToShiftLeftWhileTheNextFrameIsReady) {
  Cube cube;
  cube.SetVoxelsXFast(1, 1, 0x08);
  MarkTheNextFrameReady(cube);
  Transformation<Cube> transformation{cube};

  EXPECT_EQ(transformation.ShiftLeft(), Error::kWrongState);

  EXPECT_EQ(cube.GetVoxelsXFast(1, 1), 0x08);
}

TEST_F(TransformationTest, RefusesToShiftRightWhileTheNextFrameIsReady) {
  Cube cube;
  cube.SetVoxelsXFast(1, 1, 0x08);
  MarkTheNextFrameReady(cube);
  Transformation<Cube> transformation{cube};

  EXPECT_EQ(transformation.ShiftRight(), Error::kWrongState);

  EXPECT_EQ(cube.GetVoxelsXFast(1, 1), 0x08);
}

TEST_F(TransformationTest, RefusesToTurnACircleWhileTheNextFrameIsReady) {
  Cube cube;
  cube.SetVoxelFast(0, 3, 0);
  MarkTheNextFrameReady(cube);
  Transformation<Cube> transformation{cube};

  EXPECT_EQ(
      transformation.ShiftCircle(Axis::kZ, RotationDirection::kClockwise, 1),
      Error::kWrongState);

  EXPECT_EQ(cube.GetVoxelFast(0, 3, 0), 1);
}

TEST_F(TransformationTest, RotatesAboutZClockwise) {
  Cube cube;
  cube.SetVoxelFast(0, 3, 4);
  Transformation<Cube> transformation{cube};

  EXPECT_EQ(transformation.Rotate(Axis::kZ, RotationDirection::kClockwise),
            Error::kNone);

  EXPECT_EQ(cube.GetVoxelFast(4, 0, 4), 1);
  EXPECT_EQ(cube.GetVoxelFast(0, 3, 4), 0);
}

TEST_F(TransformationTest, RotatesAboutZCounterclockwise) {
  Cube cube;
  cube.SetVoxelFast(0, 3, 4);
  Transformation<Cube> transformation{cube};

  EXPECT_EQ(
      transformation.Rotate(Axis::kZ, RotationDirection::kCounterclockwise),
      Error::kNone);

  EXPECT_EQ(cube.GetVoxelFast(3, 7, 4), 1);
  EXPECT_EQ(cube.GetVoxelFast(0, 3, 4), 0);
}

TEST_F(TransformationTest, RotatesAboutXClockwise) {
  Cube cube;
  cube.SetVoxelFast(5, 0, 3);
  Transformation<Cube> transformation{cube};

  EXPECT_EQ(transformation.Rotate(Axis::kX, RotationDirection::kClockwise),
            Error::kNone);

  EXPECT_EQ(cube.GetVoxelFast(5, 4, 0), 1);
  EXPECT_EQ(cube.GetVoxelFast(5, 0, 3), 0);
}

TEST_F(TransformationTest, RotatesAboutYClockwise) {
  Cube cube;
  cube.SetVoxelFast(3, 6, 0);
  Transformation<Cube> transformation{cube};

  EXPECT_EQ(transformation.Rotate(Axis::kY, RotationDirection::kClockwise),
            Error::kNone);

  EXPECT_EQ(cube.GetVoxelFast(0, 6, 4), 1);
  EXPECT_EQ(cube.GetVoxelFast(3, 6, 0), 0);
}

TEST_F(TransformationTest, KeepsEveryVoxelLitWhenItRotates) {
  Cube cube;
  ASSERT_EQ(cube.SetVoxels(), Error::kNone);
  Transformation<Cube> transformation{cube};

  EXPECT_EQ(transformation.Rotate(Axis::kY, RotationDirection::kClockwise),
            Error::kNone);

  EXPECT_EQ(cube.GetVoxelsXFast(0, 0), 0xFF);
  EXPECT_EQ(cube.GetVoxelsXFast(7, 7), 0xFF);
}

TEST_F(TransformationTest, GivesTheFrameBackAfterFourQuarterTurns) {
  Cube cube;
  cube.SetVoxelsXFast(1, 2, 0x35);
  cube.SetVoxelsXFast(6, 7, 0x81);
  Transformation<Cube> transformation{cube};
  ASSERT_EQ(transformation.Rotate(Axis::kX, RotationDirection::kClockwise),
            Error::kNone);
  ASSERT_EQ(transformation.Rotate(Axis::kX, RotationDirection::kClockwise),
            Error::kNone);
  ASSERT_EQ(transformation.Rotate(Axis::kX, RotationDirection::kClockwise),
            Error::kNone);

  EXPECT_EQ(transformation.Rotate(Axis::kX, RotationDirection::kClockwise),
            Error::kNone);

  EXPECT_EQ(cube.GetVoxelsXFast(1, 2), 0x35);
  EXPECT_EQ(cube.GetVoxelsXFast(6, 7), 0x81);
}

TEST_F(TransformationTest, RefusesToRotateAboutAnAxisItDoesNotName) {
  Cube cube;
  cube.SetVoxelFast(0, 3, 4);
  Transformation<Cube> transformation{cube};
  // A value no enumerator names, which Rotate() refuses (CodingStyle T-15).
  Axis const unnamed{static_cast<Axis>(3)};

  EXPECT_EQ(transformation.Rotate(unnamed, RotationDirection::kClockwise),
            Error::kOutOfRange);

  EXPECT_EQ(cube.GetVoxelFast(0, 3, 4), 1);
}

TEST_F(TransformationTest, RefusesToRotateInADirectionItDoesNotName) {
  Cube cube;
  cube.SetVoxelFast(0, 3, 4);
  Transformation<Cube> transformation{cube};
  // A value no enumerator names, which Rotate() refuses (CodingStyle T-15).
  RotationDirection const unnamed{static_cast<RotationDirection>(2)};

  EXPECT_EQ(transformation.Rotate(Axis::kZ, unnamed), Error::kOutOfRange);

  EXPECT_EQ(cube.GetVoxelFast(0, 3, 4), 1);
}

TEST_F(TransformationTest, RefusesToRotateWhileTheNextFrameIsReady) {
  Cube cube;
  cube.SetVoxelFast(0, 3, 4);
  MarkTheNextFrameReady(cube);
  Transformation<Cube> transformation{cube};

  EXPECT_EQ(transformation.Rotate(Axis::kZ, RotationDirection::kClockwise),
            Error::kWrongState);

  EXPECT_EQ(cube.GetVoxelFast(0, 3, 4), 1);
}

TEST_F(TransformationTest, MirrorsAcrossX) {
  Cube cube;
  cube.SetVoxelFast(1, 2, 3);
  Transformation<Cube> transformation{cube};

  EXPECT_EQ(transformation.Mirror(Axis::kX), Error::kNone);

  EXPECT_EQ(cube.GetVoxelFast(6, 2, 3), 1);
  EXPECT_EQ(cube.GetVoxelFast(1, 2, 3), 0);
}

TEST_F(TransformationTest, MirrorsAcrossY) {
  Cube cube;
  cube.SetVoxelFast(1, 2, 3);
  Transformation<Cube> transformation{cube};

  EXPECT_EQ(transformation.Mirror(Axis::kY), Error::kNone);

  EXPECT_EQ(cube.GetVoxelFast(1, 5, 3), 1);
  EXPECT_EQ(cube.GetVoxelFast(1, 2, 3), 0);
}

TEST_F(TransformationTest, MirrorsAcrossZ) {
  Cube cube;
  cube.SetVoxelFast(1, 2, 3);
  Transformation<Cube> transformation{cube};

  EXPECT_EQ(transformation.Mirror(Axis::kZ), Error::kNone);

  EXPECT_EQ(cube.GetVoxelFast(1, 2, 4), 1);
  EXPECT_EQ(cube.GetVoxelFast(1, 2, 3), 0);
}

TEST_F(TransformationTest, MirrorsTheVoxelsAtTheFarEdgeAsWell) {
  Cube cube;
  cube.SetVoxelFast(7, 0, 0);
  Transformation<Cube> transformation{cube};

  EXPECT_EQ(transformation.Mirror(Axis::kX), Error::kNone);

  EXPECT_EQ(cube.GetVoxelFast(0, 0, 0), 1);
  EXPECT_EQ(cube.GetVoxelFast(7, 0, 0), 0);
}

TEST_F(TransformationTest, RefusesToMirrorAcrossAnAxisItDoesNotName) {
  Cube cube;
  cube.SetVoxelFast(1, 2, 3);
  Transformation<Cube> transformation{cube};
  // A value no enumerator names, which Mirror() refuses (CodingStyle T-15).
  Axis const unnamed{static_cast<Axis>(3)};

  EXPECT_EQ(transformation.Mirror(unnamed), Error::kOutOfRange);

  EXPECT_EQ(cube.GetVoxelFast(1, 2, 3), 1);
}

TEST_F(TransformationTest, RefusesToMirrorWhileTheNextFrameIsReady) {
  Cube cube;
  cube.SetVoxelFast(1, 2, 3);
  MarkTheNextFrameReady(cube);
  Transformation<Cube> transformation{cube};

  EXPECT_EQ(transformation.Mirror(Axis::kZ), Error::kWrongState);

  EXPECT_EQ(cube.GetVoxelFast(1, 2, 3), 1);
}

}  // namespace
}  // namespace ledcube
