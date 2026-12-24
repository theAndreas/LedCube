// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/LoopingBall.h"

#include <gtest/gtest.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "ledcube/effect/random.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that LoopingBall has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST(LoopingBallTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<LoopingBall>::kValue,
                "LoopingBall is an animation a Player can play");
}

/*!
 * Test that it is dark before a step, shows its lower half in the top layer
 * after one and the whole ball after two.
 */
TEST(LoopingBallTest, ComesInAtTheTop) {
  LoopingBall effect;
  Frame before;
  Frame half;
  Frame whole;

  effect.Draw(before);
  effect.Step();
  effect.Draw(half);
  effect.Step();
  effect.Draw(whole);

  EXPECT_EQ(CountLit(before), 0u);
  EXPECT_EQ(CountLit(half), 4u);
  EXPECT_EQ(LitLayers(half), 0x80u);
  EXPECT_EQ(half.GetVoxel(3u, 3u, 7u), 1u);
  EXPECT_EQ(CountLit(whole), 8u);
  EXPECT_EQ(LitLayers(whole), 0xC0u);
}

/*!
 * Test that its upper half is left in the bottom layer after 9 steps, and that
 * it is in the top layer again a step later.
 */
TEST(LoopingBallTest, LeavesAtTheBottomAndComesBackAtTheTop) {
  SeedEffects(1u);
  LoopingBall effect;
  Frame leaving;
  Frame back;

  StepBy(effect, 9u);
  effect.Draw(leaving);
  effect.Step();
  effect.Draw(back);

  EXPECT_EQ(LitLayers(leaving), 0x01u);
  EXPECT_EQ(LitLayers(back), 0x80u);
  EXPECT_EQ(CountLit(back), 4u);
}

/*!
 * Test that seeded with 1 it comes back at two places after its first two
 * falls, 9 steps apart.
 */
TEST(LoopingBallTest, ComesBackAtAnotherPlace) {
  SeedEffects(1u);
  LoopingBall effect;
  Frame first;
  Frame second;

  StepBy(effect, 10u);
  effect.Draw(first);
  StepBy(effect, 9u);
  effect.Draw(second);

  EXPECT_EQ(LitLayers(first), 0x80u);
  EXPECT_EQ(LitLayers(second), 0x80u);
  EXPECT_GT(CountDiffering(first, second), 0u);
}

/*!
 * Test that it, which runs on and on, is never done: its end is the Playlist's
 * seconds.
 */
TEST(LoopingBallTest, IsNeverDone) {
  static_assert(!LoopingBall::IsDone(), "it runs on");
  EXPECT_FALSE(LoopingBall::IsDone());
}

/*!
 * Test that 5 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST(LoopingBallTest, DarkensTheFrameFirst) {
  LoopingBall effect;
  StepBy(effect, 5u);
  Frame dark;
  Frame lit;
  lit.SetVoxels();

  effect.Draw(dark);
  effect.Draw(lit);

  EXPECT_EQ(CountDiffering(dark, lit), 0u);
}

/*!
 * Test that a step takes 70 ms where it is made with no time of its own.
 */
TEST(LoopingBallTest, StepsEach70Milliseconds) {
  LoopingBall const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 70u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST(LoopingBallTest, StepsEachTimeItIsMadeWith) {
  LoopingBall const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
