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

TEST(TransformTest, RefusesACircleBeyondTheCube) {
  Frame frame;

  EXPECT_EQ(ShiftCircle(frame, Axis::kZ, RotationDirection::kClockwise, 5),
            Error::kOutOfRange);
}

TEST(TransformTest, ShiftsTheLastRowDownward) {
  Frame frame;
  frame.SetVoxelsXFast(7, 1, 0x08);

  ShiftDownward(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(7, 0), 0x08);
  EXPECT_EQ(frame.GetVoxelsXFast(7, 1), 0x00);
}

TEST(TransformTest, ShiftsAVoxelForward) {
  Frame frame;
  frame.SetVoxelsXFast(1, 0, 0x08);

  ShiftForward(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(1, 0), 0x04);
}

TEST(TransformTest, DropsTheFrontVoxelShiftingForward) {
  Frame frame;
  frame.SetVoxelsXFast(1, 0, 0x01);

  ShiftForward(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(1, 0), 0x00);
}

TEST(TransformTest, TurnsTheFrontVoxelToTheBackShiftingForward) {
  Frame frame;
  frame.SetVoxelsXFast(1, 0, 0x01);

  ShiftForward(frame, true);

  EXPECT_EQ(frame.GetVoxelsXFast(1, 0), 0x80);
}

TEST(TransformTest, ShiftsAVoxelBackward) {
  Frame frame;
  frame.SetVoxelsXFast(1, 0, 0x08);

  ShiftBackward(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(1, 0), 0x10);
}

TEST(TransformTest, DropsTheBackVoxelShiftingBackward) {
  Frame frame;
  frame.SetVoxelsXFast(1, 0, 0x80);

  ShiftBackward(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(1, 0), 0x00);
}

TEST(TransformTest, TurnsTheBackVoxelToTheFrontShiftingBackward) {
  Frame frame;
  frame.SetVoxelsXFast(1, 0, 0x80);

  ShiftBackward(frame, true);

  EXPECT_EQ(frame.GetVoxelsXFast(1, 0), 0x01);
}

TEST(TransformTest, ShiftsARowUpward) {
  Frame frame;
  frame.SetVoxelsXFast(1, 0, 0x08);

  ShiftUpward(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(1, 1), 0x08);
  EXPECT_EQ(frame.GetVoxelsXFast(1, 0), 0x00);
  EXPECT_EQ(frame.GetVoxelsXFast(1, 2), 0x00);
}

TEST(TransformTest, AddsTwoShiftsUp) {
  Frame frame;
  frame.SetVoxelsXFast(1, 0, 0x08);

  ShiftUpward(frame);
  ShiftUpward(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(1, 2), 0x08);
  EXPECT_EQ(frame.GetVoxelsXFast(1, 1), 0x00);
}

TEST(TransformTest, DropsTheTopRowShiftingUpward) {
  Frame frame;
  frame.SetVoxelsXFast(1, 7, 0x08);

  ShiftUpward(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(1, 0), 0x00);
  EXPECT_EQ(frame.GetVoxelsXFast(1, 7), 0x00);
}

TEST(TransformTest, TurnsTheTopRowToTheBottomShiftingUpward) {
  Frame frame;
  frame.SetVoxelsXFast(1, 7, 0x08);

  ShiftUpward(frame, true);

  EXPECT_EQ(frame.GetVoxelsXFast(1, 0), 0x08);
}

TEST(TransformTest, ShiftsARowDownward) {
  Frame frame;
  frame.SetVoxelsXFast(1, 1, 0x08);

  ShiftDownward(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(1, 0), 0x08);
  EXPECT_EQ(frame.GetVoxelsXFast(1, 1), 0x00);
}

TEST(TransformTest, DropsTheBottomRowShiftingDownward) {
  Frame frame;
  frame.SetVoxelsXFast(1, 0, 0x08);

  ShiftDownward(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(1, 0), 0x00);
  EXPECT_EQ(frame.GetVoxelsXFast(1, 7), 0x00);
}

TEST(TransformTest, TurnsTheBottomRowToTheTopShiftingDownward) {
  Frame frame;
  frame.SetVoxelsXFast(1, 0, 0x08);

  ShiftDownward(frame, true);

  EXPECT_EQ(frame.GetVoxelsXFast(1, 7), 0x08);
}

TEST(TransformTest, ShiftsARowLeft) {
  Frame frame;
  frame.SetVoxelsXFast(3, 0, 0x08);

  ShiftLeft(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(2, 0), 0x08);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 0), 0x00);
}

TEST(TransformTest, DropsTheLeftRowShiftingLeft) {
  Frame frame;
  frame.SetVoxelsXFast(0, 0, 0x08);

  ShiftLeft(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x00);
  EXPECT_EQ(frame.GetVoxelsXFast(7, 0), 0x00);
}

