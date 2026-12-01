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

}  // namespace
}  // namespace ledcube
