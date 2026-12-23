// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/text/CirclingText.h"

#include <gtest/gtest.h>
#include <utl/string_view.h>

#include "Arduino.h"
#include "ledcube/Frame.h"
#include "test/support/fixtures/unit/ledcube/text/CirclingTextFixture.h"
#include "test/support/ring_rows.h"

namespace ledcube {
namespace {

/*!
 * Test that a lit frame drawn before the first step, when no column has come
 * in, comes out dark.
 */
TEST(CirclingTextTest, ShowsNothingAtTheStart) {
  CirclingText const text{F("A"), kStep};
  Frame frame;
  frame.SetVoxels();

  text.Draw(frame);

  EXPECT_TRUE(IsDark(frame));
}

/*!
 * Test that the first step brings the first column of 'A' in at the front's
 * y = 7, the ring's index 0.
 */
TEST(CirclingTextTest, BringsInTheFirstColumnAtTheRightOfTheFront) {
  CirclingText text{F("A"), kStep};
  Frame frame;
  StepTimes(text, 1u);

  text.Draw(frame);

  EXPECT_EQ(ReadAlongY(frame, kFront),
            (Row{{0u, 0u, 0u, 0u, 0u, 0u, 0u, kAOuter}}));
}

/*!
 * Test that after 4 steps 'A' lies whole at the front's y = 4 to 7, its first
 * column leftmost.
 */
TEST(CirclingTextTest, RunsAcrossTheFrontToTheLeft) {
  CirclingText text{F("A"), kStep};
  Frame frame;
  StepTimes(text, 4u);

  text.Draw(frame);

  EXPECT_EQ(ReadAlongY(frame, kFront),
            (Row{{0u, 0u, 0u, 0u, kAOuter, kAInner, kAInner, kAOuter}}));
}

/*!
 * Test that after 10 steps the columns of 'A' lie at the track's 9 to 6: two
 * on the left side, two on the front, the corner shared.
 */
TEST(CirclingTextTest, TurnsTheCornerFromTheFrontOntoTheLeft) {
  CirclingText text{F("A"), kStep};
  Frame frame;
  StepTimes(text, 10u);

  text.Draw(frame);

  EXPECT_EQ(ReadAlongY(frame, kFront),
            (Row{{kAInner, kAOuter, 0u, 0u, 0u, 0u, 0u, 0u}}));
  EXPECT_EQ(ReadAlongX(frame, kLeft),
            (Row{{kAInner, kAInner, kAOuter, 0u, 0u, 0u, 0u, 0u}}));
}

/*!
 * Test that after 12 steps 'A' has turned the corner whole and lies on the
 * left side at x = 1 to 4.
 */
TEST(CirclingTextTest, RunsAcrossTheLeftToTheBack) {
  CirclingText text{F("A"), kStep};
  Frame frame;
  StepTimes(text, 12u);

  text.Draw(frame);

  EXPECT_EQ(ReadAlongX(frame, kLeft),
            (Row{{0u, kAOuter, kAInner, kAInner, kAOuter, 0u, 0u, 0u}}));
}

/*!
 * Test that after 19 steps 'A' lies whole on the back at y = 1 to 4.
 */
TEST(CirclingTextTest, RunsAcrossTheBackToTheRight) {
  CirclingText text{F("A"), kStep};
  Frame frame;
  StepTimes(text, 19u);

  text.Draw(frame);

  EXPECT_EQ(ReadAlongY(frame, kBack),
            (Row{{0u, kAOuter, kAInner, kAInner, kAOuter, 0u, 0u, 0u}}));
}

/*!
 * Test that a text in RAM circles as one in flash: after 19 steps 'A' runs
 * across the back.
 */
TEST(CirclingTextTest, CirclesATextInRam) {
  RamCirclingText text{utl::string_view{"A"}, kStep};
  Frame frame;
  StepTimes(text, 19u);

  text.Draw(frame);

  EXPECT_EQ(ReadAlongY(frame, kBack),
            (Row{{0u, kAOuter, kAInner, kAInner, kAOuter, 0u, 0u, 0u}}));
}

/*!
 * Test that after 26 steps 'A' lies whole on the right side at x = 3 to 6.
 */
TEST(CirclingTextTest, RunsAcrossTheRightToTheFront) {
  CirclingText text{F("A"), kStep};
  Frame frame;
  StepTimes(text, 26u);

  text.Draw(frame);

  EXPECT_EQ(ReadAlongX(frame, kRight),
            (Row{{0u, 0u, 0u, kAOuter, kAInner, kAInner, kAOuter, 0u}}));
}

/*!
 * Test that after 31 steps the last lit column of 'A' lies at the ring's 27,
 * beside the corner where the text came in, as the ring is 28 columns.
 *
 * - The right side shows that column at x = 1.
 * - The front is dark.
 */
TEST(CirclingTextTest, LeavesWhereItCameIn) {
  CirclingText text{F("A"), kStep};
  Frame frame;
  StepTimes(text, 31u);

  text.Draw(frame);

  EXPECT_EQ(ReadAlongX(frame, kRight),
            (Row{{0u, kAOuter, 0u, 0u, 0u, 0u, 0u, 0u}}));
  EXPECT_EQ(ReadAlongY(frame, kFront), (Row{{0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u}}));
}

/*!
 * Test that a lit frame drawn after 4 steps goes dark inside the ring, and on
 * the left side, which the text has not reached.
 */
TEST(CirclingTextTest, LeavesTheInsideOfTheRingDark) {
  CirclingText text{F("A"), kStep};
  Frame frame;
  frame.SetVoxels();
  StepTimes(text, 4u);

  text.Draw(frame);

  EXPECT_TRUE(IsDarkInside(frame));
  EXPECT_EQ(ReadAlongX(frame, kLeft), (Row{{0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u}}));
}

/*!
 * Test that "AAAAAA", 30 columns and so more than the ring's 28, brings its
 * last 'A' in at the front while its first leaves beside the corner.
 *
 * - After 30 steps, the right side shows the first 'A' leaving.
 * - The front shows the last 'A' coming in.
 */
TEST(CirclingTextTest, BringsInTheEndOfALongTextWhileItsStartLeaves) {
  CirclingText text{F("AAAAAA"), kStep};
  Frame frame;
  StepTimes(text, 30u);

  text.Draw(frame);

  EXPECT_EQ(
      ReadAlongX(frame, kRight),
      (Row{{0u, kAInner, kAOuter, 0u, kAOuter, kAInner, kAInner, kAOuter}}));
  EXPECT_EQ(
      ReadAlongY(frame, kFront),
      (Row{{kAInner, kAOuter, 0u, kAOuter, kAInner, kAInner, kAOuter, 0u}}));
}

/*!
 * Test that after 32 steps, one short of the 33 that "A" takes to go round,
 * its 5 columns and the ring's 28, the text is not done.
 */
TEST(CirclingTextTest, IsNotDoneWhileTheTextRuns) {
  CirclingText text{F("A"), kStep};

  StepTimes(text, 32u);

  EXPECT_FALSE(text.IsDone());
}

/*!
 * Test that after the 33rd step "A" has gone round, its 5 columns and the
 * ring's 28, and a lit frame is drawn dark.
 */
TEST(CirclingTextTest, IsDoneOnceTheTextHasGoneRound) {
  CirclingText text{F("A"), kStep};
  Frame frame;
  frame.SetVoxels();
  StepTimes(text, 33u);

  text.Draw(frame);

  EXPECT_TRUE(text.IsDone());
  EXPECT_TRUE(IsDark(frame));
}

/*!
 * Test that 7 steps past the 33 that end it, the text neither starts again
 * nor lights a voxel.
 */
TEST(CirclingTextTest, StaysDoneAndDarkOnceTheTextHasGoneRound) {
  CirclingText text{F("A"), kStep};
  Frame frame;
  StepTimes(text, 40u);

  text.Draw(frame);

  EXPECT_TRUE(text.IsDone());
  EXPECT_TRUE(IsDark(frame));
}

/*!
 * Test that an empty text, of no column, still takes the ring's 28 steps to
 * go round: after 27 it is not done.
 */
TEST(CirclingTextTest, IsNotDoneWhileAnEmptyTextGoesRound) {
  CirclingText text{F(""), kStep};

  StepTimes(text, 27u);

  EXPECT_FALSE(text.IsDone());
}

/*!
 * Test that an empty text is done after the ring's 28 steps, the fewest a
 * text takes.
 */
TEST(CirclingTextTest, IsDoneOnceAnEmptyTextHasGoneRound) {
  CirclingText text{F(""), kStep};

  StepTimes(text, 28u);

  EXPECT_TRUE(text.IsDone());
}

/*!
 * Test that the time of a step, which the Player waits, is handed back as
 * given.
 */
TEST(CirclingTextTest, StepsInTheTimeItIsGiven) {
  CirclingText const text{F("A"), kStep};

  EXPECT_EQ(text.GetMillisecondsPerStep(), kStep);
}

}  // namespace
}  // namespace ledcube
