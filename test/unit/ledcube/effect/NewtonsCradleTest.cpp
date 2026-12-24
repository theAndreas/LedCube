// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/NewtonsCradle.h"

#include <gtest/gtest.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that NewtonsCradle has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST(NewtonsCradleTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<NewtonsCradle>::kValue,
                "NewtonsCradle is an animation a Player can play");
}

/*!
 * Test that it starts with four balls in a row at y 2 to 5, and the beam above.
 */
TEST(NewtonsCradleTest, HangsAtRestAtTheStart) {
  NewtonsCradle const effect;
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsY(3u, 1u), 0x3Cu);
  EXPECT_EQ(frame.GetVoxelsY(4u, 2u), 0x3Cu);
  EXPECT_EQ(frame.GetVoxelsY(3u, 7u), 0x3Cu);
  EXPECT_EQ(CountLit(frame), 24u);
}

/*!
 * Test that after 3 steps the left ball is out at y 0, 2 voxels up, and after
 * 10 the right one at y 7, with the other three at rest.
 */
TEST(NewtonsCradleTest, SwingsTheLeftBallThenTheRight) {
  NewtonsCradle effect;
  Frame left;
  Frame right;

  StepBy(effect, 3u);
  effect.Draw(left);
  StepBy(effect, 7u);
  effect.Draw(right);

  EXPECT_EQ(left.GetVoxelsY(3u, 1u), 0x38u);
  EXPECT_EQ(left.GetVoxelsY(3u, 3u), 0x01u);
  EXPECT_EQ(left.GetVoxelsY(3u, 4u), 0x01u);
  EXPECT_EQ(right.GetVoxelsY(3u, 1u), 0x1Cu);
  EXPECT_EQ(right.GetVoxelsY(3u, 3u), 0x80u);
}

/*!
 * Test that it ends as it started.
 */
TEST(NewtonsCradleTest, EndsAtRest) {
  NewtonsCradle effect;
  StepBy(effect, 14u);
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsY(3u, 1u), 0x3Cu);
  EXPECT_EQ(CountLit(frame), 24u);
}

/*!
 * Test that it is done after 14 steps and not a step before, and stays as it
 * is then.
 */
TEST(NewtonsCradleTest, IsDoneAfter14Steps) {
  NewtonsCradle effect;
  StepBy(effect, 13u);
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
TEST(NewtonsCradleTest, DarkensTheFrameFirst) {
  NewtonsCradle effect;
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
TEST(NewtonsCradleTest, StepsEach70Milliseconds) {
  NewtonsCradle const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 70u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST(NewtonsCradleTest, StepsEachTimeItIsMadeWith) {
  NewtonsCradle const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
