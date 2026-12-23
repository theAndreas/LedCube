// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/LifeHistory.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/LifeHistoryFixture.h"
#include "test/support/frames.h"

namespace ledcube {
namespace {

/*!
 * Test that a cell has eight neighbours where all live, in the middle and in
 * a corner, whose neighbours wrap around the edges.
 */
TEST(LifeTest, CountsTheEightAround) {
  internal::Generation const full{LifeFull()};

  EXPECT_EQ(internal::NeighboursOf(full, 3u, 4u), 8u);
  EXPECT_EQ(internal::NeighboursOf(full, 0u, 0u), 8u);
}

/*!
 * Test that a living cell is not its own neighbour: alone, it has none, and
 * the cell beside it one.
 */
TEST(LifeTest, CountsNotTheCellItself) {
  internal::Generation const alone{LifeWith({{3u, 3u}})};

  EXPECT_EQ(internal::NeighboursOf(alone, 3u, 3u), 0u);
  EXPECT_EQ(internal::NeighboursOf(alone, 2u, 2u), 1u);
}

/*!
 * Test that the neighbours wrap around the edges: the cell at 0, 0 has those
 * at 7, 7, at 7, 0 and at 0, 7.
 */
TEST(LifeTest, WrapsTheNeighboursAroundTheEdges) {
  internal::Generation const corners{LifeWith({{7u, 7u}, {7u, 0u}, {0u, 7u}})};

  EXPECT_EQ(internal::NeighboursOf(corners, 0u, 0u), 3u);
}

/*!
 * Test that a row of three turns into a column of three: the middle lives
 * on with 2, the ends die with 1, and the cells beside the middle are born
 * with 3.
 */
TEST(LifeTest, TurnsARowOfThreeIntoAColumn) {
  internal::Generation const row{LifeWith({{2u, 3u}, {3u, 3u}, {4u, 3u}})};

  internal::Generation const next{internal::Next(row)};

  EXPECT_EQ(next, LifeWith({{3u, 2u}, {3u, 3u}, {3u, 4u}}));
}

/*!
 * Test that a block of 2 x 2 stays as it is, each cell living on with 3.
 */
TEST(LifeTest, KeepsABlock) {
  internal::Generation const block{
      LifeWith({{2u, 2u}, {3u, 2u}, {2u, 3u}, {3u, 3u}})};

  EXPECT_EQ(internal::Next(block), block);
}

/*!
 * Test that a cell with four neighbours dies: the middle of a plus.
 */
TEST(LifeTest, DiesOfOvercrowding) {
  internal::Generation const plus{
      LifeWith({{3u, 3u}, {2u, 3u}, {4u, 3u}, {3u, 2u}, {3u, 4u}})};

  internal::Generation const next{internal::Next(plus)};

  EXPECT_FALSE(IsAlive(next, 3u, 3u));
}

/*!
 * Test that a cell lives in the next generation by Conway's rule B3/S23, for
 * each count of living neighbours, 0 to 8: a dead one is born with 3, a
 * living one lives on with 2 or 3, and any other is dead.
 */
TEST_P(LifeRuleTest, LivesByConwaysRule) {
  LifeRule const rule{GetParam()};
  internal::Generation const now{LifeAround(rule.alive, rule.neighbours)};

  internal::Generation const next{internal::Next(now)};

  EXPECT_EQ(IsAlive(next, 3u, 3u), rule.lives);
}

INSTANTIATE_TEST_SUITE_P(
    Counts, LifeRuleTest,
    ::testing::Values(LifeRule{false, 0u, false}, LifeRule{false, 1u, false},
                      LifeRule{false, 2u, false}, LifeRule{false, 3u, true},
                      LifeRule{false, 4u, false}, LifeRule{false, 5u, false},
                      LifeRule{false, 6u, false}, LifeRule{false, 7u, false},
                      LifeRule{false, 8u, false}, LifeRule{true, 0u, false},
                      LifeRule{true, 1u, false}, LifeRule{true, 2u, true},
                      LifeRule{true, 3u, true}, LifeRule{true, 4u, false},
                      LifeRule{true, 5u, false}, LifeRule{true, 6u, false},
                      LifeRule{true, 7u, false}, LifeRule{true, 8u, false}));

/*!
 * Test that a glider flies a cell along x and y in four generations, across
 * the edges at 7, as they wrap around.
 */
TEST(LifeTest, FliesAGliderAcrossTheEdges) {
  internal::Generation const glider{GliderAt(6u, 6u)};

  EXPECT_EQ(NextBy(glider, 4u), GliderAt(7u, 7u));
  EXPECT_EQ(NextBy(glider, 8u), GliderAt(0u, 0u));
}

/*!
 * Test that a glider is back where it started after 32 generations, once
 * around the 8 cells of the torus.
 */
TEST(LifeTest, FliesAGliderAroundTheTorus) {
  internal::Generation const glider{GliderAt(2u, 5u)};

  EXPECT_EQ(NextBy(glider, 32u), glider);
}

/*!
 * Test that of 100 generations of chance some one cell in three lives, 2133
 * of 6400, and each cell lives in some.
 */
TEST_F(LifeHistoryTest, LivesAtOneCellInThreeOfChance) {
  LifeSoups const soups{LifeSoupsOf(100u)};

  EXPECT_GT(soups.living, 1980u);
  EXPECT_LT(soups.living, 2290u);
  EXPECT_EQ(soups.ever, LifeFull());
}

/*!
 * Test that the generation that follows is the next by the rule where life
 * goes on: a row of three after a block turns into a column.
 */
TEST_F(LifeHistoryTest, FollowsWithTheNextGeneration) {
  internal::Generation const row{LifeWith({{2u, 3u}, {3u, 3u}, {4u, 3u}})};
  internal::Generation const block{
      LifeWith({{5u, 5u}, {6u, 5u}, {5u, 6u}, {6u, 6u}})};

  internal::Generation const following{internal::Following(row, block)};

  EXPECT_EQ(following, LifeWith({{3u, 2u}, {3u, 3u}, {3u, 4u}}));
}

/*!
 * Test that life that dies out is followed by the empty generation, so that
 * a dark layer shows where it ended.
 */
TEST_F(LifeHistoryTest, LetsLifeDieOut) {
  internal::Generation const alone{LifeWith({{3u, 3u}})};
  internal::Generation const pair{LifeWith({{3u, 3u}, {4u, 3u}})};

  internal::Generation const following{internal::Following(alone, pair)};

  EXPECT_EQ(LivingCells(following), 0u);
}

/*!
 * Test that a block, which stands still, is followed by a generation of
 * chance rather than by itself.
 */
TEST_F(LifeHistoryTest, StartsAnewWhereLifeStandsStill) {
  internal::Generation const block{
      LifeWith({{2u, 2u}, {3u, 2u}, {2u, 3u}, {3u, 3u}})};

  internal::Generation const following{
      internal::Following(block, LifeWith({}))};

  EXPECT_NE(following, block);
  EXPECT_GT(LivingCells(following), 0u);
}

/*!
 * Test that a row of three after a column, which turns back and forth, is
 * followed by a generation of chance rather than by the column again.
 */
TEST_F(LifeHistoryTest, StartsAnewWhereLifeTurnsBackAndForth) {
  internal::Generation const row{LifeWith({{2u, 3u}, {3u, 3u}, {4u, 3u}})};
  internal::Generation const column{LifeWith({{3u, 2u}, {3u, 3u}, {3u, 4u}})};

  internal::Generation const following{internal::Following(row, column)};

  EXPECT_NE(following, column);
  EXPECT_NE(following, row);
  EXPECT_GT(LivingCells(following), 0u);
}

/*!
 * Test that the empty generation, once life has died out, is followed by a
 * generation of chance.
 */
TEST_F(LifeHistoryTest, StartsAnewOnceLifeHasDiedOut) {
  internal::Generation const following{
      internal::Following(LifeWith({}), LifeWith({{3u, 3u}}))};

  EXPECT_GT(LivingCells(following), 0u);
}

/*!
 * Test that LifeHistory has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST_F(LifeHistoryTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<LifeHistory>::kValue,
                "LifeHistory is an animation a Player can play");
}

/*!
 * Test that a frame lit in full is dark before the first step, which lays
 * the first generation.
 */
TEST_F(LifeHistoryTest, ShowsNothingAtFirst) {
  LifeHistory const life;
  Frame frame;
  frame.SetVoxels();

  life.Draw(frame);

  EXPECT_EQ(CountLit(frame), 0u);
}

/*!
 * Test that the first step lays a generation of chance in the bottom layer
 * alone.
 */
TEST_F(LifeHistoryTest, LaysAGenerationOfChanceAtTheFirstStep) {
  LifeHistory life;
  Frame frame;

  life.Step();
  life.Draw(frame);

  EXPECT_EQ(LitLayers(frame), 0x01u);
  EXPECT_GT(CountLit(frame), 0u);
}

/*!
 * Test that over 500 steps each lets the generations rise a layer, the one
 * at the top leaving the cube.
 */
TEST_F(LifeHistoryTest, LetsThePastRiseALayerAStep) {
  LifeHistory life;

  LifeRun const run{LifeRunOver(life, 500u)};

  EXPECT_EQ(run.not_risen, 0u);
}

/*!
 * Test that over 500 steps the bottom layer shows the next generation by the
 * rule, and one of chance where that stands still, which it does now and
 * then.
 */
TEST_F(LifeHistoryTest, LaysTheNextGenerationInTheBottomLayer) {
  LifeHistory life;

  LifeRun const run{LifeRunOver(life, 500u)};

  EXPECT_EQ(run.not_by_the_rule, 0u);
  EXPECT_GT(run.anew, 0u);
}

/*!
 * Test that life is never done, also where the compiler asks.
 */
TEST_F(LifeHistoryTest, IsNeverDone) {
  static_assert(!LifeHistory::IsDone(), "never done");
  EXPECT_FALSE(LifeHistory::IsDone());
}

/*!
 * Test that a step takes 150 ms where it is made with no time of its own.
 */
TEST_F(LifeHistoryTest, StepsEach150Milliseconds) {
  LifeHistory const effect{};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 150u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(LifeHistoryTest, StepsEachTimeItIsMadeWith) {
  LifeHistory const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
