// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/CellDivision.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/CellDivisionFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that CellDivision has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST_F(CellDivisionTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<CellDivision>::value,
                "CellDivision is an animation a Player can play");
}

/*!
 * Test that the cell grows from nothing in the middle of the cube: dark at the
 * start, 4 voxels wide after 6 steps and 6 after 12, where it stays until step
 * 28.
 */
TEST_F(CellDivisionTest, Grows) {
  EXPECT_EQ(CountLit(SeenAfter<CellDivision>(0u)), 0u);
  EXPECT_EQ(LitPlanesAlongX(SeenAfter<CellDivision>(6u)), 0x3Cu);
  EXPECT_EQ(LitPlanesAlongX(SeenAfter<CellDivision>(12u)), 0x7Eu);
  EXPECT_EQ(CountDiffering(SeenAfter<CellDivision>(12u),
                           SeenAfter<CellDivision>(28u)),
            0u);
}

/*!
 * Test that the grown cell is a membrane about a nucleus: along the middle row,
 * the nucleus at x 3 and 4 is lit and so is the membrane at 1 and 6, with a gap
 * in between.
 */
TEST_F(CellDivisionTest, HasANucleusWithinAMembrane) {
  EXPECT_EQ(SeenAfter<CellDivision>(12u).GetVoxelsX(3u, 3u), 0x5Au);
}

/*!
 * Test that it divides along x within 20 steps: the two cells have parted at
 * step 48, 3 voxels wide each with 2 dark ones between, but were one at step
 * 38, and they stay until step 60.
 */
TEST_F(CellDivisionTest, DividesIntoTwo) {
  EXPECT_EQ(LitPlanesAlongX(SeenAfter<CellDivision>(38u)), 0xFFu);
  EXPECT_EQ(LitPlanesAlongX(SeenAfter<CellDivision>(48u)), 0xE7u);
  EXPECT_EQ(LitLayers(SeenAfter<CellDivision>(48u)), 0x3Cu);
  EXPECT_EQ(CountDiffering(SeenAfter<CellDivision>(48u),
                           SeenAfter<CellDivision>(60u)),
            0u);
}

/*!
 * Test that the two divide along y into four until step 80, and those along z
 * into eight until step 112, which are balls of 19 voxels in the corners.
 */
TEST_F(CellDivisionTest, DividesIntoFourAndEight) {
  Frame const four{SeenAfter<CellDivision>(80u)};
  Frame const eight{SeenAfter<CellDivision>(112u)};

  EXPECT_EQ(CountLitAtY(four, 3u), 0u);
  EXPECT_EQ(CountLitAtY(four, 4u), 0u);
  EXPECT_EQ(LitLayers(four), 0x3Cu);
  EXPECT_EQ(LitLayers(eight), 0xE7u);
  EXPECT_EQ(CountLit(eight), 152u);
  EXPECT_EQ(CountDiffering(eight, SeenAfter<CellDivision>(136u)), 0u);
}

/*!
 * Test that the eight drift apart from step 136 on and out of the cube, which
 * is dark from step 150 on.
 */
TEST_F(CellDivisionTest, DriftsOutOfTheCube) {
  EXPECT_LT(CountLit(SeenAfter<CellDivision>(142u)), 152u);
  EXPECT_NE(CountLit(SeenAfter<CellDivision>(142u)), 0u);
  EXPECT_EQ(CountLit(SeenAfter<CellDivision>(150u)), 0u);
  EXPECT_EQ(CountLit(SeenAfter<CellDivision>(157u)), 0u);
}

/*!
 * Test that the next cell grows after 158 steps as the first did.
 */
TEST_F(CellDivisionTest, StartsAnew) {
  EXPECT_EQ(CountLit(SeenAfter<CellDivision>(158u)), 0u);
  EXPECT_EQ(CountDiffering(SeenAfter<CellDivision>(12u),
                           SeenAfter<CellDivision>(170u)),
            0u);
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST_F(CellDivisionTest, IsNeverDone) {
  CellDivision effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 30 steps in it draws the same on a frame with every voxel lit as
 * on a dark one.
 */
TEST_F(CellDivisionTest, DarkensWhatTheFrameHeld) {
  CellDivision effect;
  StepBy(effect, 30u);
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
TEST_F(CellDivisionTest, StepsEach60Milliseconds) {
  CellDivision const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 60u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(CellDivisionTest, StepsEachTimeItIsMadeWith) {
  CellDivision const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
