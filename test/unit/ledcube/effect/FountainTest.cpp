// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Fountain.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include <vector>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/FountainFixture.h"
#include "test/support/frames.h"

namespace ledcube {
namespace {

/*!
 * Test that a drop shot up at 24 parts a step is back on the bottom after 48
 * steps, and one at 31 after 62: twice its speed, as gravity takes a part of
 * it each step.
 */
TEST(FountainDropTest, FliesTwiceItsSpeedInSteps) {
  EXPECT_EQ(internal::StepsOfFlight(DropOf(0u, 24u, 1u, 0u)), 48u);
  EXPECT_EQ(internal::StepsOfFlight(DropOf(0u, 31u, 1u, 0u)), 62u);
}

/*!
 * Test that a drop just shot up lies at the bottom in the one of the middle
 * 2 x 2 voxels on its side of the central axis, for a direction into each
 * quarter.
 */
TEST(FountainDropTest, StartsOnItsSideOfTheMiddleOfTheBottom) {
  Voxel const toward_x_and_y{internal::PositionOf(DropOf(32u, 24u, 1u, 0u))};
  Voxel const toward_y{internal::PositionOf(DropOf(96u, 24u, 1u, 0u))};
  Voxel const toward_neither{internal::PositionOf(DropOf(160u, 24u, 1u, 0u))};
  Voxel const toward_x{internal::PositionOf(DropOf(224u, 24u, 1u, 0u))};

  EXPECT_EQ(toward_x_and_y.x, 4u);
  EXPECT_EQ(toward_x_and_y.y, 4u);
  EXPECT_EQ(toward_y.x, 3u);
  EXPECT_EQ(toward_y.y, 4u);
  EXPECT_EQ(toward_neither.x, 3u);
  EXPECT_EQ(toward_neither.y, 3u);
  EXPECT_EQ(toward_x.x, 4u);
  EXPECT_EQ(toward_x.y, 3u);
  EXPECT_EQ(toward_x_and_y.z, 0u);
}

/*!
 * Test that a drop shot up just below an axis starts on its side of it: at
 * angle 129 its sine is -3, which puts it 32 * 3 / 127 of a part below the
 * x axis, so in row 3 of y, not 4.
 */
TEST(FountainDropTest, StartsBelowTheAxisWhenJustBelowIt) {
  Voxel const just_below{internal::PositionOf(DropOf(129u, 24u, 1u, 0u))};

  EXPECT_EQ(just_below.x, 3u);
  EXPECT_EQ(just_below.y, 3u);
}

/*!
 * Test that the fastest drop rises to the top layer at the middle of its
 * flight, and the slowest to layer 4: 465 and 276 parts of 64.
 */
TEST(FountainDropTest, RisesToLayerFourToSeven) {
  EXPECT_EQ(internal::PositionOf(DropOf(0u, 31u, 1u, 30u)).z, 7u);
  EXPECT_EQ(internal::PositionOf(DropOf(0u, 31u, 1u, 31u)).z, 7u);
  EXPECT_EQ(internal::PositionOf(DropOf(0u, 24u, 1u, 23u)).z, 4u);
}

/*!
 * Test that a drop falls as it rose, on a parabola: shot up at 27 parts a
 * step, it is at the same layer 5 and 48 steps after, 10 and 43, and 26 and
 * 27, at the top of its flight of 54.
 */
TEST(FountainDropTest, FallsAsItRose) {
  uint8_t const rising_low{internal::PositionOf(DropOf(0u, 27u, 2u, 5u)).z};
  uint8_t const rising_high{internal::PositionOf(DropOf(0u, 27u, 2u, 10u)).z};
  uint8_t const top{internal::PositionOf(DropOf(0u, 27u, 2u, 26u)).z};
  uint8_t const past_top{internal::PositionOf(DropOf(0u, 27u, 2u, 27u)).z};
  uint8_t const falling_high{internal::PositionOf(DropOf(0u, 27u, 2u, 43u)).z};
  uint8_t const falling_low{internal::PositionOf(DropOf(0u, 27u, 2u, 48u)).z};

  EXPECT_EQ(rising_low, 1u);
  EXPECT_EQ(rising_high, 3u);
  EXPECT_EQ(top, 5u);
  EXPECT_EQ(past_top, 5u);
  EXPECT_EQ(falling_high, 3u);
  EXPECT_EQ(falling_low, 1u);
}

/*!
 * Test that the widest drop lands at the bottom at the cube's wall, along x
 * either way, with y in the middle.
 */
TEST(FountainDropTest, LandsAtTheWallAtTheWidest) {
  Voxel const toward_x{internal::PositionOf(DropOf(0u, 31u, 3u, 61u))};
  Voxel const away_from_x{internal::PositionOf(DropOf(128u, 31u, 3u, 61u))};

  EXPECT_EQ(toward_x.x, 7u);
  EXPECT_EQ(toward_x.y, 4u);
  EXPECT_EQ(toward_x.z, 0u);
  EXPECT_EQ(away_from_x.x, 0u);
  EXPECT_EQ(away_from_x.y, 4u);
  EXPECT_EQ(away_from_x.z, 0u);
}

/*!
 * Test that the narrowest drop lands a voxel out of the middle of the bottom:
 * 79 parts from the central axis.
 */
TEST(FountainDropTest, LandsAVoxelOutAtTheNarrowest) {
  Voxel const toward_x{internal::PositionOf(DropOf(0u, 24u, 1u, 47u))};

  EXPECT_EQ(toward_x.x, 5u);
  EXPECT_EQ(toward_x.z, 0u);
}

/*!
 * Test that a drop in flight is a step older a step later, and keeps its
 * direction and speeds.
 */
TEST(FountainDropTest, GrowsAStepOlderInFlight) {
  internal::FountainDrop const flown{
      internal::Flown(DropOf(10u, 24u, 2u, 46u))};

  EXPECT_EQ(flown.age, 47u);
  EXPECT_EQ(flown.angle, 10u);
  EXPECT_EQ(flown.rise, 24u);
  EXPECT_EQ(flown.spread, 2u);
}

/*!
 * Test that Fountain has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST_F(FountainTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Fountain>::kValue,
                "Fountain is an animation a Player can play");
}

/*!
 * Test that a frame lit in full is dark before the first step, which shoots
 * up the first drop.
 */
TEST_F(FountainTest, ShowsNothingAtFirst) {
  Fountain const fountain;
  Frame frame;
  frame.SetVoxels();

  fountain.Draw(frame);

  EXPECT_EQ(CountLit(frame), 0u);
}

/*!
 * Test that a drop back on the bottom, at its last step of 48, is shot up
 * anew at once: the step after, it flies again, new in the middle of the
 * bottom, rather than waiting.
 */
TEST_F(FountainTest, ShootsUpADropAnewAtOnceOnceItLands) {
  internal::FountainDrop const flown{
      internal::Flown(DropOf(10u, 24u, 2u, 47u))};

  EXPECT_GE(flown.rise, 24u);
  EXPECT_EQ(flown.age, 0u);
  EXPECT_TRUE(IsInTheMiddleOfTheBottom(internal::PositionOf(flown)));
}

/*!
 * Test that of 200 drops shot up anew, the speeds upward take each of 24 to
 * 31 parts a step and no other.
 */
TEST_F(FountainTest, ShootsUpAt24To31PartsAStep) {
  uint32_t const rises{RisesShotUp(200u)};

  EXPECT_EQ(rises, 0xFF000000u);
}

/*!
 * Test that of 200 drops shot up anew, the speeds outward take each of 1 to 3
 * parts a step and no other.
 */
TEST_F(FountainTest, ShootsUpOutwardAt1To3PartsAStep) {
  uint8_t const spreads{SpreadsShotUp(200u)};

  EXPECT_EQ(spreads, 0x0Eu);
}

/*!
 * Test that the first step shoots up a drop from the middle of the bottom.
 */
TEST_F(FountainTest, ShootsUpTheFirstDropFromTheMiddleOfTheBottom) {
  Fountain fountain;
  StepBy(fountain, 1u);
  Frame frame;

  fountain.Draw(frame);

  std::vector<Voxel> const lit{LitVoxels(frame)};
  ASSERT_EQ(lit.size(), 1u);
  EXPECT_TRUE(IsInTheMiddleOfTheBottom(lit[0]));
}

/*!
 * Test that the first drop flies alone for the first seven steps.
 */
TEST_F(FountainTest, LetsTheFirstDropFlyAloneForSevenSteps) {
  Fountain fountain;
  StepBy(fountain, 7u);
  Frame frame;

  fountain.Draw(frame);

  EXPECT_EQ(CountLit(frame), 1u);
}

/*!
 * Test that the eighth step shoots up the second drop from the middle of the
 * bottom, 140 ms after the first.
 */
TEST_F(FountainTest, ShootsUpTheSecondDropAtTheEighthStep) {
  Fountain fountain;
  StepBy(fountain, 8u);
  Frame frame;

  fountain.Draw(frame);

  std::vector<Voxel> const lit{LitVoxels(frame)};
  ASSERT_EQ(lit.size(), 2u);
  EXPECT_TRUE(IsInTheMiddleOfTheBottom(lit[0]));
}

/*!
 * Test that over 3000 steps, a minute, no more than the eight drops are lit
 * at once.
 */
TEST_F(FountainTest, KeepsAtMostEightDropsInTheAir) {
  Fountain fountain;

  LitCounts const counts{FewestAndMostLitOver(fountain, 3000u)};

  EXPECT_EQ(counts.most, 8u);
}

/*!
 * Test that over 3000 steps the frame is never dark once the first drop is
 * shot up, as a drop that lands is shot up anew.
 */
TEST_F(FountainTest, IsNeverDarkOnceStarted) {
  Fountain fountain;

  LitCounts const counts{FewestAndMostLitOver(fountain, 3000u)};

  EXPECT_EQ(counts.fewest, 1u);
}

/*!
 * Test that over 3000 steps the drops reach every layer, the top one among
 * them.
 */
TEST_F(FountainTest, ReachesEveryLayer) {
  Fountain fountain;

  uint8_t const layers{LayersLitOver(fountain, 3000u)};

  EXPECT_EQ(layers, 0xFFu);
}

/*!
 * Test that over 3000 steps the drops come down outside the middle of the
 * bottom on every side: at the bottom, both to either side of x and of y.
 */
TEST_F(FountainTest, ComesDownOutwardOnEverySide) {
  Fountain fountain;

  Sides const sides{SidesOfTheBottomLitOver(fountain, 3000u)};

  EXPECT_TRUE(sides.below_x);
  EXPECT_TRUE(sides.above_x);
  EXPECT_TRUE(sides.below_y);
  EXPECT_TRUE(sides.above_y);
}

/*!
 * Test that the fountain is never done, also where the compiler computes it.
 */
TEST_F(FountainTest, IsNeverDone) {
  static_assert(!Fountain::IsDone(), "a fountain plays on");
  EXPECT_FALSE(Fountain::IsDone());
}

/*!
 * Test that a step takes 20 ms where it is made with no time of its own.
 */
TEST_F(FountainTest, StepsEach20Milliseconds) {
  Fountain const effect{};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 20u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(FountainTest, StepsEachTimeItIsMadeWith) {
  Fountain const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
