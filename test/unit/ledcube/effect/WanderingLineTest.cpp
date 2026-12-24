// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/WanderingLine.h"

#include <gtest/gtest.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "ledcube/effect/random.h"
#include "test/support/fixtures/unit/ledcube/effect/WanderingLineFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that WanderingLine has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST(WanderingLineTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<WanderingLine>::kValue,
                "WanderingLine is an animation a Player can play");
}

/*!
 * Test that it starts dark.
 */
TEST(WanderingLineTest, IsDarkBeforeAStep) {
  WanderingLine const effect;
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(CountLit(frame), 0u);
}

/*!
 * Test that it grows by a voxel a step to 20, and lights no column within.
 */
TEST(WanderingLineTest, GrowsToTwentyVoxelsOnTheSides) {
  SeedEffects(1u);
  WanderingLine effect;
  Frame five;
  Frame whole;

  StepBy(effect, 5u);
  effect.Draw(five);
  StepBy(effect, 25u);
  effect.Draw(whole);

  EXPECT_EQ(CountLit(five), 5u);
  EXPECT_EQ(CountLit(whole), 20u);
  EXPECT_EQ(CountLitWithin(whole), 0u);
}

/*!
 * Test that seeded with 1, over 300 steps, each new voxel of the head lies at
 * most a voxel above or below the last, and that the head comes to both the top
 * and the bottom layer.
 */
TEST(WanderingLineTest, WandersByAVoxelAtMost) {
  SeedEffects(1u);
  WanderingLine effect;

  HeadRange const range{RangeOfTheHead(effect, 300u)};

  EXPECT_LE(range.greatest_move, 1u);
  EXPECT_EQ(range.lowest, 0u);
  EXPECT_EQ(range.highest, 7u);
}

/*!
 * Test that it, which runs on and on, is never done: its end is the Playlist's
 * seconds.
 */
TEST(WanderingLineTest, IsNeverDone) {
  static_assert(!WanderingLine::IsDone(), "it runs on");
  EXPECT_FALSE(WanderingLine::IsDone());
}

/*!
 * Test that 5 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST(WanderingLineTest, DarkensTheFrameFirst) {
  WanderingLine effect;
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
TEST(WanderingLineTest, StepsEach40Milliseconds) {
  WanderingLine const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 40u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST(WanderingLineTest, StepsEachTimeItIsMadeWith) {
  WanderingLine const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
