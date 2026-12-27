// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/TwistingSurface.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that TwistingSurface has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST(TwistingSurfaceTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<TwistingSurface>::value,
                "TwistingSurface is an animation a Player can play");
}

/*!
 * Test that it starts level from the left to the right: the front line at the
 * height 4, the middle, and the fifth, a quarter of a swing ahead, at the top.
 */
TEST(TwistingSurfaceTest, StartsAsALevelWave) {
  TwistingSurface const effect;
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(CountLit(frame), 64u);
  EXPECT_EQ(frame.GetVoxelsY(0u, 4u), 0xFFu);
  EXPECT_EQ(frame.GetVoxelsY(4u, 7u), 0xFFu);
}

/*!
 * Test that after half a round, 128 steps, the ends have swung apart: the fifth
 * line runs from the bottom on the left to the top on the right.
 */
TEST(TwistingSurfaceTest, TwistsAsTheEndsSwingApart) {
  TwistingSurface effect;
  Frame frame;

  StepBy(effect, 128u);
  effect.Draw(frame);

  EXPECT_EQ(CountLit(frame), 64u);
  EXPECT_EQ(frame.GetVoxelsZ(4u, 0u), 0x01u);
  EXPECT_EQ(frame.GetVoxelsZ(4u, 3u), 0x08u);
  EXPECT_EQ(frame.GetVoxelsZ(4u, 7u), 0x80u);
}

/*!
 * Test that a round of 256 steps brings the surface back to where it started.
 */
TEST(TwistingSurfaceTest, ComesRoundAfter256Steps) {
  TwistingSurface effect;
  Frame start;
  Frame round;

  effect.Draw(start);
  StepBy(effect, 256u);
  effect.Draw(round);

  EXPECT_EQ(CountDiffering(start, round), 0u);
}

/*!
 * Test that 5 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST(TwistingSurfaceTest, DarkensWhatTheFrameHeld) {
  TwistingSurface effect;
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
TEST(TwistingSurfaceTest, IsNeverDone) {
  static_assert(!TwistingSurface::IsDone(), "it runs on");
  EXPECT_FALSE(TwistingSurface::IsDone());
}

/*!
 * Test that a step takes 40 ms where it is made with no time of its own.
 */
TEST(TwistingSurfaceTest, StepsEach40Milliseconds) {
  TwistingSurface const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 40u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST(TwistingSurfaceTest, StepsEachTimeItIsMadeWith) {
  TwistingSurface const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
