// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/LorenzAttractor.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "ledcube/graphics/point.h"
#include "test/support/fixtures/unit/ledcube/effect/LorenzAttractorFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that LorenzAttractor has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST(LorenzAttractorTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<LorenzAttractor>::value,
                "LorenzAttractor is an animation a Player can play");
}

/*!
 * Test that a step follows the equations, by a 64th: at 1, 2 and 20, x grows by
 * 10 * (2 - 1), y by 1 * (28 - 20) - 2 and z by 1 * 2 - 8/3 * 20.
 */
TEST(LorenzAttractorTest, FollowsTheEquations) {
  internal::LorenzState const flowed{
      internal::Flowed(internal::LorenzState{1024, 2048, 20480})};

  EXPECT_EQ(flowed.x, 1024 + 160);
  EXPECT_EQ(flowed.y, 2048 + 96);
  EXPECT_EQ(flowed.z, 20480 - 821);
}

/*!
 * Test that x runs from left to right, z upward and y in depth, and that what
 * lies beyond the cube is shown at its wall.
 */
TEST(LorenzAttractorTest, ShowsAStateInTheCube) {
  internal::LorenzState const middle{0, 0, 26 * 1024};
  internal::LorenzState const low{-30 * 1024, -40 * 1024, 0};
  internal::LorenzState const high{30 * 1024, 40 * 1024, 60 * 1024};

  EXPECT_EQ(internal::PointOf(internal::ToVoxel(middle)),
            (internal::Point{{4u, 4u, 4u}}));
  EXPECT_EQ(internal::PointOf(internal::ToVoxel(low)),
            (internal::Point{{0u, 0u, 0u}}));
  EXPECT_EQ(internal::PointOf(internal::ToVoxel(high)),
            (internal::Point{{7u, 7u, 7u}}));
}

/*!
 * Test that a new one is dark, and the first step lights the point alone.
 */
TEST(LorenzAttractorTest, StartsWithThePoint) {
  LorenzAttractor effect;
  Frame before;
  Frame first;

  effect.Draw(before);
  effect.Step();
  effect.Draw(first);

  EXPECT_EQ(CountLit(before), 0u);
  EXPECT_EQ(CountLit(first), 1u);
}

/*!
 * Test that the trail is 48 points long and no longer: what is lit after 600
 * steps is what the point passed at the last 48.
 */
TEST(LorenzAttractorTest, DrawsTheTrailOfItsLastPoints) {
  LorenzAttractor effect;
  Frame frame;

  StepBy(effect, 600u);
  effect.Draw(frame);

  EXPECT_EQ(CountDiffering(frame, PointsOfTheLast(48u, 600u)), 0u);
  EXPECT_GE(CountLit(frame), 15u);
}

/*!
 * Test that over 200000 steps, 100 minutes, it never comes to rest in one wing:
 * it changes the side at least once in any 2000 steps, and stays within 32
 * units along x and y and 64 along z, where its products fit into 32 bits.
 */
TEST(LorenzAttractorTest, ChangesTheWingAgainAndAgain) {
  LorenzRun const run{RunOf(200000u)};

  EXPECT_LE(run.longest_in_a_wing, 2000u);
  EXPECT_LE(run.farthest_aside, 32 * 1024);
  EXPECT_LE(run.highest, 64 * 1024);
  EXPECT_GE(run.lowest, 0);
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST(LorenzAttractorTest, IsNeverDone) {
  LorenzAttractor effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 20 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST(LorenzAttractorTest, DarkensWhatTheFrameHeld) {
  LorenzAttractor effect;
  StepBy(effect, 20u);
  Frame dark;
  Frame lit;
  lit.SetVoxels();

  effect.Draw(dark);
  effect.Draw(lit);

  EXPECT_NE(CountLit(dark), 0u);
  EXPECT_EQ(CountDiffering(dark, lit), 0u);
}

/*!
 * Test that a step takes 30 ms where it is made with no time of its own.
 */
TEST(LorenzAttractorTest, StepsEach30Milliseconds) {
  LorenzAttractor const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 30u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST(LorenzAttractorTest, StepsEachTimeItIsMadeWith) {
  LorenzAttractor const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
