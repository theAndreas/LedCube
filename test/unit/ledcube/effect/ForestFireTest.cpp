// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/ForestFire.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include <set>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/ForestFireFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that ForestFire has the members a Player calls, of the types Animation.h
 * names, as the compiler checks.
 */
TEST_F(ForestFireTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<ForestFire>::value,
                "ForestFire is an animation a Player can play");
}

/*!
 * Test that trees come up on bare ground by chance: after 100 steps some of the
 * 64 cells have one, and not all, and none burns.
 */
TEST_F(ForestFireTest, GrowsTreesOnBareGround) {
  internal::Forest forest{};

  LiveOnBy(forest, 100u);

  EXPECT_GT(CountTrees(forest), 20u);
  EXPECT_LT(CountTrees(forest), 60u);
  EXPECT_EQ(CountBurning(forest), 0u);
}

/*!
 * Test that a tree grows no taller than four layers, however long it stands.
 */
TEST_F(ForestFireTest, GrowsNoTreeBeyondFourLayers) {
  internal::Forest forest{};
  forest[3u][3u] = 1u;

  LiveOnBy(forest, 1000u);

  EXPECT_EQ(forest[3u][3u], 4u);
}

/*!
 * Test that a tree alone burns down in ten steps and leaves bare ground.
 */
TEST_F(ForestFireTest, BurnsATreeDown) {
  internal::Forest forest{};
  forest[3u][3u] = internal::kSetOnFire;

  LiveOnBy(forest, 9u);
  bool const burns_before{internal::IsBurning(forest[3u][3u])};
  internal::LiveOn(forest);

  EXPECT_TRUE(burns_before);
  EXPECT_EQ(forest[3u][3u], 0u);
}

/*!
 * Test that the fire goes over to the trees at the four sides alone: a step
 * after a tree in the middle of a forest is set on fire, none on its diagonals
 * burns, whatever the chance, and within its ten steps one beside it does.
 */
TEST_F(ForestFireTest, SpreadsToTheTreesBeside) {
  internal::Forest forest{GrownForest()};
  forest[3u][3u] = internal::kSetOnFire;

  internal::LiveOn(forest);
  bool const on_a_diagonal{internal::IsBurning(forest[2u][2u]) ||
                           internal::IsBurning(forest[4u][4u])};
  LiveOnBy(forest, 8u);

  EXPECT_FALSE(on_a_diagonal);
  EXPECT_GT(CountBurning(forest), 1u);
}

/*!
 * Test that a fire eats its way through a whole forest from a corner to the one
 * opposite, and dies out: 300 steps later nothing burns, and few of the first
 * trees can stand.
 */
TEST_F(ForestFireTest, EatsItsWayThroughTheForest) {
  internal::Forest forest{GrownForest()};
  forest[0u][0u] = internal::kSetOnFire;

  bool reaches_the_end{false};
  for (uint8_t step{0u}; step < 80u; step++) {
    internal::LiveOn(forest);
    reaches_the_end = reaches_the_end || internal::IsBurning(forest[7u][7u]);
  }
  uint8_t const left{CountTrees(forest)};
  LiveOnBy(forest, 220u);

  EXPECT_TRUE(reaches_the_end);
  EXPECT_LT(left, 45u);
  EXPECT_EQ(CountBurning(forest), 0u);
}

/*!
 * Test that it starts with bare ground, dark.
 */
TEST_F(ForestFireTest, StartsBare) {
  EXPECT_EQ(CountLit(SeenAfter<ForestFire>(0u)), 0u);
}

/*!
 * Test that lightning strikes once the forest is dense, not before: at the
 * bolt, a whole column from the ground to the top, 50 trees or more stand.
 */
TEST_F(ForestFireTest, IsStruckOnceItIsDense) {
  ForestFire effect;
  Frame frame;

  uint16_t const steps{StepUntilABolt(effect)};
  effect.Draw(frame);

  EXPECT_GT(steps, 40u);
  EXPECT_LT(steps, 2000u);
  EXPECT_EQ(CountLitInLayer(frame, 7u), 1u);
  EXPECT_EQ(CountColumnsLighting(frame, 8u, 8u), 1u);
  EXPECT_GE(CountColumnsLighting(frame, 1u, 8u), 50u);
}

/*!
 * Test that a bolt is seen for three steps, and that the next comes only after
 * the fire is out and the forest dense again.
 */
TEST_F(ForestFireTest, IsStruckAgainAfterTheFire) {
  ForestFire effect;
  Frame third;
  Frame fourth;

  StepUntilABolt(effect);
  StepBy(effect, 2u);
  effect.Draw(third);
  effect.Step();
  effect.Draw(fourth);
  uint16_t const steps{StepUntilABolt(effect)};

  EXPECT_EQ(CountLitInLayer(third, 7u), 1u);
  EXPECT_EQ(CountLitInLayer(fourth, 7u), 0u);
  EXPECT_GT(steps, 40u);
  EXPECT_LT(steps, 2000u);
}

/*!
 * Test that the flames flicker: once its bolt is out, the tree struck burns for
 * seven steps more, by flames of two, three, four and five layers.
 */
TEST_F(ForestFireTest, Flickers) {
  ForestFire effect;
  Frame struck;
  StepUntilABolt(effect);
  effect.Draw(struck);
  StepBy(effect, 2u);

  std::set<uint8_t> const flames{SeenIn(effect, BoltIn(struck), 7u)};

  EXPECT_EQ(flames, (std::set<uint8_t>{0x03u, 0x07u, 0x0Fu, 0x1Fu}));
}

/*!
 * Test that the forest comes and goes: over 2000 steps, 2 min, it covers at
 * least 50 columns at some time, and after a fire less than half of that.
 */
TEST_F(ForestFireTest, ComesAndGoes) {
  ForestFire effect;
  StepUntilABolt(effect);

  ColumnRange const columns{ColumnsOver(effect, 2000u)};

  EXPECT_LT(columns.least, 22u);
  EXPECT_GE(columns.most, 50u);
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST_F(ForestFireTest, IsNeverDone) {
  ForestFire effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 100 steps in it draws the same on a frame with every voxel lit as
 * on a dark one.
 */
TEST_F(ForestFireTest, DarkensWhatTheFrameHeld) {
  ForestFire effect;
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
 * Test that a step takes 60 ms where it is made with no time of its own.
 */
TEST_F(ForestFireTest, StepsEach60Milliseconds) {
  ForestFire const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 60u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(ForestFireTest, StepsEachTimeItIsMadeWith) {
  ForestFire const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
