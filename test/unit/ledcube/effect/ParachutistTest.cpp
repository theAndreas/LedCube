// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Parachutist.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/ParachutistFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that Parachutist has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST_F(ParachutistTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Parachutist>::value,
                "Parachutist is an animation a Player can play");
}

/*!
 * Test that the parachute opens after 64 steps within 16, stays open for 128
 * and folds up on the ground: seen by the row of its edge at y 4, in layer 6 in
 * the air and in layer 5 on the ground.
 */
TEST_F(ParachutistTest, OpensTheParachute) {
  EXPECT_EQ(SeenAfter<Parachutist>(64u).GetVoxelsX(4u, 6u), 0u);
  EXPECT_EQ(SeenAfter<Parachutist>(68u).GetVoxelsX(4u, 6u), 0x18u);
  EXPECT_EQ(SeenAfter<Parachutist>(72u).GetVoxelsX(4u, 6u), 0x24u);
  EXPECT_EQ(SeenAfter<Parachutist>(80u).GetVoxelsX(4u, 6u), 0x81u);
  EXPECT_EQ(SeenAfter<Parachutist>(207u).GetVoxelsX(4u, 6u), 0x81u);
  EXPECT_EQ(SeenAfter<Parachutist>(208u).GetVoxelsX(4u, 5u), 0x81u);
  EXPECT_EQ(SeenAfter<Parachutist>(226u).GetVoxelsX(4u, 5u), 0x24u);
  EXPECT_EQ(SeenAfter<Parachutist>(250u).GetVoxelsX(4u, 5u), 0u);
}

/*!
 * Test that the parachute has a crown above its edge, once it is wide enough,
 * and hangs on two lines from the hands of the parachutist.
 */
TEST_F(ParachutistTest, HangsOnTheLines) {
  Frame const open{SeenAfter<Parachutist>(80u)};

  EXPECT_EQ(open.GetVoxelsX(4u, 7u), 0x3Cu);
  EXPECT_EQ(open.GetVoxelsX(3u, 4u), 0x24u);
  EXPECT_EQ(open.GetVoxelsX(3u, 5u), 0x42u);
  EXPECT_EQ(SeenAfter<Parachutist>(72u).GetVoxelsX(4u, 7u), 0u);
  EXPECT_EQ(SeenAfter<Parachutist>(74u).GetVoxelsX(4u, 7u), 0x18u);
}

/*!
 * Test that the parachutist sways under the parachute, twice to each side, by a
 * voxel, and lands in the middle.
 */
TEST_F(ParachutistTest, SwaysDown) {
  EXPECT_EQ(SeenAfter<Parachutist>(80u).GetVoxelsX(3u, 2u), 0x18u);
  EXPECT_EQ(SeenAfter<Parachutist>(96u).GetVoxelsX(3u, 2u), 0x30u);
  EXPECT_EQ(SeenAfter<Parachutist>(128u).GetVoxelsX(3u, 2u), 0x0Cu);
  EXPECT_EQ(SeenAfter<Parachutist>(160u).GetVoxelsX(3u, 2u), 0x30u);
  EXPECT_EQ(SeenAfter<Parachutist>(192u).GetVoxelsX(3u, 2u), 0x0Cu);
  EXPECT_EQ(SeenAfter<Parachutist>(208u).GetVoxelsX(3u, 1u), 0x18u);
  EXPECT_EQ(SeenAfter<Parachutist>(208u).GetVoxelsX(3u, 2u), 0x3Cu);
}

/*!
 * Test that the air rushes up past the parachutist by a voxel a step, and once
 * the parachute opens by one each 4 steps.
 */
TEST_F(ParachutistTest, FallsFastAndSlowly) {
  EXPECT_EQ(SeenAfter<Parachutist>(0u).GetVoxelsZ(0u, 0u), 0x03u);
  EXPECT_EQ(SeenAfter<Parachutist>(1u).GetVoxelsZ(0u, 0u), 0x06u);
  EXPECT_EQ(SeenAfter<Parachutist>(62u).GetVoxelsZ(0u, 0u), 0xC0u);
  EXPECT_EQ(SeenAfter<Parachutist>(67u).GetVoxelsZ(0u, 0u), 0x03u);
  EXPECT_EQ(SeenAfter<Parachutist>(68u).GetVoxelsZ(0u, 0u), 0x06u);
  EXPECT_EQ(SeenAfter<Parachutist>(88u).GetVoxelsZ(0u, 0u), 0xC0u);
}

/*!
 * Test that a streak of the air passes at each of the four corners, each at a
 * height of its own.
 */
TEST_F(ParachutistTest, PassesTheAirAtEachCorner) {
  Frame const falling{SeenAfter<Parachutist>(0u)};

  EXPECT_EQ(falling.GetVoxelsZ(0u, 0u), 0x03u);
  EXPECT_EQ(falling.GetVoxelsZ(7u, 0u), 0x18u);
  EXPECT_EQ(falling.GetVoxelsZ(0u, 7u), 0xC0u);
  EXPECT_EQ(falling.GetVoxelsZ(7u, 7u), 0x06u);
}

/*!
 * Test that the ground is there from step 208 on, and the air is still then.
 */
TEST_F(ParachutistTest, Lands) {
  EXPECT_LT(CountLitInLayer(SeenAfter<Parachutist>(207u), 0u), 3u);
  EXPECT_EQ(CountLitInLayer(SeenAfter<Parachutist>(208u), 0u), 64u);
  EXPECT_EQ(CountLitInLayer(SeenAfter<Parachutist>(208u), 7u), 0u);
  EXPECT_EQ(CountLit(SeenAfter<Parachutist>(255u)), 70u);
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST_F(ParachutistTest, IsNeverDone) {
  Parachutist effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 100 steps in it draws the same on a frame with every voxel lit as
 * on a dark one.
 */
TEST_F(ParachutistTest, DarkensWhatTheFrameHeld) {
  Parachutist effect;
  StepBy(effect, 100u);
  Frame dark;
  Frame lit;
  lit.SetVoxels();

  effect.Draw(dark);
  effect.Draw(lit);

  EXPECT_NE(CountLit(dark), 0u);
  EXPECT_EQ(CountDiffering(dark, lit), 0u);
}

/*!
 * Test that a step takes 50 ms where it is made with no time of its own.
 */
TEST_F(ParachutistTest, StepsEach50Milliseconds) {
  Parachutist const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 50u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(ParachutistTest, StepsEachTimeItIsMadeWith) {
  Parachutist const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
