// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Dandelion.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/DandelionFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that Dandelion has the members a Player calls, of the types Animation.h
 * names, as the compiler checks.
 */
TEST_F(DandelionTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Dandelion>::value,
                "Dandelion is an animation a Player can play");
}

/*!
 * Test that it stands whole at first: a stem of four layers, a heart of 2 x 2 x
 * 2 voxels on it and 32 seeds about that, one of them hidden in the stem.
 */
TEST_F(DandelionTest, StandsWholeAtFirst) {
  Frame const frame{SeenAfter<Dandelion>(0u)};

  EXPECT_EQ(CountLit(frame), 4u + 8u + 31u);
  EXPECT_EQ(CountLitInLayer(frame, 0u), 1u);
  EXPECT_EQ(CountLitInLayer(frame, 7u), 4u);
  EXPECT_EQ(frame.GetVoxelsZ(3u, 3u), 0xBFu);
}

/*!
 * Test that its seeds lie as a ball, the same from the left as from the right
 * and from the front as from behind: in the outer planes that they reach, four
 * each.
 */
TEST_F(DandelionTest, HasABallOfSeeds) {
  Frame const frame{SeenAfter<Dandelion>(0u)};

  EXPECT_EQ(CountLitAtX(frame, 1u), 4u);
  EXPECT_EQ(CountLitAtX(frame, 6u), 4u);
  EXPECT_EQ(CountLitAtY(frame, 1u), 4u);
  EXPECT_EQ(CountLitAtY(frame, 6u), 4u);
  EXPECT_EQ(CountLitAtX(frame, 0u) + CountLitAtX(frame, 7u), 0);
}

/*!
 * Test that it stands still for 25 steps, until the wind comes up and takes the
 * first seed.
 */
TEST_F(DandelionTest, StandsStillUntilTheWindComes) {
  Frame const whole{SeenAfter<Dandelion>(0u)};

  EXPECT_EQ(CountDiffering(whole, SeenAfter<Dandelion>(25u)), 0u);
  EXPECT_NE(CountDiffering(whole, SeenAfter<Dandelion>(30u)), 0u);
}

/*!
 * Test that the wind carries the seeds to the right, as seen from the front:
 * over the whole time, the right face is lit and the left one never.
 */
TEST_F(DandelionTest, LosesItsSeedsToTheRight) {
  Frame const seen{SeenUntilDone()};

  EXPECT_GT(CountLitAtY(seen, 7u), 8u);
  EXPECT_EQ(CountLitAtY(seen, 0u), 0u);
}

/*!
 * Test that the seeds rise as they fly: the lowest, in layer 2, are a layer
 * higher when they are at the right face.
 */
TEST_F(DandelionTest, LetsItsSeedsRise) {
  Frame const seen{SeenUntilDone()};

  EXPECT_GT(CountLitInLayer(SeenAfter<Dandelion>(0u), 2u), 1u);
  EXPECT_EQ(seen.GetVoxelsX(7u, 2u), 0u);
  EXPECT_NE(seen.GetVoxelsX(7u, 3u), 0u);
}

/*!
 * Test that the seeds go one by one: halfway through, 80 steps after the first,
 * the ball is thinner, and not gone.
 */
TEST_F(DandelionTest, LosesThemOneByOne) {
  Frame const frame{SeenAfter<Dandelion>(105u)};

  EXPECT_LT(CountLit(frame), 38u);
  EXPECT_GT(CountLit(frame), 20u);
}

/*!
 * Test that chance decides which seed goes first: two in a row differ.
 */
TEST_F(DandelionTest, LosesThemInAnOrderOfChance) {
  Frame const first{SeenAfter<Dandelion>(60u)};
  Frame const second{SeenAfter<Dandelion>(60u)};

  EXPECT_NE(CountDiffering(first, second), 0u);
}

/*!
 * Test that it is done after 230 steps, and not before, with the stem and the
 * heart alone left.
 */
TEST_F(DandelionTest, IsDoneBare) {
  Dandelion effect;
  Frame last;

  StepBy(effect, 229u);
  bool const done_before{effect.IsDone()};
  effect.Step();
  effect.Draw(last);

  EXPECT_FALSE(done_before);
  EXPECT_TRUE(effect.IsDone());
  EXPECT_EQ(CountLit(last), 4u + 8u);
}

/*!
 * Test that a step once it is done changes nothing.
 */
TEST_F(DandelionTest, StaysDone) {
  Dandelion effect;
  StepBy(effect, 300u);

  EXPECT_TRUE(effect.IsDone());
  EXPECT_EQ(CountLit(SeenAfter<Dandelion>(300u)), 4u + 8u);
}

/*!
 * Test that 100 steps in it draws the same on a frame with every voxel lit as
 * on a dark one.
 */
TEST_F(DandelionTest, DarkensWhatTheFrameHeld) {
  Dandelion effect;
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
TEST_F(DandelionTest, StepsEach50Milliseconds) {
  Dandelion const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 50u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(DandelionTest, StepsEachTimeItIsMadeWith) {
  Dandelion const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
