// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Fireworks.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/FireworksFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that a rocket shows nothing before its launch.
 */
TEST(FireworksRocketTest, ShowsNothingBeforeItsLaunch) {
  Frame const frame{RocketAfter(Voxel{3u, 4u, 4u}, 0u)};

  EXPECT_EQ(CountLit(frame), 0u);
}

/*!
 * Test that a rocket starts at the bottom, below its burst, with no tail, and
 * stays there for a second step.
 */
TEST(FireworksRocketTest, StartsAtTheBottom) {
  Frame const first{RocketAfter(Voxel{3u, 4u, 4u}, 1u)};
  Frame const second{RocketAfter(Voxel{3u, 4u, 4u}, 2u)};

  EXPECT_EQ(first.GetVoxelsZ(3u, 4u), 0x01u);
  EXPECT_EQ(CountLit(first), 1u);
  EXPECT_EQ(CountDiffering(first, second), 0u);
}

/*!
 * Test that a rocket rises a layer each 2 steps with a voxel of its tail below:
 * at layer 1 after 3 steps, and at layer 3, the last below its burst, after 8.
 */
TEST(FireworksRocketTest, RisesWithItsTail) {
  Frame const rising{RocketAfter(Voxel{3u, 4u, 4u}, 3u)};
  Frame const highest{RocketAfter(Voxel{3u, 4u, 4u}, 8u)};

  EXPECT_EQ(rising.GetVoxelsZ(3u, 4u), 0x03u);
  EXPECT_EQ(CountLit(rising), 2u);
  EXPECT_EQ(highest.GetVoxelsZ(3u, 4u), 0x0Cu);
  EXPECT_EQ(CountLit(highest), 2u);
}

/*!
 * Test that a rocket bursts in the voxel it is made for, the step after it
 * reached the layer below: a rocket of layer 4 at step 9, one of 5 at 11.
 */
TEST(FireworksRocketTest, BurstsInItsLayer) {
  Frame const low{RocketAfter(Voxel{3u, 4u, 4u}, 9u)};
  Frame const high{RocketAfter(Voxel{2u, 5u, 5u}, 11u)};

  EXPECT_EQ(low.GetVoxel(3u, 4u, 4u), 1u);
  EXPECT_EQ(CountLit(low), 1u);
  EXPECT_EQ(high.GetVoxel(2u, 5u, 5u), 1u);
  EXPECT_EQ(CountLit(high), 1u);
}

/*!
 * Test that the sparks fly apart to each side, up and down.
 *
 * - 3 steps after the burst they light 10 voxels about it, a voxel away at
 *   most.
 * - 10 steps after it each of the 20 has a voxel of its own, in the layers 1
 *   to 6.
 */
TEST(FireworksRocketTest, ThrowsItsSparksApart) {
  Frame const near{RocketAfter(Voxel{3u, 3u, 4u}, 11u)};
  Frame const far{RocketAfter(Voxel{3u, 3u, 4u}, 18u)};

  EXPECT_EQ(CountLit(near), 10u);
  EXPECT_EQ(LitLayers(near), 0x38u);
  EXPECT_EQ(LitPlanesAlongX(near), 0x1Cu);
  EXPECT_EQ(CountLit(far), 20u);
  EXPECT_EQ(LitLayers(far), 0x7Eu);
  EXPECT_EQ(LitPlanesAlongX(far), 0x3Eu);
}

/*!
 * Test that the sparks go out one after another, from 12 to 20 steps after the
 * burst.
 *
 * - After 12 steps, step 20, all 20 burn, after 13 steps 17, after 18 steps 6.
 * - After 20 steps the last two burn, and after 21 none.
 */
TEST(FireworksRocketTest, LetsItsSparksGoOutOneAfterAnother) {
  EXPECT_EQ(CountLit(RocketAfter(Voxel{3u, 3u, 4u}, 20u)), 20u);
  EXPECT_EQ(CountLit(RocketAfter(Voxel{3u, 3u, 4u}, 21u)), 17u);
  EXPECT_EQ(CountLit(RocketAfter(Voxel{3u, 3u, 4u}, 26u)), 6u);
  EXPECT_EQ(CountLit(RocketAfter(Voxel{3u, 3u, 4u}, 28u)), 2u);
  EXPECT_EQ(CountLit(RocketAfter(Voxel{3u, 3u, 4u}, 29u)), 0u);
}

/*!
 * Test that the last two sparks end where they have flown to, slowed and sunk:
 * 2 and 3 voxels aside, one a layer above the burst and one two below.
 */
