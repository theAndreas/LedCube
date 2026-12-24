// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Eraser.h"

#include <gtest/gtest.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "ledcube/effect/random.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that Eraser has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST(EraserTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Eraser>::kValue,
                "Eraser is an animation a Player can play");
}

/*!
 * Test that it starts with every voxel lit.
 */
TEST(EraserTest, StartsWithTheFullCube) {
  Eraser const effect;
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(CountLit(frame), 512u);
}

/*!
 * Test that seeded with 1 its first step puts out 8 voxels, 2 x 2 x 2.
 */
TEST(EraserTest, PutsOutAsManyVoxelsAsItTouches) {
  SeedEffects(1u);
  Eraser effect;
  StepBy(effect, 1u);
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(CountLit(frame), 504u);
}

/*!
 * Test that seeded with 1, at its end, it has put out voxels at each of the
 * six walls, so that it does not stop short of a wall, and has
 * left some.
 */
TEST(EraserTest, ReachesEveryWall) {
  SeedEffects(1u);
  Eraser effect;
  StepBy(effect, 400u);
  Frame frame;

  effect.Draw(frame);

  EXPECT_LT(CountLitAtX(frame, 0u), 64u);
  EXPECT_LT(CountLitAtX(frame, 7u), 64u);
  EXPECT_LT(CountLitAtY(frame, 0u), 64u);
  EXPECT_LT(CountLitAtY(frame, 7u), 64u);
  EXPECT_LT(CountLitInLayer(frame, 0u), 64u);
  EXPECT_LT(CountLitInLayer(frame, 7u), 64u);
  EXPECT_GT(CountLit(frame), 0u);
}

/*!
 * Test that it is done after 400 steps and not a step before, and stays as it
 * is then.
 */
TEST(EraserTest, IsDoneAfter400Steps) {
  Eraser effect;
  StepBy(effect, 399u);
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
TEST(EraserTest, DarkensTheFrameFirst) {
  Eraser effect;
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
TEST(EraserTest, StepsEach30Milliseconds) {
  Eraser const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 30u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST(EraserTest, StepsEachTimeItIsMadeWith) {
  Eraser const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
