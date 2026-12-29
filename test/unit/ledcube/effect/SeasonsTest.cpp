// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Seasons.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "ledcube/effect/random.h"
#include "test/support/fixtures/unit/ledcube/effect/SeasonsFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that Seasons has the members a Player calls, of the types Animation.h
 * names, as the compiler checks.
 */
TEST_F(SeasonsTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Seasons>::value,
                "Seasons is an animation a Player can play");
}

/*!
 * Test that the tree is bare at the start, its trunk of 2 x 2 voxels under four
 * branches, and in full leaf from step 64 to 112: a crown of 112 voxels in the
 * layers 3 to 7.
 */
TEST_F(SeasonsTest, GrowsItsLeavesInSpring) {
  Frame const winter{SeenAfter<Seasons>(0u)};
  Frame const summer{SeenAfter<Seasons>(64u)};

  for (uint8_t z{0u}; z < 7u; z++) {
    EXPECT_EQ(CountLitInLayer(winter, z), 4u) << "layer " << int{z};
  }
  EXPECT_EQ(CountLitInLayer(winter, 7u), 0u);
  EXPECT_EQ(CountLitInLayer(summer, 2u), 4u);
  EXPECT_EQ(CountLitInLayer(summer, 3u), 16u);
  EXPECT_EQ(CountLitInLayer(summer, 4u), 24u);
  EXPECT_EQ(CountLitInLayer(summer, 5u), 32u);
  EXPECT_EQ(CountLitInLayer(summer, 6u), 24u);
  EXPECT_EQ(CountLitInLayer(summer, 7u), 16u);
  EXPECT_EQ(CountDiffering(summer, SeenAfter<Seasons>(112u)), 0u);
}

/*!
 * Test that the leaves come out bit by bit: some 8 of 512 places a step, so
 * that the picture gains 8 voxels a step at the most and loses none.
 */
TEST_F(SeasonsTest, GrowsItsLeavesBitByBit) {
  Seasons effect;
  Frame before;
  effect.Draw(before);

  for (uint8_t step{0u}; step < 64u; step++) {
    effect.Step();
    Frame after;
    effect.Draw(after);
    uint16_t const lit{CountLit(before)};
    EXPECT_LE(CountLit(after), lit + 8u) << "step " << int{step};
    EXPECT_EQ(CountDiffering(before, after), CountLit(after) - lit);
    before = after;
  }
}

/*!
 * Test that in autumn the leaves fall by a layer a step: what is beside the
 * trunk in layer 2, below the crown, is in layer 1 a step later, on each step
 * until the last is down.
 */
TEST_F(SeasonsTest, LetsItsLeavesFallInAutumn) {
  Seasons effect;
  StepBy(effect, 112u);
  uint16_t passed{0u};

  for (uint8_t step{112u}; step < 184u; step++) {
    Frame before;
    effect.Draw(before);
    effect.Step();
    Frame after;
    effect.Draw(after);
    EXPECT_EQ(RowsOf(before, 2u), RowsOf(after, 1u)) << "step " << int{step};
    passed = static_cast<uint16_t>(passed + CountLitInLayer(after, 1u) - 4u);
  }

  // Each of the 112 leaves but the 20 above the trunk, which hides them; where
  // one leaves the tree as another passes, the two fall as one.
  EXPECT_LE(passed, 92u);
  EXPECT_GE(passed, 80u);
}

/*!
 * Test that in winter the tree is as bare as at the start, with leaves on the
 * ground under the whole crown, 32 voxels, and that a spring later they are
 * gone.
 */
TEST_F(SeasonsTest, LeavesItsLeavesOnTheGround) {
  Frame const bare{SeenAfter<Seasons>(0u)};
  Frame const winter{SeenAfter<Seasons>(184u)};

  EXPECT_EQ(CountLitInLayer(winter, 0u), 32u);
  for (uint8_t z{1u}; z < kLedsPerSide; z++) {
    EXPECT_EQ(RowsOf(winter, z), RowsOf(bare, z)) << "layer " << int{z};
  }
  EXPECT_EQ(CountDiffering(winter, SeenAfter<Seasons>(224u)), 0u);
  EXPECT_EQ(CountDiffering(SeenAfter<Seasons>(288u), SeenAfter<Seasons>(64u)),
            0u);
}

/*!
 * Test that the order in which the leaves come out is of chance: another one
 * after 20 steps from the seed 2 than from 1.
 */
TEST_F(SeasonsTest, GrowsItsLeavesInAnOrderOfChance) {
  SeedEffects(1u);
  Frame const one{SeenAfter<Seasons>(20u)};
  SeedEffects(2u);
  Frame const other{SeenAfter<Seasons>(20u)};

  EXPECT_NE(CountDiffering(one, other), 0u);
}

/*!
 * Test that the leaves fall in another order than they came out: of those in
 * the top layer after the first 20 steps of spring, some still hang after the
 * first 21 of autumn.
 */
TEST_F(SeasonsTest, LosesItsLeavesInAnotherOrder) {
  SeedEffects(1u);
  Seasons effect;
  StepBy(effect, 20u);
  Frame spring;
  effect.Draw(spring);
  StepBy(effect, 113u);
  Frame autumn;
  effect.Draw(autumn);

  EXPECT_NE(CountLitInLayer(spring, 7u), 0u);
  EXPECT_NE(CountInBoth(spring, autumn, 7u), 0u);
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST_F(SeasonsTest, IsNeverDone) {
  Seasons effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 150 steps in it draws the same on a frame with every voxel lit as
 * on a dark one.
 */
TEST_F(SeasonsTest, DarkensWhatTheFrameHeld) {
  Seasons effect;
  StepBy(effect, 150u);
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
TEST_F(SeasonsTest, StepsEach60Milliseconds) {
  Seasons const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 60u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(SeasonsTest, StepsEachTimeItIsMadeWith) {
  Seasons const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
