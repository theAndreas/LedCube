// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/FillingBox.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include <set>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "ledcube/effect/random.h"
#include "test/support/fixtures/unit/ledcube/effect/FillingBoxFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that FillingBox has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST(FillingBoxTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<FillingBox>::kValue,
                "FillingBox is an animation a Player can play");
}

/*!
 * Test that it is dark until the first step draws its places.
 */
TEST(FillingBoxTest, IsDarkBeforeAStep) {
  FillingBox const effect;
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(CountLit(frame), 0u);
}

/*!
 * Test that seeded with 1 it grows each step and is the whole cube after 8.
 */
TEST(FillingBoxTest, GrowsUntilItFillsTheCube) {
  SeedEffects(1u);
  FillingBox effect;
  Frame first;
  Frame second;
  Frame full;

  effect.Step();
  effect.Draw(first);
  effect.Step();
  effect.Draw(second);
  StepBy(effect, 6u);
  effect.Draw(full);

  EXPECT_GT(CountLit(first), 0u);
  EXPECT_GT(CountLit(second), CountLit(first));
  EXPECT_EQ(CountLit(full), 512u);
}

/*!
 * Test that over 40 boxes of chance the first step shows a voxel in a corner,
 * an edge of 8 and a side of 64, and nothing else.
 */
TEST(FillingBoxTest, GrowsFromCornersEdgesAndSides) {
  SeedEffects(1u);

  EXPECT_EQ(SizesAtTheFirstStep(40u), (std::set<uint16_t>{1u, 8u, 64u}));
}

/*!
 * Test that it ends a voxel thick: a corner, an edge or a side.
 */
TEST(FillingBoxTest, ShrinksToAVoxelThick) {
  SeedEffects(1u);
  FillingBox effect;
  StepBy(effect, 9u);
  Frame shrinking;
  Frame end;

  effect.Draw(shrinking);
  StepBy(effect, 6u);
  effect.Draw(end);

  EXPECT_LT(CountLit(shrinking), 512u);
  EXPECT_LT(CountLit(end), CountLit(shrinking));
  EXPECT_LE(CountLit(end), 64u);
}

/*!
 * Test that none of 100 boxes of chance ends where it began.
 */
TEST(FillingBoxTest, ShrinksIntoAnotherPlace) {
  SeedEffects(1u);

  EXPECT_EQ(CountEndingWhereTheyBegan(100u), 0u);
}

/*!
 * Test that it is done after 15 steps and not a step before, and stays as it
 * is then.
 */
TEST(FillingBoxTest, IsDoneAfter15Steps) {
  FillingBox effect;
  StepBy(effect, 14u);
  bool const done_before{effect.IsDone()};
  Frame end;
  Frame later;

  effect.Step();
  bool const done{effect.IsDone()};
  effect.Draw(end);
  StepBy(effect, 3u);
  effect.Draw(later);

  EXPECT_FALSE(done_before);
  EXPECT_TRUE(done);
  EXPECT_TRUE(effect.IsDone());
  EXPECT_EQ(CountDiffering(end, later), 0u);
}

/*!
 * Test that 5 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST(FillingBoxTest, DarkensTheFrameFirst) {
  FillingBox effect;
  StepBy(effect, 5u);
  Frame dark;
  Frame lit;
  lit.SetVoxels();

  effect.Draw(dark);
  effect.Draw(lit);

  EXPECT_EQ(CountDiffering(dark, lit), 0u);
}

/*!
 * Test that a step takes 100 ms where it is made with no time of its own.
 */
TEST(FillingBoxTest, StepsEach100Milliseconds) {
  FillingBox const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 100u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST(FillingBoxTest, StepsEachTimeItIsMadeWith) {
  FillingBox const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
