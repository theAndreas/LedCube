// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Crystal.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "ledcube/effect/random.h"
#include "test/support/fixtures/unit/ledcube/effect/CrystalFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that Crystal has the members a Player calls, of the types Animation.h
 * names, as the compiler checks.
 */
TEST_F(CrystalTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Crystal>::value,
                "Crystal is an animation a Player can play");
}

/*!
 * Test that a point starts on a face of the cube, wherever chance puts it.
 */
TEST_F(CrystalTest, LetsAPointStartOnAFace) {
  EXPECT_EQ(CountOffTheFacesOf1000(), 0u);
}

/*!
 * Test that the cube is dark before the first step, which puts the seed, a
 * voxel in the middle, and at most ten points.
 */
TEST_F(CrystalTest, StartsWithASeedAndTenPoints) {
  Crystal effect;
  Frame before;
  before.SetVoxels();
  Frame first;

  effect.Draw(before);
  effect.Step();
  effect.Draw(first);

  EXPECT_EQ(CountLit(before), 0u);
  EXPECT_EQ(first.GetVoxel(4u, 4u, 4u), 1u);
  EXPECT_GT(CountLit(first), 1u);
  EXPECT_LE(CountLit(first), 11u);
}

/*!
 * Test that the crystal is one piece of 64 voxels or a few more once it is
 * grown, each voxel reached from its seed.
 */
TEST_F(CrystalTest, GrowsInOnePiece) {
  Crystal effect;
  Frame grown;

  StepUntilDone(effect);
  effect.Draw(grown);

  EXPECT_GE(CountLit(grown), 64u);
  EXPECT_LE(CountLit(grown), 73u);
  EXPECT_EQ(CountInPieceOf(grown, Voxel{4u, 4u, 4u}), CountLit(grown));
}

/*!
 * Test that it is done within 2000 steps, whatever the seed.
 */
TEST_P(CrystalSeedTest, IsDone) {
  Crystal effect;

  EXPECT_LT(StepUntilDone(effect), 2000u);
}

INSTANTIATE_TEST_SUITE_P(Seeds, CrystalSeedTest, ::testing::Range(1u, 51u));

/*!
 * Test that the grown crystal rests for 20 steps before it is done, and stays
 * as it is with a step more.
 */
TEST_F(CrystalTest, RestsBeforeItIsDone) {
  Crystal measured;
  uint16_t const steps{StepUntilDone(measured)};
  SeedEffects(1u);
  Crystal effect;
  Frame grown;
  Frame later;

  StepBy(effect, static_cast<uint16_t>(steps - 20u));
  effect.Draw(grown);
  StepBy(effect, 19u);
  bool const done_before{effect.IsDone()};
  StepBy(effect, 2u);
  effect.Draw(later);

  EXPECT_FALSE(done_before);
  EXPECT_TRUE(effect.IsDone());
  EXPECT_EQ(CountDiffering(grown, later), 0u);
}

/*!
 * Test that 5 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST_F(CrystalTest, DarkensWhatTheFrameHeld) {
  Crystal effect;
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
 * Test that a step takes 50 ms where it is made with no time of its own.
 */
TEST_F(CrystalTest, StepsEach50Milliseconds) {
  Crystal const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 50u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(CrystalTest, StepsEachTimeItIsMadeWith) {
  Crystal const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
