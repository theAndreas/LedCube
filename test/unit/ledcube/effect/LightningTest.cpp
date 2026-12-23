// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Lightning.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "ledcube/effect/random.h"
#include "test/support/fixtures/unit/ledcube/effect/LightningFixture.h"

namespace ledcube {
namespace {

/*!
 * Test that Lightning has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST_F(LightningTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Lightning>::kValue,
                "Lightning is an animation a Player can play");
}

/*!
 * Test that a frame lit in full is dark before the first step, at which the
 * bolt strikes.
 */
TEST_F(LightningTest, IsDarkBeforeItStrikes) {
  Lightning const lightning;
  Frame frame;
  frame.SetVoxels();

  lightning.Draw(frame);

  EXPECT_EQ(frame.GetVoxel(3, 4, 7), 0u);
  EXPECT_EQ(frame.GetVoxel(0, 0, 0), 0u);
}

/*!
 * Test that the first step of seed 1 lights the five points of the bolt, in
 * layers 7, 5, 3, 1 and 0.
 */
TEST_F(LightningTest, StrikesFromTheTopToTheBottomAtTheFirstStep) {
  Lightning lightning;
  StepBy(lightning, 1u);
  Frame frame;

  lightning.Draw(frame);

  EXPECT_EQ(frame.GetVoxel(3, 4, 7), 1u);
  EXPECT_EQ(frame.GetVoxel(5, 3, 5), 1u);
  EXPECT_EQ(frame.GetVoxel(4, 2, 3), 1u);
  EXPECT_EQ(frame.GetVoxel(4, 1, 1), 1u);
  EXPECT_EQ(frame.GetVoxel(2, 2, 0), 1u);
}

/*!
 * Test that a voxel between two points of the bolt of seed 1, which the
 * points alone would not light, is lit.
 */
TEST_F(LightningTest, DrawsALineBetweenTwoPoints) {
  Lightning lightning;
  StepBy(lightning, 1u);
  Frame frame;

  lightning.Draw(frame);

  // Between (3, 4, 7) and (5, 3, 5), by Bresenham's steps.
  EXPECT_EQ(frame.GetVoxel(4, 3, 6), 1u);
}

/*!
 * Test that a second Lightning after a first has struck takes the next
 * numbers of the generator, another bolt.
 *
 * - A first Lightning strikes the bolt of seed 1.
 * - A second strikes another, which leaves the first's top, (3, 4, 7), dark.
 */
TEST_F(LightningTest, StrikesANewBoltAtTheNextRun) {
  Lightning first;
  StepBy(first, 1u);
  Lightning second;
  StepBy(second, 1u);
  Frame frame;

  second.Draw(frame);

  // The next numbers of the same generator: from (4, 2, 7) through (5, 4, 5),
  // (5, 4, 3) and (4, 3, 1) to (4, 3, 0).
  EXPECT_EQ(frame.GetVoxel(4, 2, 7), 1u);
  EXPECT_EQ(frame.GetVoxel(4, 3, 0), 1u);
  EXPECT_EQ(frame.GetVoxel(3, 4, 7), 0u);
}

/*!
 * Test that a bolt that turns past x 0, the edge of the cube, which seed 9
 * gives, is kept at x 0.
 */
TEST_F(LightningTest, KeepsABoltThatTurnsBelowZeroAtZero) {
  // Seed 9 turns x from 0 to -1 at layer 3: the bolt runs from (2, 2, 7)
  // through (0, 2, 5), (0, 1, 3) and (2, 2, 1) to (4, 2, 0).
  SeedEffects(9u);
  Lightning lightning;
  StepBy(lightning, 1u);
  Frame frame;

  lightning.Draw(frame);

  EXPECT_EQ(frame.GetVoxel(0, 1, 3), 1u);
  EXPECT_EQ(frame.GetVoxel(4, 2, 0), 1u);
}

/*!
 * Test that a bolt that turns past x 7, the other edge, which seed 4 gives,
 * is kept at x 7.
 */
TEST_F(LightningTest, KeepsABoltThatTurnsAboveSevenAtSeven) {
  // Seed 4 turns x from 7 to 9 at layer 0: the bolt runs from (2, 4, 7)
  // through (4, 5, 5), (5, 5, 3) and (7, 3, 1) to (7, 4, 0).
  SeedEffects(4u);
  Lightning lightning;
  StepBy(lightning, 1u);
  Frame frame;

  lightning.Draw(frame);

  EXPECT_EQ(frame.GetVoxel(7, 3, 1), 1u);
  EXPECT_EQ(frame.GetVoxel(7, 4, 0), 1u);
}

/*!
 * Test that the bolt is still lit at step 2, the second of the two it is lit
 * first.
 */
TEST_F(LightningTest, LightsTheBoltForTwoSteps) {
  Lightning lightning;
  StepBy(lightning, 2u);
  Frame frame;

  lightning.Draw(frame);

  EXPECT_EQ(frame.GetVoxel(2, 2, 0), 1u);
}

/*!
 * Test that the bolt goes dark at step 3, between its two flashes.
 */
TEST_F(LightningTest, FlickersOutAtTheThirdStep) {
  Lightning lightning;
  StepBy(lightning, 3u);
  Frame frame;

  lightning.Draw(frame);

  EXPECT_EQ(frame.GetVoxel(3, 4, 7), 0u);
  EXPECT_EQ(frame.GetVoxel(2, 2, 0), 0u);
}

/*!
 * Test that the bolt flashes again at step 4, where it was.
 */
TEST_F(LightningTest, StrikesTheSameBoltAgainAtTheFourthStep) {
  Lightning lightning;
  StepBy(lightning, 4u);
  Frame frame;

  lightning.Draw(frame);

  EXPECT_EQ(frame.GetVoxel(3, 4, 7), 1u);
  EXPECT_EQ(frame.GetVoxel(2, 2, 0), 1u);
}

/*!
 * Test that the bolt is dark at step 5, the first of the dark after the
 * flashes.
 */
TEST_F(LightningTest, GoesOutAfterIt) {
  Lightning lightning;
  StepBy(lightning, 5u);
  Frame frame;

  lightning.Draw(frame);

  EXPECT_EQ(frame.GetVoxel(2, 2, 0), 0u);
}

/*!
 * Test that it is not done at step 9, the last of the dark after the
 * flashes.
 */
TEST_F(LightningTest, IsNotDoneDuringTheDarkAfter) {
  Lightning lightning;

  StepBy(lightning, 9u);

  EXPECT_FALSE(lightning.IsDone());
}

/*!
 * Test that it is done at step 10, the end of a strike.
 */
TEST_F(LightningTest, IsDoneAfterTenSteps) {
  Lightning lightning;

  StepBy(lightning, 10u);

  EXPECT_TRUE(lightning.IsDone());
}

/*!
 * Test that steps past its end leave it done and dark.
 */
TEST_F(LightningTest, StaysDarkAtItsEnd) {
  Lightning lightning;
  StepBy(lightning, 20u);
  Frame frame;

  lightning.Draw(frame);

  EXPECT_TRUE(lightning.IsDone());
  EXPECT_EQ(frame.GetVoxel(2, 2, 0), 0u);
}

/*!
 * Test that a step takes 50 ms where it is made with no time of its own.
 */
TEST_F(LightningTest, StepsEach50Milliseconds) {
  Lightning const effect{};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 50u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(LightningTest, StepsEachTimeItIsMadeWith) {
  Lightning const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
