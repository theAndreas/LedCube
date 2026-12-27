// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Sandpile.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/SandpileFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that Sandpile has the members a Player calls, of the types Animation.h
 * names, as the compiler checks.
 */
TEST_F(SandpileTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Sandpile>::value,
                "Sandpile is an animation a Player can play");
}

/*!
 * Test that a column of four grains topples: it hands one to each of the four
 * beside it.
 */
TEST_F(SandpileTest, TopplesAColumnOfFourOntoThoseBesideIt) {
  internal::SandHeights heights{};
  heights[2u][3u] = 4u;

  EXPECT_TRUE(internal::Topple(heights));

  EXPECT_EQ(heights[2u][3u], 0u);
  EXPECT_EQ(heights[2u][2u], 1u);
  EXPECT_EQ(heights[2u][4u], 1u);
  EXPECT_EQ(heights[1u][3u], 1u);
  EXPECT_EQ(heights[3u][3u], 1u);
  EXPECT_EQ(CountGrains(heights), 4u);
}

/*!
 * Test that a column of three grains stands, and nothing changes.
 */
TEST_F(SandpileTest, LetsAColumnOfThreeStand) {
  internal::SandHeights heights{};
  heights[2u][3u] = 3u;

  EXPECT_FALSE(internal::Topple(heights));

  EXPECT_EQ(heights[2u][3u], 3u);
  EXPECT_EQ(CountGrains(heights), 3u);
}

/*!
 * Test that the grains toppled over the edge are gone: two of the four in a
 * corner.
 */
TEST_F(SandpileTest, LosesTheGrainsOverTheEdge) {
  internal::SandHeights heights{};
  heights[0u][7u] = 4u;

  EXPECT_TRUE(internal::Topple(heights));

  EXPECT_EQ(heights[0u][6u], 1u);
  EXPECT_EQ(heights[1u][7u], 1u);
  EXPECT_EQ(CountGrains(heights), 2u);
}

/*!
 * Test that an avalanche runs a column a step: a column that has three grains
 * and gets a fourth topples in the next step, not in the same.
 */
TEST_F(SandpileTest, RunsAnAvalancheAColumnAStep) {
  internal::SandHeights heights{};
  heights[3u][3u] = 4u;
  heights[3u][4u] = 3u;

  EXPECT_TRUE(internal::Topple(heights));
  uint8_t const fourth{heights[3u][4u]};
  EXPECT_TRUE(internal::Topple(heights));

  EXPECT_EQ(fourth, 4u);
  EXPECT_EQ(heights[3u][4u], 0u);
  EXPECT_EQ(heights[3u][5u], 1u);
  EXPECT_FALSE(internal::Topple(heights));
}

/*!
 * Test that the cube is dark before the first step, which piles one to three
 * grains on each column, two voxels a grain, and lets a grain start in the top
 * layer above one of the four in the middle.
 */
TEST_F(SandpileTest, StartsWithSandOnEachColumn) {
  Sandpile effect;
  Frame before;
  before.SetVoxels();
  Frame first;

  effect.Draw(before);
  effect.Step();
  effect.Draw(first);

  EXPECT_EQ(CountLit(before), 0u);
  EXPECT_EQ(CountLitInLayer(first, 0u), 64u);
  EXPECT_EQ(CountLitInLayer(first, 1u), 64u);
  EXPECT_LT(CountLitInLayer(first, 2u), 64u);
  EXPECT_EQ(CountLitInLayer(first, 6u), 0u);
  EXPECT_EQ(CountLitInLayer(first, 7u), 1u);
  uint8_t const above_the_middle{static_cast<uint8_t>(
      first.GetVoxel(3u, 3u, 7u) + first.GetVoxel(4u, 3u, 7u) +
      first.GetVoxel(3u, 4u, 7u) + first.GetVoxel(4u, 4u, 7u))};
  EXPECT_EQ(above_the_middle, 1u);
}

/*!
 * Test that the grain falls a layer a step.
 */
TEST_F(SandpileTest, LetsAGrainFallALayerAStep) {
  Sandpile effect;
  Frame frame;

  StepBy(effect, 2u);
  effect.Draw(frame);

  EXPECT_EQ(CountLitInLayer(frame, 7u), 0u);
  EXPECT_EQ(CountLitInLayer(frame, 6u), 1u);
}

/*!
 * Test that avalanches come within 1000 steps, seen as a column as high as the
 * cube, and that they reach the edge of it.
 */
TEST_F(SandpileTest, SendsAvalanchesToTheEdge) {
  Sandpile effect;
  Frame full_columns;

  for (uint16_t step{0u}; step < 1000u; step++) {
    effect.Step();
    Frame frame;
    effect.Draw(frame);
    AddLit(full_columns, FullColumnsOf(frame));
  }

  EXPECT_NE(CountLitAtX(full_columns, 3u), 0u);
  EXPECT_NE(CountLitAtX(full_columns, 0u), 0u);
  EXPECT_NE(CountLitAtX(full_columns, 7u), 0u);
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST_F(SandpileTest, IsNeverDone) {
  Sandpile effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 5 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST_F(SandpileTest, DarkensWhatTheFrameHeld) {
  Sandpile effect;
  StepBy(effect, 5u);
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
TEST_F(SandpileTest, StepsEach80Milliseconds) {
  Sandpile const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 80u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(SandpileTest, StepsEachTimeItIsMadeWith) {
  Sandpile const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
