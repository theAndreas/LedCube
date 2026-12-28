// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Butterfly.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/ButterflyFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that Butterfly has the members a Player calls, of the types Animation.h
 * names, as the compiler checks.
 */
TEST_F(ButterflyTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Butterfly>::value,
                "Butterfly is an animation a Player can play");
}

/*!
 * Test that raised wings stand over the body, two voxels long: a voxel aside,
 * and up to two layers above it.
 */
TEST_F(ButterflyTest, RaisesItsWings) {
  Frame frame;

  internal::DrawButterfly(frame, Voxel{3u, 2u, 4u}, 0u);

  EXPECT_EQ(CountLit(frame), 10u);
  EXPECT_EQ(frame.GetVoxelsX(2u, 4u), 0x08u);
  EXPECT_EQ(frame.GetVoxelsX(3u, 4u), 0x08u);
  EXPECT_EQ(frame.GetVoxelsX(2u, 5u), 0x14u);
  EXPECT_EQ(frame.GetVoxelsX(3u, 6u), 0x14u);
}

/*!
 * Test that spread wings lie level with the body, two voxels to either side,
 * and that they are half raised before as after.
 */
TEST_F(ButterflyTest, SpreadsItsWings) {
  Frame spread;
  Frame before;
  Frame after;

  internal::DrawButterfly(spread, Voxel{3u, 2u, 4u}, 2u);
  internal::DrawButterfly(before, Voxel{3u, 2u, 4u}, 1u);
  internal::DrawButterfly(after, Voxel{3u, 2u, 4u}, 3u);

  EXPECT_EQ(CountLit(spread), 10u);
  EXPECT_EQ(spread.GetVoxelsX(2u, 4u), 0x3Eu);
  EXPECT_EQ(spread.GetVoxelsX(3u, 4u), 0x3Eu);
  EXPECT_EQ(before.GetVoxelsX(2u, 5u), 0x14u);
  EXPECT_EQ(before.GetVoxelsX(2u, 6u), 0x22u);
  EXPECT_EQ(CountDiffering(before, after), 0u);
}

/*!
 * Test that it starts on the first of three flowers, the butterfly's ten voxels
 * over their 19.
 */
TEST_F(ButterflyTest, StartsOnAFlower) {
  Butterfly const effect;
  Frame frame;
  Voxel const seat{internal::SeatOn(0u)};

  effect.Draw(frame);

  EXPECT_EQ(CountLit(frame), 29u);
  EXPECT_EQ(CountLitInLayer(frame, 0u), 3u);
  EXPECT_EQ(frame.GetVoxel(seat.x, seat.y, seat.z), 1u);
  EXPECT_EQ(frame.GetVoxel(seat.x, seat.y, 1u), 1u);
}

/*!
 * Test that it sits for 32 steps, its wings at a pose for four each, and flies
 * after them.
 */
TEST_F(ButterflyTest, SitsBeforeItFlies) {
  Butterfly effect;
  Frame start;
  Frame still;
  Frame moved;
  Frame flown;

  effect.Draw(start);
  StepBy(effect, 3u);
  effect.Draw(still);
  effect.Step();
  effect.Draw(moved);
  StepBy(effect, 40u);
  effect.Draw(flown);

  EXPECT_EQ(CountDiffering(start, still), 0u);
  EXPECT_NE(CountDiffering(start, moved), 0u);
  EXPECT_EQ(CountButterflyAt(moved, internal::SeatOn(0u)), 2u);
  EXPECT_NE(CountButterflyAt(flown, internal::SeatOn(0u)), 2u);
}

/*!
 * Test that over 20000 steps it settles on each of the three flowers, never on
 * the same twice in a row, and shows no more than itself and the flowers.
 */
TEST_F(ButterflyTest, VisitsEachFlower) {
  Butterfly effect;

  ButterflyVisits const visits{VisitsOf(effect, 20000u)};

  EXPECT_GE(visits.of_flower[0u], 20u);
  EXPECT_GE(visits.of_flower[1u], 20u);
  EXPECT_GE(visits.of_flower[2u], 20u);
  EXPECT_EQ(visits.twice, 0u);
  EXPECT_LE(visits.most_lit, 29u);
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST_F(ButterflyTest, IsNeverDone) {
  Butterfly effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 20 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST_F(ButterflyTest, DarkensWhatTheFrameHeld) {
  Butterfly effect;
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
 * Test that a step takes 60 ms where it is made with no time of its own.
 */
TEST_F(ButterflyTest, StepsEach60Milliseconds) {
  Butterfly const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 60u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(ButterflyTest, StepsEachTimeItIsMadeWith) {
  Butterfly const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