TEST(TransformTest, TurnsTheLeftRowToTheRightShiftingLeft) {
  Frame frame;
  frame.SetVoxelsXFast(0, 0, 0x08);

  ShiftLeft(frame, true);

  EXPECT_EQ(frame.GetVoxelsXFast(7, 0), 0x08);
}

TEST(TransformTest, ShiftsARowRight) {
  Frame frame;
  frame.SetVoxelsXFast(3, 0, 0x08);

  ShiftRight(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(4, 0), 0x08);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 0), 0x00);
  EXPECT_EQ(frame.GetVoxelsXFast(5, 0), 0x00);
}

TEST(TransformTest, DropsTheRightRowShiftingRight) {
  Frame frame;
  frame.SetVoxelsXFast(7, 0, 0x08);

  ShiftRight(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x00);
  EXPECT_EQ(frame.GetVoxelsXFast(7, 0), 0x00);
}

TEST(TransformTest, TurnsTheRightRowToTheLeftShiftingRight) {
  Frame frame;
  frame.SetVoxelsXFast(7, 0, 0x08);

  ShiftRight(frame, true);

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x08);
}

TEST(TransformTest, RefusesTheCircleZero) {
  Frame frame;

  EXPECT_EQ(ShiftCircle(frame, Axis::kZ, RotationDirection::kClockwise, 0),
            Error::kOutOfRange);
}

TEST(TransformTest, TurnsTheOuterCircleClockwiseAboutZ) {
  Frame frame;
  frame.SetVoxelFast(0, 3, 0);

  EXPECT_EQ(ShiftCircle(frame, Axis::kZ, RotationDirection::kClockwise, 1),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelFast(0, 2, 0), 1);
  EXPECT_EQ(frame.GetVoxelFast(0, 3, 0), 0);
}

TEST(TransformTest, AddsTwoTurnsOfACircleUp) {
  Frame frame;
  frame.SetVoxelFast(0, 3, 0);

  EXPECT_EQ(ShiftCircle(frame, Axis::kZ, RotationDirection::kClockwise, 1),
            utl::Status::Ok());
  EXPECT_EQ(ShiftCircle(frame, Axis::kZ, RotationDirection::kClockwise, 1),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelFast(0, 1, 0), 1);
  EXPECT_EQ(frame.GetVoxelFast(0, 2, 0), 0);
  EXPECT_EQ(frame.GetVoxelFast(0, 3, 0), 0);
}

TEST(TransformTest, TurnsACornerClockwiseAboutZ) {
  Frame frame;
  frame.SetVoxelFast(0, 0, 0);

  EXPECT_EQ(ShiftCircle(frame, Axis::kZ, RotationDirection::kClockwise, 1),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelFast(1, 0, 0), 1);
  EXPECT_EQ(frame.GetVoxelFast(0, 0, 0), 0);
}

TEST(TransformTest, TurnsTheOuterCircleCounterclockwiseAboutZ) {
  Frame frame;
  frame.SetVoxelFast(3, 0, 0);

  EXPECT_EQ(
      ShiftCircle(frame, Axis::kZ, RotationDirection::kCounterclockwise, 1),
      utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelFast(2, 0, 0), 1);
  EXPECT_EQ(frame.GetVoxelFast(3, 0, 0), 0);
}

TEST(TransformTest, TurnsACornerCounterclockwiseAboutZ) {
  Frame frame;
  frame.SetVoxelFast(0, 0, 0);

  EXPECT_EQ(
      ShiftCircle(frame, Axis::kZ, RotationDirection::kCounterclockwise, 1),
      utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelFast(0, 1, 0), 1);
  EXPECT_EQ(frame.GetVoxelFast(0, 0, 0), 0);
}

TEST(TransformTest, TurnsTheInnerCircleAboutZ) {
  Frame frame;
  frame.SetVoxelFast(3, 4, 0);

  EXPECT_EQ(ShiftCircle(frame, Axis::kZ, RotationDirection::kClockwise, 4),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelFast(3, 3, 0), 1);
  EXPECT_EQ(frame.GetVoxelFast(3, 4, 0), 0);
}

TEST(TransformTest, TurnsTheCircleOfEveryLayerAboutZ) {
  Frame frame;
  frame.SetVoxelFast(0, 3, 7);

  EXPECT_EQ(ShiftCircle(frame, Axis::kZ, RotationDirection::kClockwise, 1),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelFast(0, 2, 7), 1);
}

TEST(TransformTest, TurnsTheOuterCircleClockwiseAboutX) {
  Frame frame;
  frame.SetVoxelFast(0, 0, 3);

  EXPECT_EQ(ShiftCircle(frame, Axis::kX, RotationDirection::kClockwise, 1),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelFast(0, 0, 2), 1);
  EXPECT_EQ(frame.GetVoxelFast(0, 0, 3), 0);
}

