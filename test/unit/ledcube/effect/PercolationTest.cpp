// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Percolation.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/PercolationFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that Percolation has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST_F(PercolationTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Percolation>::value,
                "Percolation is an animation a Player can play");
}

/*!
 * Test that all is closed at the start, and that a voxel that opens in the top
 * layer fills with water at once and stays lit: with seed 1, that at x 5, y 7
 * opens in the first step.
 */
TEST_F(PercolationTest, FillsWhatOpensAtTheTop) {
  EXPECT_EQ(CountLit(SeenFromTheSeed(0u)), 0u);
  EXPECT_NE(SeenFromTheSeed(1u).GetVoxel(5u, 7u, 7u), 0u);
  EXPECT_NE(SeenFromTheSeed(2u).GetVoxel(5u, 7u, 7u), 0u);
  EXPECT_NE(SeenFromTheSeed(3u).GetVoxel(5u, 7u, 7u), 0u);
}

/*!
 * Test that an open voxel without water glimmers, lit at one step in 8: with
 * seed 1, that at x 6, y 0 and z 2 at the steps 8 and 16.
 */
TEST_F(PercolationTest, LetsTheOpenVoxelsGlimmer) {
  EXPECT_NE(SeenFromTheSeed(8u).GetVoxel(6u, 0u, 2u), 0u);
  EXPECT_EQ(SeenFromTheSeed(9u).GetVoxel(6u, 0u, 2u), 0u);
  EXPECT_EQ(SeenFromTheSeed(15u).GetVoxel(6u, 0u, 2u), 0u);
  EXPECT_NE(SeenFromTheSeed(16u).GetVoxel(6u, 0u, 2u), 0u);
}

/*!
 * Test that the water is through after 98 steps with seed 1, and stands for 32:
 * each of its voxels hangs together with the top, and one is on the floor.
 */
TEST_F(PercolationTest, FindsAWayThrough) {
  Frame const through{SeenFromTheSeed(98u)};

  EXPECT_EQ(CountLitInLayer(through, 0u), 1u);
  EXPECT_EQ(CountLit(through), 69u);
  EXPECT_EQ(CountReachedFromTheTop(through), 69u);
  EXPECT_EQ(CountDiffering(through, SeenFromTheSeed(129u)), 0u);
}

/*!
 * Test that the water runs out through the floor then, a layer each 2 steps,
 * and that all is closed after 16, before it begins anew.
 */
TEST_F(PercolationTest, RunsOut) {
  Frame const through{SeenFromTheSeed(98u)};
  Frame const sunk{SeenFromTheSeed(130u)};

  EXPECT_EQ(CountLitInLayer(sunk, 7u), 0u);
  EXPECT_EQ(CountLitInLayer(sunk, 6u), CountLitInLayer(through, 7u));
  EXPECT_EQ(CountDiffering(sunk, SeenFromTheSeed(131u)), 0u);
  EXPECT_EQ(LitLayers(SeenFromTheSeed(143u)), 0x01u);
  EXPECT_EQ(CountLit(SeenFromTheSeed(144u)), 0u);
  EXPECT_NE(CountLit(SeenFromTheSeed(160u)), 0u);
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST_F(PercolationTest, IsNeverDone) {
  Percolation effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 110 steps in it draws the same on a frame with every voxel lit as
 * on a dark one.
 */
TEST_F(PercolationTest, DarkensWhatTheFrameHeld) {
  Percolation effect;
  StepBy(effect, 110u);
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
TEST_F(PercolationTest, StepsEach60Milliseconds) {
  Percolation const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 60u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(PercolationTest, StepsEachTimeItIsMadeWith) {
  Percolation const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
