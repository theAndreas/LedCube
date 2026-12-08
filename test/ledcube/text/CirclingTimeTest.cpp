// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/text/CirclingTime.h"

#include <Utl.h>
#include <gtest/gtest.h>
#include <stdint.h>
#include <utl/status.h>

#include "Arduino.h"
#include "avr/io.h"
#include "ledcube/Frame.h"
#include "ledcube/LedCube.h"
#include "ledcube/animation/Player.h"
#include "ledcube/text/TimeOfDay.h"
#include "test/ledcube/text/ring_rows.h"

namespace ledcube {
namespace {

// The glyphs' columns turned over, bit z for the voxel at z. "09:05" is
// '0', '9', ':' of 2 columns, '0' and '5', each with its dark column after
// it: 23 columns.
constexpr Row kZeroComesIn{{0u, 0u, 0u, 0u, 0x7Cu, 0x82u, 0x82u, 0x7Cu}};
constexpr Row kDashComesIn{{0u, 0u, 0u, 0u, 0x10u, 0x10u, 0x10u, 0x10u}};

constexpr uint16_t kStep{100u};

// Steps `time` `steps` times, as a Player does once each step's time.
void StepTimes(CirclingTime& time, uint8_t steps) {
  for (uint8_t step{0u}; step < steps; step++) {
    time.Step();
  }
}

TEST(CirclingTimeTest, ShowsNothingAtTheStart) {
  CirclingTime const time{TimeOfDay{9u, 5u}, kStep};
  Frame frame;
  frame.SetVoxels();

  time.Draw(frame);

  EXPECT_TRUE(IsDark(frame));
}

TEST(CirclingTimeTest, BringsInTheHoursWithALeadingZero) {
  CirclingTime time{TimeOfDay{9u, 5u}, kStep};
  Frame frame;
  StepTimes(time, 4u);

  time.Draw(frame);

  EXPECT_EQ(ReadAlongY(frame, kFront), kZeroComesIn);
}

// After 13 steps the front shows the columns 5 to 12: '9', its dark column,
// and ':' with its blank column and its dark one.
TEST(CirclingTimeTest, PutsAColonAfterTheHours) {
  CirclingTime time{TimeOfDay{9u, 5u}, kStep};
  Frame frame;
  StepTimes(time, 13u);

  time.Draw(frame);

  EXPECT_EQ(ReadAlongY(frame, kFront),
            (Row{{0x60u, 0x92u, 0x92u, 0x7Cu, 0u, 0x0Au, 0u, 0u}}));
}

// After 23 steps the front shows the columns 15 to 22: the end of the
// minutes' '0', its dark column, '5' and its dark column.
TEST(CirclingTimeTest, WritesTheMinutesWithALeadingZero) {
  CirclingTime time{TimeOfDay{9u, 5u}, kStep};
  Frame frame;
  StepTimes(time, 23u);

  time.Draw(frame);

  EXPECT_EQ(ReadAlongY(frame, kFront),
            (Row{{0x82u, 0x7Cu, 0u, 0xE4u, 0xA2u, 0xA2u, 0x9Cu, 0u}}));
}

TEST(CirclingTimeTest, WritesTheHoursOfMidnightAsTwoZeros) {
  CirclingTime time{TimeOfDay{0u, 0u}, kStep};
  Frame frame;
  StepTimes(time, 9u);

  time.Draw(frame);

  EXPECT_EQ(ReadAlongY(frame, kFront),
            (Row{{0x82u, 0x82u, 0x7Cu, 0u, 0x7Cu, 0x82u, 0x82u, 0x7Cu}}));
}

TEST(CirclingTimeTest, WritesTheLastMinuteOfTheDay) {
  CirclingTime time{TimeOfDay{23u, 59u}, kStep};
  Frame frame;
  StepTimes(time, 23u);

  time.Draw(frame);

  EXPECT_EQ(ReadAlongY(frame, kFront),
            (Row{{0xA2u, 0x9Cu, 0u, 0x60u, 0x92u, 0x92u, 0x7Cu, 0u}}));
}

TEST(CirclingTimeTest, WritesTheLastHourOfTheDay) {
  CirclingTime time{TimeOfDay{23u, 59u}, kStep};
  Frame frame;
  StepTimes(time, 9u);

  time.Draw(frame);

  EXPECT_EQ(ReadAlongY(frame, kFront),
            (Row{{0x8Au, 0x92u, 0x62u, 0u, 0x44u, 0x82u, 0x92u, 0x6Cu}}));
}

TEST(CirclingTimeTest, ShowsDashesForAnHourBeyondTheDay) {
  CirclingTime time{TimeOfDay{24u, 0u}, kStep};
  Frame frame;
  StepTimes(time, 4u);

  time.Draw(frame);

  EXPECT_EQ(ReadAlongY(frame, kFront), kDashComesIn);
}

TEST(CirclingTimeTest, ShowsDashesForAMinuteBeyondTheHour) {
  CirclingTime time{TimeOfDay{0u, 60u}, kStep};
  Frame frame;
  StepTimes(time, 4u);

  time.Draw(frame);

  EXPECT_EQ(ReadAlongY(frame, kFront), kDashComesIn);
}

// After 13 steps the front shows the columns 5 to 12: the second '-', its
// dark column, and ':' with its blank column and its dark one.
TEST(CirclingTimeTest, ShowsDashesAroundTheColonForATimeBeyondTheDay) {
  CirclingTime time{TimeOfDay{0u, 60u}, kStep};
  Frame frame;
  StepTimes(time, 13u);

  time.Draw(frame);

  EXPECT_EQ(ReadAlongY(frame, kFront),
            (Row{{0x10u, 0x10u, 0x10u, 0x10u, 0u, 0x0Au, 0u, 0u}}));
}

// After 23 steps the front shows the columns 15 to 22: the end of the
// minutes' first '-', its dark column, the second '-' and its dark one.
TEST(CirclingTimeTest, ShowsDashesForTheMinutesOfATimeBeyondTheDay) {
  CirclingTime time{TimeOfDay{24u, 0u}, kStep};
  Frame frame;
  StepTimes(time, 23u);

  time.Draw(frame);

  EXPECT_EQ(ReadAlongY(frame, kFront),
            (Row{{0x10u, 0x10u, 0u, 0x10u, 0x10u, 0x10u, 0x10u, 0u}}));
}

// After 10 steps the columns of the first '0' lie at the ring's 9 to 6: two
// on the left side, two on the front.
TEST(CirclingTimeTest, RunsRoundTheCornerOntoTheLeft) {
  CirclingTime time{TimeOfDay{9u, 5u}, kStep};
  Frame frame;
  StepTimes(time, 10u);

  time.Draw(frame);

  EXPECT_EQ(ReadAlongX(frame, kLeft),
            (Row{{0x82u, 0x82u, 0x7Cu, 0u, 0u, 0u, 0u, 0u}}));
}

TEST(CirclingTimeTest, LeavesTheInsideOfTheRingDark) {
  CirclingTime time{TimeOfDay{9u, 5u}, kStep};
  Frame frame;
  frame.SetVoxels();
  StepTimes(time, 13u);

  time.Draw(frame);

  EXPECT_TRUE(IsDarkInside(frame));
}

// "09:05" goes round in its 23 columns and the ring's 28: 51 steps.
TEST(CirclingTimeTest, IsNotDoneWhileTheTimeRuns) {
  CirclingTime time{TimeOfDay{9u, 5u}, kStep};

  StepTimes(time, 50u);

  EXPECT_FALSE(time.IsDone());
}

TEST(CirclingTimeTest, IsDoneOnceTheTimeHasGoneRound) {
  CirclingTime time{TimeOfDay{9u, 5u}, kStep};
  Frame frame;
  frame.SetVoxels();
  StepTimes(time, 51u);

  time.Draw(frame);

  EXPECT_TRUE(time.IsDone());
  EXPECT_TRUE(IsDark(frame));
}

TEST(CirclingTimeTest, StaysDoneOnceTheTimeHasGoneRound) {
  CirclingTime time{TimeOfDay{9u, 5u}, kStep};

  StepTimes(time, 60u);

  EXPECT_TRUE(time.IsDone());
}

// The time lies in the animation itself: a copy draws its own, even once
// the original shows another.
TEST(CirclingTimeTest, DrawsItsOwnTimeAfterACopy) {
  CirclingTime time{TimeOfDay{9u, 5u}, kStep};
  StepTimes(time, 4u);
  CirclingTime const copy{time};
  time = CirclingTime{TimeOfDay{24u, 0u}, kStep};
  StepTimes(time, 4u);
  Frame frame;

  copy.Draw(frame);

  EXPECT_EQ(ReadAlongY(frame, kFront), kZeroComesIn);
}

TEST(CirclingTimeTest, StepsInTheTimeItIsGiven) {
  CirclingTime const time{TimeOfDay{9u, 5u}, kStep};

  EXPECT_EQ(time.GetMillisecondsPerStep(), kStep);
}

// A sketch plays it in a Player on a cube: the Player refuses, when
// compiling, a type that breaks the contract of Animation.h.
class CirclingTimeOnTheCubeTest : public ::testing::Test {
 protected:
  void TearDown() override {
    mock_pins = MockPins{};
    ResetMockSpi();
  }
};

TEST_F(CirclingTimeOnTheCubeTest, PlaysInAPlayer) {
  LedCube<11, 13, 10> cube;
  cube.Begin();
  ASSERT_EQ(cube.Start(), utl::Status::Ok());
  Player<CirclingTime> player;
  player.Start<CirclingTime>(TimeOfDay{9u, 5u}, kStep);

  EXPECT_EQ(player.Update(cube, 400u), utl::Status::Ok());

  EXPECT_TRUE(cube.next_frame_ready());
}

}  // namespace
}  // namespace ledcube
