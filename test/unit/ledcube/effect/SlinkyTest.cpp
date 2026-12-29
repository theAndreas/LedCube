// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Slinky.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/SlinkyFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that Slinky has the members a Player calls, of the types Animation.h
 * names, as the compiler checks.
 */
TEST_F(SlinkyTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Slinky>::value,
                "Slinky is an animation a Player can play");
}

/*!
 * Test that the spring walks from a quarter of the cube to the next: at the
 * start it stands in that at x 0 and y 0, in the layers 3 to 5, and each 40
 * steps later in the next one, counterclockwise.
 */
TEST_F(SlinkyTest, WalksFromQuarterToQuarter) {
  EXPECT_EQ(QuarterOfTheSpring(SeenAfter<Slinky>(0u)), "x0 y0");
  EXPECT_EQ(QuarterOfTheSpring(SeenAfter<Slinky>(40u)), "x4 y0");
  EXPECT_EQ(QuarterOfTheSpring(SeenAfter<Slinky>(80u)), "x4 y4");
  EXPECT_EQ(QuarterOfTheSpring(SeenAfter<Slinky>(120u)), "x0 y4");
  EXPECT_EQ(QuarterOfTheSpring(SeenAfter<Slinky>(160u)), "x0 y0");
}

/*!
 * Test that its rings fly one after the other in an arch: 18 steps into a hop
 * one is still on the stair it leaves, one has come down to the next stair, and
 * others are higher than any was at the start, in layer 6 between the two.
 */
TEST_F(SlinkyTest, FliesInAnArch) {
  Frame const flying{SeenAfter<Slinky>(18u)};

  EXPECT_NE(flying.GetVoxel(0u, 0u, 3u), 0u);
  EXPECT_NE(flying.GetVoxel(7u, 0u, 1u), 0u);
  EXPECT_EQ(flying.GetVoxelsX(0u, 6u), 0x7Cu);
}

/*!
 * Test that the four stairs of 2 x 2 voxels wind down by 2 layers a quarter,
 * and that they rise by 2 layers within a hop, so that the stair ahead takes
 * the place of the one left.
 */
TEST_F(SlinkyTest, WindsItsStairs) {
  Frame const start{SeenAfter<Slinky>(0u)};
  Frame const halfway{SeenAfter<Slinky>(20u)};
  Frame const next{SeenAfter<Slinky>(40u)};

  EXPECT_NE(start.GetVoxel(1u, 1u, 2u), 0u);
  EXPECT_NE(start.GetVoxel(5u, 1u, 0u), 0u);
  EXPECT_NE(start.GetVoxel(5u, 5u, 6u), 0u);
  EXPECT_NE(start.GetVoxel(1u, 5u, 4u), 0u);
  EXPECT_NE(halfway.GetVoxel(1u, 5u, 5u), 0u);
  EXPECT_EQ(halfway.GetVoxel(1u, 5u, 4u), 0u);
  EXPECT_NE(next.GetVoxel(5u, 1u, 2u), 0u);
  EXPECT_NE(next.GetVoxel(1u, 5u, 6u), 0u);
}

/*!
 * Test that all six rings are drawn: 18 steps into a hop, where most of them
 * lie in layers of their own, they and the stairs light 82 voxels, 6 at least
 * more than without any one of them.
 */
TEST_F(SlinkyTest, DrawsEachOfItsRings) {
  EXPECT_EQ(CountLit(SeenAfter<Slinky>(18u)), 82u);
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST_F(SlinkyTest, IsNeverDone) {
  Slinky effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 18 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST_F(SlinkyTest, DarkensWhatTheFrameHeld) {
  Slinky effect;
  StepBy(effect, 18u);
  Frame dark;
  Frame lit;
  lit.SetVoxels();

  effect.Draw(dark);
  effect.Draw(lit);

  EXPECT_NE(CountLit(dark), 0u);
  EXPECT_EQ(CountDiffering(dark, lit), 0u);
}

/*!
 * Test that a step takes 40 ms where it is made with no time of its own.
 */
TEST_F(SlinkyTest, StepsEach40Milliseconds) {
  Slinky const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 40u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(SlinkyTest, StepsEachTimeItIsMadeWith) {
  Slinky const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
