// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/OrbitingBalls.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/OrbitingBallsFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that OrbitingBalls has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST(OrbitingBallsTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<OrbitingBalls>::value,
                "OrbitingBalls is an animation a Player can play");
}

/*!
 * Test that it starts with the first ball on the right at the middle height,
 * the second a third of the circle on, up at the top, and the third two thirds
 * on, down at the bottom, as computed apart from the library.
 */
TEST(OrbitingBallsTest, StartsWithABallAtEachThirdOfTheCircle) {
  OrbitingBalls const effect;
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(CountLit(frame), 24u);
  EXPECT_EQ(frame.GetVoxelsX(3u, 3u), 0xC0u);
  EXPECT_EQ(frame.GetVoxelsX(6u, 6u), 0x0Cu);
  EXPECT_EQ(frame.GetVoxelsX(0u, 0u), 0x06u);
}

/*!
 * Test that after a quarter of a circle, 16 steps, the first ball has come to
 * the side at y 7, near the top, as the circle's highest side has turned by a
 * sixteenth of a turn meanwhile.
 */
TEST(OrbitingBallsTest, CirclesAsItsTiltTurns) {
  OrbitingBalls effect;
  Frame frame;

  StepBy(effect, 16u);
  effect.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsX(6u, 6u), 0x18u);
  EXPECT_EQ(frame.GetVoxelsX(7u, 7u), 0x18u);
}

/*!
 * Test that the balls never run through one another: over a whole round of 256
 * steps all of their 24 voxels are lit at each.
 */
TEST(OrbitingBallsTest, KeepsItsBallsApart) {
  OrbitingBalls effect;

  EXPECT_EQ(FewestLitOver(effect, 256u), 24u);
}

/*!
 * Test that 5 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST(OrbitingBallsTest, DarkensWhatTheFrameHeld) {
  OrbitingBalls effect;
  StepBy(effect, 5u);
  Frame dark;
  Frame lit;
  lit.SetVoxels();

  effect.Draw(dark);
  effect.Draw(lit);

  EXPECT_NE(CountLit(dark), 0u);
  EXPECT_EQ(CountDiffering(dark, lit), 0u);
}

/*!
 * Test that it, which runs on and on, is never done: its end is the Playlist's
 * seconds.
 */
TEST(OrbitingBallsTest, IsNeverDone) {
  static_assert(!OrbitingBalls::IsDone(), "it runs on");
  EXPECT_FALSE(OrbitingBalls::IsDone());
}

/*!
 * Test that a step takes 30 ms where it is made with no time of its own.
 */
TEST(OrbitingBallsTest, StepsEach30Milliseconds) {
  OrbitingBalls const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 30u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST(OrbitingBallsTest, StepsEachTimeItIsMadeWith) {
  OrbitingBalls const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