TEST(FireworksRocketTest, SlowsAndSinksItsSparks) {
  Frame const last{RocketAfter(Voxel{3u, 3u, 4u}, 28u)};

  EXPECT_EQ(last.GetVoxel(1u, 3u, 5u), 1u);
  EXPECT_EQ(last.GetVoxel(6u, 4u, 2u), 1u);
}

/*!
 * Test that sparks that leave the cube at a side are left out, at each of the
 * four, 16 steps after the burst, when 10 burn: 9, 8, 8 and 9 are seen, and
 * none comes in again at the other side.
 */
TEST(FireworksRocketTest, LeavesOutSparksBeyondTheSides) {
  Frame const at_low_x{RocketAfter(Voxel{2u, 3u, 4u}, 24u)};
  Frame const at_high_x{RocketAfter(Voxel{5u, 3u, 4u}, 24u)};
  Frame const at_low_y{RocketAfter(Voxel{3u, 2u, 4u}, 24u)};
  Frame const at_high_y{RocketAfter(Voxel{3u, 5u, 4u}, 24u)};

  EXPECT_EQ(CountLit(at_low_x), 9u);
  EXPECT_EQ(CountLitAtX(at_low_x, 7u), 0u);
  EXPECT_EQ(CountLit(at_high_x), 8u);
  EXPECT_EQ(CountLitAtX(at_high_x, 0u), 0u);
  EXPECT_EQ(CountLit(at_low_y), 8u);
  EXPECT_EQ(CountLitAtY(at_low_y, 7u), 0u);
  EXPECT_EQ(CountLit(at_high_y), 9u);
  EXPECT_EQ(CountLitAtY(at_high_y, 0u), 0u);
}

/*!
 * Test that Fireworks has the members a Player calls, of the types Animation.h
 * names, as the compiler checks.
 */
TEST_F(FireworksTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Fireworks>::kValue,
                "Fireworks is an animation a Player can play");
}

/*!
 * Test that 200 rockets burst at each x and y of 2 to 5 and in the layers 4 and
 * 5, and nowhere else.
 */
TEST_F(FireworksTest, LaunchesItsRocketsByChance) {
  Bursts const bursts{BurstsOf(200u)};

  EXPECT_EQ(bursts.xs, 0x3Cu);
  EXPECT_EQ(bursts.ys, 0x3Cu);
  EXPECT_EQ(bursts.layers, 0x30u);
}

/*!
 * Test that the sparks are turned by chance: two rockets of one seed that
 * burst in the same place would else look alike.
 */
TEST_F(FireworksTest, TurnsTheSparksByChance) {
  uint8_t const first{internal::Launched().turn};
  uint8_t const second{internal::Launched().turn};

  EXPECT_NE(first, second);
}

/*!
 * Test that it darkens what it finds, and shows nothing before its first step,
 * which launches the rocket.
 */
TEST_F(FireworksTest, StartsDark) {
  Fireworks const effect;
  Frame frame;
  frame.SetVoxels();

  effect.Draw(frame);

  EXPECT_EQ(CountLit(frame), 0u);
}

/*!
 * Test that the first step launches a rocket at the bottom, and that 15 steps
 * on it has burst into sparks, at least 15 of them in voxels of their own.
 */
TEST_F(FireworksTest, LaunchesARocketThatBursts) {
  Fireworks effect;
  Frame launch;
  Frame burst;

  effect.Step();
  effect.Draw(launch);
  StepBy(effect, 15u);
  effect.Draw(burst);

  EXPECT_EQ(CountLit(launch), 1u);
  EXPECT_EQ(LitLayers(launch), 0x01u);
  EXPECT_GE(CountLit(burst), 15u);
}

/*!
 * Test that it is done after 36 steps and not a step before, and stays dark
 * then: no step launches another rocket.
 */
TEST_F(FireworksTest, IsDoneDarkAfter36Steps) {
  Fireworks effect;
  StepBy(effect, 35u);
  bool const done_before{effect.IsDone()};
  Frame frame;

  effect.Step();
  bool const done{effect.IsDone()};
  StepBy(effect, 3u);
  effect.Draw(frame);

  EXPECT_FALSE(done_before);
  EXPECT_TRUE(done);
  EXPECT_TRUE(effect.IsDone());
  EXPECT_EQ(CountLit(frame), 0u);
}

/*!
 * Test that a step takes 40 ms where it is made with no time of its own.
 */
TEST_F(FireworksTest, StepsEach40Milliseconds) {
  Fireworks const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 40u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(FireworksTest, StepsEachTimeItIsMadeWith) {
  Fireworks const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