TEST(TransformTest, TurnsACornerClockwiseAboutX) {
  Frame frame;
  frame.SetVoxelFast(0, 0, 0);

  EXPECT_EQ(ShiftCircle(frame, Axis::kX, RotationDirection::kClockwise, 1),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelFast(0, 1, 0), 1);
  EXPECT_EQ(frame.GetVoxelFast(0, 0, 0), 0);
}

TEST(TransformTest, TurnsTheOuterCircleCounterclockwiseAboutX) {
  Frame frame;
  frame.SetVoxelFast(0, 3, 0);

  EXPECT_EQ(
      ShiftCircle(frame, Axis::kX, RotationDirection::kCounterclockwise, 1),
      utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelFast(0, 2, 0), 1);
  EXPECT_EQ(frame.GetVoxelFast(0, 3, 0), 0);
}

TEST(TransformTest, TurnsTheCircleOfEveryPlaneAboutX) {
  Frame frame;
  frame.SetVoxelFast(7, 0, 3);

  EXPECT_EQ(ShiftCircle(frame, Axis::kX, RotationDirection::kClockwise, 1),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelFast(7, 0, 2), 1);
  EXPECT_EQ(frame.GetVoxelFast(7, 0, 3), 0);
}

TEST(TransformTest, TurnsTheOuterCircleClockwiseAboutY) {
  Frame frame;
  frame.SetVoxelFast(3, 0, 0);

  EXPECT_EQ(ShiftCircle(frame, Axis::kY, RotationDirection::kClockwise, 1),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelFast(2, 0, 0), 1);
  EXPECT_EQ(frame.GetVoxelFast(3, 0, 0), 0);
}

TEST(TransformTest, TurnsACornerClockwiseAboutY) {
  Frame frame;
  frame.SetVoxelFast(0, 0, 0);

  EXPECT_EQ(ShiftCircle(frame, Axis::kY, RotationDirection::kClockwise, 1),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelFast(0, 0, 1), 1);
  EXPECT_EQ(frame.GetVoxelFast(0, 0, 0), 0);
}

TEST(TransformTest, TurnsTheOuterCircleCounterclockwiseAboutY) {
  Frame frame;
  frame.SetVoxelFast(0, 0, 3);

  EXPECT_EQ(
      ShiftCircle(frame, Axis::kY, RotationDirection::kCounterclockwise, 1),
      utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelFast(0, 0, 2), 1);
  EXPECT_EQ(frame.GetVoxelFast(0, 0, 3), 0);
}

TEST(TransformTest, TurnsTheCircleOfEveryPlaneAboutY) {
  Frame frame;
  frame.SetVoxelFast(3, 7, 0);

  EXPECT_EQ(ShiftCircle(frame, Axis::kY, RotationDirection::kClockwise, 1),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelFast(2, 7, 0), 1);
  EXPECT_EQ(frame.GetVoxelFast(3, 7, 0), 0);
}

TEST(TransformTest, RefusesAnAxisItDoesNotName) {
  Frame frame;
  // A value no enumerator names, which ShiftCircle() refuses (coding-style.md
  // T-15).
  Axis const unnamed{static_cast<Axis>(3)};

  EXPECT_EQ(ShiftCircle(frame, unnamed, RotationDirection::kClockwise, 1),
            Error::kOutOfRange);
}

TEST(TransformTest, RefusesADirectionItDoesNotName) {
  Frame frame;
  // As the axis above (coding-style.md T-15).
  RotationDirection const unnamed{static_cast<RotationDirection>(2)};

  EXPECT_EQ(ShiftCircle(frame, Axis::kZ, unnamed, 1), Error::kOutOfRange);
}

TEST(TransformTest, RotatesAboutZClockwise) {
  Frame frame;
  frame.SetVoxelFast(0, 3, 4);

  EXPECT_EQ(Rotate(frame, Axis::kZ, RotationDirection::kClockwise),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelFast(4, 0, 4), 1);
  EXPECT_EQ(frame.GetVoxelFast(0, 3, 4), 0);
}

TEST(TransformTest, RotatesAboutZCounterclockwise) {
  Frame frame;
  frame.SetVoxelFast(0, 3, 4);

  EXPECT_EQ(Rotate(frame, Axis::kZ, RotationDirection::kCounterclockwise),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelFast(3, 7, 4), 1);
  EXPECT_EQ(frame.GetVoxelFast(0, 3, 4), 0);
}

