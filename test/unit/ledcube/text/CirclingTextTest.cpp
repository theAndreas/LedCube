// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/text/CirclingText.h"

#include <Utl.h>
#include <gtest/gtest.h>
#include <utl/status.h>

#include "Arduino.h"
#include "ledcube/Frame.h"
#include "ledcube/LedCube.h"
#include "ledcube/animation/Player.h"
#include "test/support/fixtures/unit/ledcube/text/CirclingTextFixture.h"
#include "test/support/ring_rows.h"

namespace ledcube {
namespace {

// Tests a lit frame drawn before the first step, when no column has come in:
// it comes out dark.
TEST(CirclingTextTest, ShowsNothingAtTheStart) {
  CirclingText const text{F("A"), kStep};
  Frame frame;
  frame.SetVoxels();

  text.Draw(frame);

  EXPECT_TRUE(IsDark(frame));
}

// Tests the first step, which brings the first column of 'A' in at the
// front's y = 7, the ring's index 0.
TEST(CirclingTextTest, BringsInTheFirstColumnAtTheRightOfTheFront) {
  CirclingText text{F("A"), kStep};
  Frame frame;
  StepTimes(text, 1u);

  text.Draw(frame);

  EXPECT_EQ(ReadAlongY(frame, kFront),
            (Row{{0u, 0u, 0u, 0u, 0u, 0u, 0u, kAOuter}}));
}

// Tests 4 steps, after which 'A' lies whole at the front's y = 4 to 7, its
// first column leftmost.
TEST(CirclingTextTest, RunsAcrossTheFrontToTheLeft) {
  CirclingText text{F("A"), kStep};
  Frame frame;
  StepTimes(text, 4u);

  text.Draw(frame);

  EXPECT_EQ(ReadAlongY(frame, kFront),
            (Row{{0u, 0u, 0u, 0u, kAOuter, kAInner, kAInner, kAOuter}}));
}

// Tests 10 steps, after which the columns of 'A' lie at the track's 9 to 6:
// two on the left side, two on the front, the corner shared.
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

// Tests 12 steps, after which 'A' has turned the corner whole and lies on the
// left side at x = 1 to 4.
TEST(CirclingTextTest, RunsAcrossTheLeftToTheBack) {
  CirclingText text{F("A"), kStep};
  Frame frame;
  StepTimes(text, 12u);

  text.Draw(frame);

  EXPECT_EQ(ReadAlongX(frame, kLeft),
            (Row{{0u, kAOuter, kAInner, kAInner, kAOuter, 0u, 0u, 0u}}));
}

// Tests 19 steps, after which 'A' lies whole on the back at y = 1 to 4.
TEST(CirclingTextTest, RunsAcrossTheBackToTheRight) {
  CirclingText text{F("A"), kStep};
  Frame frame;
  StepTimes(text, 19u);

  text.Draw(frame);

  EXPECT_EQ(ReadAlongY(frame, kBack),
            (Row{{0u, kAOuter, kAInner, kAInner, kAOuter, 0u, 0u, 0u}}));
}

// Tests 26 steps, after which 'A' lies whole on the right side at x = 3 to
// 6.
TEST(CirclingTextTest, RunsAcrossTheRightToTheFront) {
  CirclingText text{F("A"), kStep};
  Frame frame;
  StepTimes(text, 26u);

  text.Draw(frame);

  EXPECT_EQ(ReadAlongX(frame, kRight),
            (Row{{0u, 0u, 0u, kAOuter, kAInner, kAInner, kAOuter, 0u}}));
}

/*
 * Tests 31 steps: the ring is 28 columns, so the last lit column of 'A' lies
 * at its 27, beside the corner where the text came in, and the front is
 * dark.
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

// Tests a lit frame drawn after 4 steps: the inside of the ring goes dark,
// and so does the left side, which the text has not reached.
TEST(CirclingTextTest, LeavesTheInsideOfTheRingDark) {
  CirclingText text{F("A"), kStep};
  Frame frame;
  frame.SetVoxels();
  StepTimes(text, 4u);

  text.Draw(frame);

  EXPECT_TRUE(IsDarkInside(frame));
  EXPECT_EQ(ReadAlongX(frame, kLeft), (Row{{0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u}}));
}

/*
 * Tests "AAAAAA", 30 columns and so more than the ring's 28: after 30 steps
 * its first 'A' leaves beside the corner while its last comes in at the
 * front.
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

// Tests 32 steps, one short of the 33 that "A" takes to go round: its 5
// columns and the ring's 28.
TEST(CirclingTextTest, IsNotDoneWhileTheTextRuns) {
  CirclingText text{F("A"), kStep};

  StepTimes(text, 32u);

  EXPECT_FALSE(text.IsDone());
}

// Tests the 33rd step, after which "A" has gone round, its 5 columns and the
// ring's 28, and a lit frame is drawn dark.
TEST(CirclingTextTest, IsDoneOnceTheTextHasGoneRound) {
  CirclingText text{F("A"), kStep};
  Frame frame;
  frame.SetVoxels();
  StepTimes(text, 33u);

  text.Draw(frame);

  EXPECT_TRUE(text.IsDone());
  EXPECT_TRUE(IsDark(frame));
}

// Tests 7 steps past the 33 that end it, in which it neither starts again
// nor lights a voxel.
TEST(CirclingTextTest, StaysDoneAndDarkOnceTheTextHasGoneRound) {
  CirclingText text{F("A"), kStep};
  Frame frame;
  StepTimes(text, 40u);

  text.Draw(frame);

  EXPECT_TRUE(text.IsDone());
  EXPECT_TRUE(IsDark(frame));
}

// Tests an empty text, of no column, which still takes the ring's 28 steps
// to go round: 27 are one short.
TEST(CirclingTextTest, IsNotDoneWhileAnEmptyTextGoesRound) {
  CirclingText text{F(""), kStep};

  StepTimes(text, 27u);

  EXPECT_FALSE(text.IsDone());
}

// Tests an empty text after the ring's 28 steps, the fewest a text takes.
TEST(CirclingTextTest, IsDoneOnceAnEmptyTextHasGoneRound) {
  CirclingText text{F(""), kStep};

  StepTimes(text, 28u);

  EXPECT_TRUE(text.IsDone());
}

// Tests the time of a step, which the Player waits, handed back as given.
TEST(CirclingTextTest, StepsInTheTimeItIsGiven) {
  CirclingText const text{F("A"), kStep};

  EXPECT_EQ(text.GetMillisecondsPerStep(), kStep);
}

// Tests the text as a sketch plays it, in a Player on a cube: the Player
// refuses, when compiling, a type that breaks the contract of Animation.h.
TEST_F(CirclingTextOnTheCubeTest, PlaysInAPlayer) {
  LedCube<11, 13, 10> cube;
  cube.Begin();
  ASSERT_EQ(cube.Start(), utl::Status::Ok());
  Player<CirclingText> player;
  player.Start<CirclingText>(F("Hi"), kStep);

  EXPECT_EQ(player.Update(cube, 400u), utl::Status::Ok());

  EXPECT_TRUE(cube.next_frame_ready());
}

}  // namespace
}  // namespace ledcube
