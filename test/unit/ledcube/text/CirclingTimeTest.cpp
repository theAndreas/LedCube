// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/text/CirclingTime.h"

#include <gtest/gtest.h>

#include "ledcube/Frame.h"
#include "ledcube/text/TimeOfDay.h"
#include "test/support/fixtures/unit/ledcube/text/CirclingTimeFixture.h"
#include "test/support/ring_rows.h"

namespace ledcube {
namespace {

/*!
 * Test that a lit frame drawn before the first step, when no column has come
 * in, comes out dark.
 */
TEST(CirclingTimeTest, ShowsNothingAtTheStart) {
  CirclingTime const time{TimeOfDay{9u, 5u}, kStep};
  Frame frame;
  frame.SetVoxels();

  time.Draw(frame);

  EXPECT_TRUE(IsDark(frame));
}

/*!
 * Test that 9 o'clock is written with a '0' before the 9, which after 4 steps
 * lies whole at the front.
 */
TEST(CirclingTimeTest, BringsInTheHoursWithALeadingZero) {
  CirclingTime time{TimeOfDay{9u, 5u}, kStep};
  Frame frame;
  StepTimes(time, 4u);

  time.Draw(frame);

  EXPECT_EQ(ReadAlongY(frame, kFront), kZeroComesIn);
}

/*!
 * Test that after 13 steps the front shows the columns 5 to 12: '9', its dark
 * column, and ':' with its blank column and its dark one.
 */
TEST(CirclingTimeTest, PutsAColonAfterTheHours) {
  CirclingTime time{TimeOfDay{9u, 5u}, kStep};
  Frame frame;
  StepTimes(time, 13u);

  time.Draw(frame);

  EXPECT_EQ(ReadAlongY(frame, kFront),
            (Row{{0x60u, 0x92u, 0x92u, 0x7Cu, 0u, 0x0Au, 0u, 0u}}));
}

/*!
 * Test that 5 minutes are written with a leading '0': after 23 steps the
 * front shows the columns 15 to 22, the end of the minutes' '0', its dark
 * column, '5' and its dark column.
 */
TEST(CirclingTimeTest, WritesTheMinutesWithALeadingZero) {
  CirclingTime time{TimeOfDay{9u, 5u}, kStep};
  Frame frame;
  StepTimes(time, 23u);

  time.Draw(frame);

  EXPECT_EQ(ReadAlongY(frame, kFront),
            (Row{{0x82u, 0x7Cu, 0u, 0xE4u, 0xA2u, 0xA2u, 0x9Cu, 0u}}));
}

/*!
 * Test that midnight after 9 steps shows the columns 1 to 8 at the front: the
 * end of the first '0', its dark column and the second '0'.
 */
TEST(CirclingTimeTest, WritesTheHoursOfMidnightAsTwoZeros) {
  CirclingTime time{TimeOfDay{0u, 0u}, kStep};
  Frame frame;
  StepTimes(time, 9u);

  time.Draw(frame);

  EXPECT_EQ(ReadAlongY(frame, kFront),
            (Row{{0x82u, 0x82u, 0x7Cu, 0u, 0x7Cu, 0x82u, 0x82u, 0x7Cu}}));
}

/*!
 * Test that 23:59 after 23 steps shows the columns 15 to 22 at the front: the
 * end of '5', its dark column, '9' and its dark one.
 */
TEST(CirclingTimeTest, WritesTheLastMinuteOfTheDay) {
  CirclingTime time{TimeOfDay{23u, 59u}, kStep};
  Frame frame;
  StepTimes(time, 23u);

  time.Draw(frame);

  EXPECT_EQ(ReadAlongY(frame, kFront),
            (Row{{0xA2u, 0x9Cu, 0u, 0x60u, 0x92u, 0x92u, 0x7Cu, 0u}}));
}

/*!
 * Test that 23:59 after 9 steps shows the columns 1 to 8 at the front: the end
 * of '2', its dark column and '3'.
 */
TEST(CirclingTimeTest, WritesTheLastHourOfTheDay) {
  CirclingTime time{TimeOfDay{23u, 59u}, kStep};
  Frame frame;
  StepTimes(time, 9u);

  time.Draw(frame);

  EXPECT_EQ(ReadAlongY(frame, kFront),
            (Row{{0x8Au, 0x92u, 0x62u, 0u, 0x44u, 0x82u, 0x92u, 0x6Cu}}));
}

/*!
 * Test that the hour 24, the first beyond the day, runs as "--:--": after 4
 * steps the first '-' lies whole at the front.
 */
TEST(CirclingTimeTest, ShowsDashesForAnHourBeyondTheDay) {
  CirclingTime time{TimeOfDay{24u, 0u}, kStep};
  Frame frame;
  StepTimes(time, 4u);

  time.Draw(frame);

  EXPECT_EQ(ReadAlongY(frame, kFront), kDashComesIn);
}

/*!
 * Test that the minute 60, the first beyond the hour, makes the whole time
 * "--:--", its valid hours too.
 */
TEST(CirclingTimeTest, ShowsDashesForAMinuteBeyondTheHour) {
  CirclingTime time{TimeOfDay{0u, 60u}, kStep};
  Frame frame;
  StepTimes(time, 4u);

  time.Draw(frame);

  EXPECT_EQ(ReadAlongY(frame, kFront), kDashComesIn);
}

/*!
 * Test that a time beyond the day after 13 steps shows the columns 5 to 12 at
 * the front: the second '-', its dark column, and ':' with its blank column
 * and its dark one.
 */
TEST(CirclingTimeTest, ShowsDashesAroundTheColonForATimeBeyondTheDay) {
  CirclingTime time{TimeOfDay{0u, 60u}, kStep};
  Frame frame;
  StepTimes(time, 13u);

  time.Draw(frame);

  EXPECT_EQ(ReadAlongY(frame, kFront),
            (Row{{0x10u, 0x10u, 0x10u, 0x10u, 0u, 0x0Au, 0u, 0u}}));
}

/*!
 * Test that a time beyond the day after 23 steps shows the columns 15 to 22 at
 * the front: the end of the minutes' first '-', its dark column, the second
 * '-' and its dark one.
 */
TEST(CirclingTimeTest, ShowsDashesForTheMinutesOfATimeBeyondTheDay) {
  CirclingTime time{TimeOfDay{24u, 0u}, kStep};
  Frame frame;
  StepTimes(time, 23u);

  time.Draw(frame);

  EXPECT_EQ(ReadAlongY(frame, kFront),
            (Row{{0x10u, 0x10u, 0u, 0x10u, 0x10u, 0x10u, 0x10u, 0u}}));
}

/*!
 * Test that after 10 steps the columns of the first '0' lie at the ring's 9 to
 * 6: two on the left side, two on the front, the corner shared.
 */
TEST(CirclingTimeTest, RunsRoundTheCornerOntoTheLeft) {
  CirclingTime time{TimeOfDay{9u, 5u}, kStep};
  Frame frame;
  StepTimes(time, 10u);

  time.Draw(frame);

  EXPECT_EQ(ReadAlongX(frame, kLeft),
            (Row{{0x82u, 0x82u, 0x7Cu, 0u, 0u, 0u, 0u, 0u}}));
}

/*!
 * Test that a lit frame drawn after 13 steps goes dark inside the ring.
 */
TEST(CirclingTimeTest, LeavesTheInsideOfTheRingDark) {
  CirclingTime time{TimeOfDay{9u, 5u}, kStep};
  Frame frame;
  frame.SetVoxels();
  StepTimes(time, 13u);

  time.Draw(frame);

  EXPECT_TRUE(IsDarkInside(frame));
}

/*!
 * Test that after 50 steps, one short of the 51 that "09:05" takes to go
 * round, its 23 columns and the ring's 28, the time is not done.
 */
TEST(CirclingTimeTest, IsNotDoneWhileTheTimeRuns) {
  CirclingTime time{TimeOfDay{9u, 5u}, kStep};

  StepTimes(time, 50u);

  EXPECT_FALSE(time.IsDone());
}

/*!
 * Test that after the 51st step "09:05" has gone round, its 23 columns and the
 * ring's 28, and a lit frame is drawn dark.
 */
TEST(CirclingTimeTest, IsDoneOnceTheTimeHasGoneRound) {
  CirclingTime time{TimeOfDay{9u, 5u}, kStep};
  Frame frame;
  frame.SetVoxels();
  StepTimes(time, 51u);

  time.Draw(frame);

  EXPECT_TRUE(time.IsDone());
  EXPECT_TRUE(IsDark(frame));
}

/*!
 * Test that 9 steps past the 51 that end it, the time does not start again.
 */
TEST(CirclingTimeTest, StaysDoneOnceTheTimeHasGoneRound) {
  CirclingTime time{TimeOfDay{9u, 5u}, kStep};

  StepTimes(time, 60u);

  EXPECT_TRUE(time.IsDone());
}

/*!
 * Test that a copy draws its own time after its original is given another, as
 * the time lies in the animation itself.
 *
 * - "09:05" steps 4 times and is copied.
 * - The original is made anew as a time beyond the day and steps 4 times.
 * - The copy draws the '0' of "09:05" at the front, not a '-'.
 */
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

/*!
 * Test that the time of a step, which the Player waits, is handed back as
 * given.
 */
TEST(CirclingTimeTest, StepsInTheTimeItIsGiven) {
  CirclingTime const time{TimeOfDay{9u, 5u}, kStep};

  EXPECT_EQ(time.GetMillisecondsPerStep(), kStep);
}

}  // namespace
}  // namespace ledcube
