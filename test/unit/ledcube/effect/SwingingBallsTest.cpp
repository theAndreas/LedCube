// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/SwingingBalls.h"

#include <gtest/gtest.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that SwingingBalls has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST(SwingingBallsTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<SwingingBalls>::kValue,
                "SwingingBalls is an animation a Player can play");
}

/*!
 * Test that at the start the ball along x is in the middle, and those along y
 * and z a third of a swing on and two thirds, near the ends of their axes.
 */
TEST(SwingingBallsTest, StartsWithTheFirstBallInTheMiddle) {
  SwingingBalls const effect;
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(CountLit(frame), 24u);
  EXPECT_EQ(frame.GetVoxel(3u, 3u, 3u), 1u);
  EXPECT_EQ(frame.GetVoxel(3u, 7u, 3u), 1u);
  EXPECT_EQ(frame.GetVoxel(3u, 3u, 0u), 1u);
}

/*!
 * Test that after a quarter of a swing, 16 steps, the ball along x touches the
 * face at x 7, and after three quarters that at x 0.
 */
TEST(SwingingBallsTest, SwingsToTheFaces) {
  SwingingBalls effect;
  Frame right;
  Frame left;

  StepBy(effect, 16u);
  effect.Draw(right);
  StepBy(effect, 32u);
  effect.Draw(left);

  EXPECT_EQ(right.GetVoxelsX(3u, 3u) >= 0xC0u, true);
  EXPECT_EQ(left.GetVoxel(0u, 3u, 3u), 1u);
  EXPECT_EQ(left.GetVoxel(1u, 4u, 4u), 1u);
}

/*!
 * Test that it, which runs on and on, is never done: its end is the Playlist's
 * seconds.
 */
TEST(SwingingBallsTest, IsNeverDone) {
  static_assert(!SwingingBalls::IsDone(), "it runs on");
  EXPECT_FALSE(SwingingBalls::IsDone());
}

/*!
 * Test that 5 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST(SwingingBallsTest, DarkensTheFrameFirst) {
  SwingingBalls effect;
  StepBy(effect, 5u);
  Frame dark;
  Frame lit;
  lit.SetVoxels();

  effect.Draw(dark);
  effect.Draw(lit);

  EXPECT_EQ(CountDiffering(dark, lit), 0u);
}

/*!
 * Test that a step takes 30 ms where it is made with no time of its own.
 */
TEST(SwingingBallsTest, StepsEach30Milliseconds) {
  SwingingBalls const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 30u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST(SwingingBallsTest, StepsEachTimeItIsMadeWith) {
  SwingingBalls const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
