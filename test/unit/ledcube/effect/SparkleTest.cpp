// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Sparkle.h"

#include <gtest/gtest.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "ledcube/effect/random.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that Sparkle has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST(SparkleTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Sparkle>::kValue,
                "Sparkle is an animation a Player can play");
}

/*!
 * Test that it is dark until the first step draws its voxels.
 */
TEST(SparkleTest, IsDarkBeforeAStep) {
  Sparkle const effect;
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(CountLit(frame), 0u);
}

/*!
 * Test that it lights 2 voxels after a step and 20 after 19, then fewer, and a
 * single one at its end.
 */
TEST(SparkleTest, FlashesOneMoreEachStepUpToTwenty) {
  SeedEffects(1u);
  Sparkle effect;
  Frame second;
  Frame most;
  Frame fewer;
  Frame end;

  effect.Step();
  effect.Draw(second);
  StepBy(effect, 18u);
  effect.Draw(most);
  effect.Step();
  effect.Draw(fewer);
  StepBy(effect, 18u);
  effect.Draw(end);

  EXPECT_EQ(CountLit(second), 2u);
  EXPECT_EQ(CountLit(most), 20u);
  EXPECT_EQ(CountLit(fewer), 19u);
  EXPECT_EQ(CountLit(end), 1u);
}

/*!
 * Test that seeded with 1 the voxels of two steps differ.
 */
TEST(SparkleTest, LightsOtherVoxelsEachStep) {
  SeedEffects(1u);
  Sparkle effect;
  StepBy(effect, 10u);
  Frame before;
  Frame after;

  effect.Draw(before);
  effect.Step();
  effect.Draw(after);

  EXPECT_GT(CountDiffering(before, after), 11u);
}

/*!
 * Test that it is done after 38 steps and not a step before, and stays as it
 * is then.
 */
TEST(SparkleTest, IsDoneAfter38Steps) {
  Sparkle effect;
  StepBy(effect, 37u);
  bool const done_before{effect.IsDone()};
  Frame end;
  Frame later;

  effect.Step();
  bool const done{effect.IsDone()};
  effect.Draw(end);
  StepBy(effect, 3u);
  effect.Draw(later);

  EXPECT_FALSE(done_before);
  EXPECT_TRUE(done);
  EXPECT_TRUE(effect.IsDone());
  EXPECT_EQ(CountDiffering(end, later), 0u);
}

/*!
 * Test that 5 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST(SparkleTest, DarkensTheFrameFirst) {
  Sparkle effect;
  StepBy(effect, 5u);
  Frame dark;
  Frame lit;
  lit.SetVoxels();

  effect.Draw(dark);
  effect.Draw(lit);

  EXPECT_EQ(CountDiffering(dark, lit), 0u);
}

/*!
 * Test that a step takes 80 ms where it is made with no time of its own.
 */
TEST(SparkleTest, StepsEach80Milliseconds) {
  Sparkle const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 80u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST(SparkleTest, StepsEachTimeItIsMadeWith) {
  Sparkle const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