TEST(TransformTest, RotatesAboutXClockwise) {
  Frame frame;
  frame.SetVoxelFast(5, 0, 3);

  EXPECT_EQ(Rotate(frame, Axis::kX, RotationDirection::kClockwise),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelFast(5, 4, 0), 1);
  EXPECT_EQ(frame.GetVoxelFast(5, 0, 3), 0);
}

TEST(TransformTest, RotatesAboutYClockwise) {
  Frame frame;
  frame.SetVoxelFast(3, 6, 0);

  EXPECT_EQ(Rotate(frame, Axis::kY, RotationDirection::kClockwise),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelFast(0, 6, 4), 1);
  EXPECT_EQ(frame.GetVoxelFast(3, 6, 0), 0);
}

TEST(TransformTest, KeepsEveryVoxelLitWhenItRotates) {
  Frame frame;
  frame.SetVoxels();

  EXPECT_EQ(Rotate(frame, Axis::kY, RotationDirection::kClockwise),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0xFF);
  EXPECT_EQ(frame.GetVoxelsXFast(7, 7), 0xFF);
}

TEST(TransformTest, GivesTheFrameBackAfterFourQuarterTurns) {
  Frame frame;
  frame.SetVoxelsXFast(1, 2, 0x35);
  frame.SetVoxelsXFast(6, 7, 0x81);
  ASSERT_EQ(Rotate(frame, Axis::kX, RotationDirection::kClockwise),
            utl::Status::Ok());
  ASSERT_EQ(Rotate(frame, Axis::kX, RotationDirection::kClockwise),
            utl::Status::Ok());
  ASSERT_EQ(Rotate(frame, Axis::kX, RotationDirection::kClockwise),
            utl::Status::Ok());

  EXPECT_EQ(Rotate(frame, Axis::kX, RotationDirection::kClockwise),
            utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(1, 2), 0x35);
  EXPECT_EQ(frame.GetVoxelsXFast(6, 7), 0x81);
}

TEST(TransformTest, RefusesToRotateAboutAnAxisItDoesNotName) {
  Frame frame;
  frame.SetVoxelFast(0, 3, 4);
  // A value no enumerator names, which Rotate() refuses (coding-style.md T-15).
  Axis const unnamed{static_cast<Axis>(3)};

  EXPECT_EQ(Rotate(frame, unnamed, RotationDirection::kClockwise),
            Error::kOutOfRange);

  EXPECT_EQ(frame.GetVoxelFast(0, 3, 4), 1);
}

TEST(TransformTest, RefusesToRotateInADirectionItDoesNotName) {
  Frame frame;
  frame.SetVoxelFast(0, 3, 4);
  // A value no enumerator names, which Rotate() refuses (coding-style.md T-15).
  RotationDirection const unnamed{static_cast<RotationDirection>(2)};

  EXPECT_EQ(Rotate(frame, Axis::kZ, unnamed), Error::kOutOfRange);

  EXPECT_EQ(frame.GetVoxelFast(0, 3, 4), 1);
}

TEST(TransformTest, MirrorsAcrossX) {
  Frame frame;
  frame.SetVoxelFast(1, 2, 3);

  EXPECT_EQ(Mirror(frame, Axis::kX), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelFast(6, 2, 3), 1);
  EXPECT_EQ(frame.GetVoxelFast(1, 2, 3), 0);
}

TEST(TransformTest, MirrorsAcrossY) {
  Frame frame;
  frame.SetVoxelFast(1, 2, 3);

  EXPECT_EQ(Mirror(frame, Axis::kY), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelFast(1, 5, 3), 1);
  EXPECT_EQ(frame.GetVoxelFast(1, 2, 3), 0);
}

TEST(TransformTest, MirrorsAcrossZ) {
  Frame frame;
  frame.SetVoxelFast(1, 2, 3);

  EXPECT_EQ(Mirror(frame, Axis::kZ), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelFast(1, 2, 4), 1);
  EXPECT_EQ(frame.GetVoxelFast(1, 2, 3), 0);
}

TEST(TransformTest, MirrorsTheVoxelsAtTheFarEdgeAsWell) {
  Frame frame;
  frame.SetVoxelFast(7, 0, 0);

  EXPECT_EQ(Mirror(frame, Axis::kX), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelFast(0, 0, 0), 1);
  EXPECT_EQ(frame.GetVoxelFast(7, 0, 0), 0);
}

TEST(TransformTest, RefusesToMirrorAcrossAnAxisItDoesNotName) {
  Frame frame;
  frame.SetVoxelFast(1, 2, 3);
  // A value no enumerator names, which Mirror() refuses (coding-style.md T-15).
  Axis const unnamed{static_cast<Axis>(3)};

  EXPECT_EQ(Mirror(frame, unnamed), Error::kOutOfRange);

  EXPECT_EQ(frame.GetVoxelFast(1, 2, 3), 1);
}

}  // namespace
}  // namespace ledcube
