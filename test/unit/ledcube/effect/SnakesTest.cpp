// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Snakes.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "ledcube/effect/Snake.h"
#include "test/support/fixtures/unit/ledcube/effect/SnakesFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that Snakes has the members a Player calls, of the types Animation.h
 * names, as the compiler checks.
 */
TEST_F(SnakesTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Snakes>::value,
                "Snakes is an animation a Player can play");
}

/*!
 * Test that each snake starts in a corner of its own.
 */
TEST_F(SnakesTest, StartsInThreeCorners) {
  Snakes const effect;
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(CountLit(frame), 3u);
  EXPECT_EQ(frame.GetVoxel(0u, 0u, 0u), 1u);
  EXPECT_EQ(frame.GetVoxel(7u, 7u, 0u), 1u);
  EXPECT_EQ(frame.GetVoxel(0u, 7u, 7u), 1u);
}

/*!
 * Test that each comes out of its corner by a voxel a step, until all 24 are
 * seen after 7 steps.
 */
TEST_F(SnakesTest, ComesOutOfTheCorners) {
  Snakes effect;
  Frame first;
  Frame whole;

  effect.Step();
  effect.Draw(first);
  StepBy(effect, 6u);
  effect.Draw(whole);

  EXPECT_EQ(CountLit(first), 6u);
  EXPECT_EQ(CountLit(whole), 24u);
}

/*!
 * Test that a snake shut in keeps its head where it is and draws its body in.
 */
TEST_F(SnakesTest, DrawsInWhereItIsShutIn) {
  internal::SnakePack snakes{WithTheFirstCurledUp()};

  internal::Crawl(snakes, 0u);

  internal::SnakeBody const& body{snakes[0u].body};
  EXPECT_EQ(body[0u].x, 0u);
  EXPECT_EQ(body[1u].x, 0u);
  EXPECT_EQ(body[2u].x, 1u);
  EXPECT_EQ(body[7u].x, 1u);
}

/*!
 * Test that no two snakes ever lie on the same voxel, over 5000 steps of each.
 */
TEST_F(SnakesTest, KeepsTheSnakesApart) {
  internal::SnakePack snakes{internal::SnakesInTheirCorners()};

  for (uint16_t step{0u}; step < 15000u; step++) {
    internal::Crawl(snakes, static_cast<uint8_t>(step % internal::kSnakes));
    ASSERT_FALSE(DoCross(snakes)) << "step " << step;
  }
}

/*!
 * Test that they come to each voxel of the cube within 10000 steps.
 */
TEST_F(SnakesTest, WandersThroughTheWholeCube) {
  Snakes effect;
  Frame everywhere;

  for (uint16_t step{0u}; step < 10000u; step++) {
    effect.Step();
    Frame frame;
    effect.Draw(frame);
    AddLit(everywhere, frame);
  }

  EXPECT_EQ(CountLit(everywhere), 512u);
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST_F(SnakesTest, IsNeverDone) {
  Snakes effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 50 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST_F(SnakesTest, DarkensWhatTheFrameHeld) {
  Snakes effect;
  StepBy(effect, 50u);
  Frame dark;
  Frame lit;
  lit.SetVoxels();

  effect.Draw(dark);
  effect.Draw(lit);

  EXPECT_NE(CountLit(dark), 0u);
  EXPECT_EQ(CountDiffering(dark, lit), 0u);
}

/*!
 * Test that a step takes 80 ms where it is made with no time of its own.
 */
TEST_F(SnakesTest, StepsEach80Milliseconds) {
  Snakes const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 80u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(SnakesTest, StepsEachTimeItIsMadeWith) {
  Snakes const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
