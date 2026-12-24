// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/LissajousTrail.h"

#include <gtest/gtest.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that LissajousTrail has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST(LissajousTrailTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<LissajousTrail>::kValue,
                "LissajousTrail is an animation a Player can play");
}

/*!
 * Test that its point starts at 4, 4, 4, and that its trail is at most 23
 * voxels more.
 */
TEST(LissajousTrailTest, StartsInTheMiddleOfItsSwings) {
  LissajousTrail const effect;
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(frame.GetVoxel(4u, 4u, 4u), 1u);
  EXPECT_GT(CountLit(frame), 12u);
  EXPECT_LE(CountLit(frame), 24u);
}

/*!
 * Test that its point is lit yet 23 steps on, and that the round of 128 steps
 * brings it back to where it started.
 */
TEST(LissajousTrailTest, DrawsItsTrailBehindThePoint) {
  LissajousTrail effect;
  Frame start;
  Frame trail;
  Frame round;

  effect.Draw(start);
  StepBy(effect, 23u);
  effect.Draw(trail);
  StepBy(effect, 105u);
  effect.Draw(round);

  EXPECT_EQ(trail.GetVoxel(4u, 4u, 4u), 1u);
  EXPECT_EQ(CountDiffering(start, round), 0u);
}

/*!
 * Test that it, which runs on and on, is never done: its end is the Playlist's
 * seconds.
 */
TEST(LissajousTrailTest, IsNeverDone) {
  static_assert(!LissajousTrail::IsDone(), "it runs on");
  EXPECT_FALSE(LissajousTrail::IsDone());
}

/*!
 * Test that 5 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST(LissajousTrailTest, DarkensTheFrameFirst) {
  LissajousTrail effect;
  StepBy(effect, 5u);
  Frame dark;
  Frame lit;
  lit.SetVoxels();

  effect.Draw(dark);
  effect.Draw(lit);

  EXPECT_EQ(CountDiffering(dark, lit), 0u);
}

/*!
 * Test that a step takes 40 ms where it is made with no time of its own.
 */
TEST(LissajousTrailTest, StepsEach40Milliseconds) {
  LissajousTrail const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 40u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST(LissajousTrailTest, StepsEachTimeItIsMadeWith) {
  LissajousTrail const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
