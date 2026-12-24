// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/TogglingPoint.h"

#include <gtest/gtest.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "ledcube/effect/random.h"
#include "test/support/fixtures/unit/ledcube/effect/TogglingPointFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that TogglingPoint has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST(TogglingPointTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<TogglingPoint>::kValue,
                "TogglingPoint is an animation a Player can play");
}

/*!
 * Test that it starts as the point at 3, 3, 3 alone.
 */
TEST(TogglingPointTest, StartsAsAVoxelInTheMiddle) {
  TogglingPoint const effect;
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(CountLit(frame), 1u);
  EXPECT_EQ(frame.GetVoxel(3u, 3u, 3u), 1u);
}

/*!
 * Test that seeded with 1 it lights the first voxel it comes to, a voxel from
 * where it was, and leaves it lit as it moves on.
 */
TEST(TogglingPointTest, LightsTheVoxelsItPasses) {
  SeedEffects(1u);
  TogglingPoint effect;
  Frame first;
  Frame second;

  effect.Step();
  effect.Draw(first);
  effect.Step();
  effect.Draw(second);

  EXPECT_EQ(CountLit(first), 1u);
  EXPECT_EQ(first.GetVoxel(3u, 3u, 3u), 0u);
  EXPECT_EQ(CountLit(second), 2u);
  EXPECT_EQ(CountDiffering(first, second), 1u);
}

/*!
 * Test that seeded with 1 there is a step among 200 after which fewer voxels
 * are lit than before, which a point that only lights never shows.
 */
TEST(TogglingPointTest, PutsOutAVoxelItPassesAgain) {
  SeedEffects(1u);

  EXPECT_TRUE(LightsFewerAtSomeStep(200u));
}

/*!
 * Test that it, which runs on and on, is never done: its end is the Playlist's
 * seconds.
 */
TEST(TogglingPointTest, IsNeverDone) {
  static_assert(!TogglingPoint::IsDone(), "it runs on");
  EXPECT_FALSE(TogglingPoint::IsDone());
}

/*!
 * Test that 5 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST(TogglingPointTest, DarkensTheFrameFirst) {
  TogglingPoint effect;
  StepBy(effect, 5u);
  Frame dark;
  Frame lit;
  lit.SetVoxels();

  effect.Draw(dark);
  effect.Draw(lit);

  EXPECT_EQ(CountDiffering(dark, lit), 0u);
}

/*!
 * Test that a step takes 60 ms where it is made with no time of its own.
 */
TEST(TogglingPointTest, StepsEach60Milliseconds) {
  TogglingPoint const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 60u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST(TogglingPointTest, StepsEachTimeItIsMadeWith) {
  TogglingPoint const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
