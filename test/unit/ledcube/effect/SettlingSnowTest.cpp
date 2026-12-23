// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/SettlingSnow.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include <limits>
#include <string>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/SettlingSnowFixture.h"
#include "test/support/frames.h"

namespace ledcube {
namespace {

/*!
 * Test that a pile no flake has landed on is empty, not full, and 0 high in
 * every column.
 */
TEST(SnowPileTest, IsEmptyAtFirst) {
  internal::SnowPile const pile{};

  EXPECT_TRUE(pile.IsEmpty());
  EXPECT_FALSE(pile.IsFull());
  EXPECT_EQ(pile.HeightOf(0u), 0u);
  EXPECT_EQ(pile.HeightOf(63u), 0u);
}

/*!
 * Test that each flake heaped on a column raises it a layer, and leaves the
 * columns beside it, those that share its byte among them, as they were.
 */
TEST(SnowPileTest, RisesALayerAFlake) {
  internal::SnowPile pile{};

  HeapBy(pile, Flakes{9u, 3u});
  HeapBy(pile, Flakes{8u, 5u});

  EXPECT_EQ(pile.HeightOf(8u), 5u);
  EXPECT_EQ(pile.HeightOf(9u), 3u);
  EXPECT_EQ(pile.HeightOf(10u), 0u);
  EXPECT_FALSE(pile.IsEmpty());
}

/*!
 * Test that a column stays 8 high, the cube's height, however many flakes
 * land on it.
 */
TEST(SnowPileTest, StaysAtTheTopOnceFull) {
  internal::SnowPile pile{};

  HeapBy(pile, Flakes{1u, 10u});

  EXPECT_EQ(pile.HeightOf(1u), 8u);
  EXPECT_EQ(pile.HeightOf(0u), 0u);
}

/*!
 * Test that the pile is full once every column is 8 high, and not while one
 * of them is lower.
 *
 * - Every column full but one, which is empty: not full.
 * - That one heaped 8 high too: full.
 */
TEST(SnowPileTest, IsFullOnceEveryColumnIs) {
  internal::SnowPile pile{FullBut(37u)};
  bool const full_but_one{pile.IsFull()};

  HeapBy(pile, Flakes{37u, kLedsPerSide});

  EXPECT_FALSE(full_but_one);
  EXPECT_TRUE(pile.IsFull());
}

/*!
 * Test that sinking lowers each column a layer and leaves an empty one
 * empty, until the pile is empty.
 *
 * - Columns 20 and 21 heaped 2 and 1 high, 22 empty.
 * - Sunk once: 1, 0 and 0.
 * - Sunk again: the pile is empty.
 */
TEST(SnowPileTest, SinksEachColumnALayer) {
  internal::SnowPile pile{};
  HeapBy(pile, Flakes{20u, 2u});
  HeapBy(pile, Flakes{21u, 1u});

  pile.Sink();
  uint8_t const once_20{pile.HeightOf(20u)};
  uint8_t const once_21{pile.HeightOf(21u)};
  uint8_t const once_22{pile.HeightOf(22u)};
  pile.Sink();

  EXPECT_EQ(once_20, 1u);
  EXPECT_EQ(once_21, 0u);
  EXPECT_EQ(once_22, 0u);
  EXPECT_TRUE(pile.IsEmpty());
}

/*!
 * Test that a flake the wind does not drift falls a layer straight down.
 */
TEST(SnowFlakeTest, FallsALayerStraight) {
  internal::SnowPile pile{};

  internal::Flake const fallen{
      internal::Fallen({ColumnOf(1u, 1u), 5u}, kWindToPlusX, false, pile)};

  EXPECT_EQ(fallen.column, ColumnOf(1u, 1u));
  EXPECT_EQ(fallen.height, 4u);
}

/*!
 * Test that a flake the wind drifts falls a layer and a voxel aside, in the
 * direction of each of the four winds.
 */
TEST(SnowFlakeTest, DriftsAVoxelWithTheWind) {
  internal::SnowPile pile{};
  internal::Flake const flake{ColumnOf(3u, 3u), 5u};

  internal::Flake const to_plus_x{
      internal::Fallen(flake, kWindToPlusX, true, pile)};
  internal::Flake const to_minus_x{
      internal::Fallen(flake, kWindToMinusX, true, pile)};
  internal::Flake const to_plus_y{
      internal::Fallen(flake, kWindToPlusY, true, pile)};
  internal::Flake const to_minus_y{
      internal::Fallen(flake, kWindToMinusY, true, pile)};

  EXPECT_EQ(to_plus_x.column, ColumnOf(4u, 3u));
  EXPECT_EQ(to_minus_x.column, ColumnOf(2u, 3u));
  EXPECT_EQ(to_plus_y.column, ColumnOf(3u, 4u));
  EXPECT_EQ(to_minus_y.column, ColumnOf(3u, 2u));
  EXPECT_EQ(to_plus_x.height, 4u);
}

/*!
 * Test that a flake at a wall falls straight down where the wind would drift
 * it through the wall, at each of the four walls.
 */
TEST(SnowFlakeTest, FallsStraightAtTheWall) {
  internal::SnowPile pile{};

  internal::Flake const at_plus_x{
      internal::Fallen({ColumnOf(7u, 2u), 5u}, kWindToPlusX, true, pile)};
  internal::Flake const at_minus_x{
      internal::Fallen({ColumnOf(0u, 2u), 5u}, kWindToMinusX, true, pile)};
  internal::Flake const at_plus_y{
      internal::Fallen({ColumnOf(2u, 7u), 5u}, kWindToPlusY, true, pile)};
  internal::Flake const at_minus_y{
      internal::Fallen({ColumnOf(2u, 0u), 5u}, kWindToMinusY, true, pile)};

  EXPECT_EQ(at_plus_x.column, ColumnOf(7u, 2u));
  EXPECT_EQ(at_minus_x.column, ColumnOf(0u, 2u));
  EXPECT_EQ(at_plus_y.column, ColumnOf(2u, 7u));
  EXPECT_EQ(at_minus_y.column, ColumnOf(2u, 0u));
  EXPECT_EQ(at_plus_x.height, 4u);
}

/*!
 * Test that a flake falls straight down where the voxel it would drift to
 * is snow, and drifts where the snow aside lies just below it.
 */
TEST(SnowFlakeTest, DriftsOnlyWhereTheSnowAsideLeavesRoom) {
  internal::SnowPile pile{};
  HeapBy(pile, Flakes{ColumnOf(4u, 3u), 5u});
  HeapBy(pile, Flakes{ColumnOf(2u, 3u), 4u});

  internal::Flake const blocked{
      internal::Fallen({ColumnOf(3u, 3u), 5u}, kWindToPlusX, true, pile)};
  internal::Flake const drifted{
      internal::Fallen({ColumnOf(3u, 3u), 5u}, kWindToMinusX, true, pile)};

  EXPECT_EQ(blocked.column, ColumnOf(3u, 3u));
  EXPECT_EQ(blocked.height, 4u);
  EXPECT_EQ(drifted.column, ColumnOf(2u, 3u));
  EXPECT_EQ(drifted.height, 4u);
}

/*!
 * Test that a flake on the bottom lands: its column is a layer high, and the
 * flake comes anew above the cube.
 */
TEST_F(SettlingSnowTest, LandsOnTheBottom) {
  internal::SnowPile pile{};

  internal::Flake const anew{
      internal::Fallen({ColumnOf(5u, 6u), 0u}, kWindToPlusX, false, pile)};

  EXPECT_EQ(pile.HeightOf(ColumnOf(5u, 6u)), 1u);
  EXPECT_GE(anew.height, kLedsPerSide);
}

/*!
 * Test that a flake right above the snow lands on it, even where the wind
 * would drift it to a lower column, as it lies on the snow already.
 */
TEST_F(SettlingSnowTest, LandsOnTheSnow) {
  internal::SnowPile pile{};
  HeapBy(pile, Flakes{ColumnOf(5u, 6u), 3u});

  internal::Flake const anew{
      internal::Fallen({ColumnOf(5u, 6u), 3u}, kWindToPlusX, true, pile)};

  EXPECT_EQ(pile.HeightOf(ColumnOf(5u, 6u)), 4u);
  EXPECT_EQ(pile.HeightOf(ColumnOf(6u, 6u)), 0u);
  EXPECT_GE(anew.height, kLedsPerSide);
}

/*!
 * Test that a flake just above the cube comes in at the top layer above a
 * column that is not full.
 */
TEST_F(SettlingSnowTest, ComesInAtTheTop) {
  internal::SnowPile pile{};

  internal::Flake const in{
      internal::Fallen({ColumnOf(5u, 6u), 8u}, kWindToPlusX, false, pile)};

  EXPECT_EQ(in.column, ColumnOf(5u, 6u));
  EXPECT_EQ(in.height, 7u);
}

/*!
 * Test that a flake just above a full column comes above another column of
 * chance rather than in, and lays nothing on the pile; once above the one
 * column not full, it comes in there.
 */
TEST_F(SettlingSnowTest, ComesInOnlyAboveAColumnNotFull) {
  internal::SnowPile pile{FullBut(ColumnOf(2u, 2u))};

  ComeIn const come_in{ComingIn({ColumnOf(0u, 0u), kLedsPerSide}, pile, 1000u)};

  EXPECT_GT(come_in.steps_above, 1u);
  EXPECT_LT(come_in.steps_above, 1000u);
  EXPECT_EQ(come_in.flake.column, ColumnOf(2u, 2u));
  EXPECT_EQ(come_in.flake.height, 7u);
  EXPECT_FALSE(pile.IsFull());
}

/*!
 * Test that a flake waiting above the cube comes a step nearer, in its
 * column, though the wind would drift it.
 */
TEST_F(SettlingSnowTest, WaitsAboveTheCubeOutOfTheWind) {
  internal::SnowPile pile{};

  internal::Flake const nearer{
      internal::Fallen({ColumnOf(3u, 3u), 10u}, kWindToPlusX, true, pile)};

  EXPECT_EQ(nearer.column, ColumnOf(3u, 3u));
  EXPECT_EQ(nearer.height, 9u);
}

/*!
 * Test that of 400 flakes that come anew, the heights take each of 8 to 11,
 * so that each waits 0 to 3 steps above the cube, and the columns each of
 * the 64.
 */
TEST_F(SettlingSnowTest, ComesAnewAboveAColumnOfChance) {
  CameAnew const anew{ComingAnew(400u)};

  EXPECT_EQ(anew.heights, 0x0F00u);
  EXPECT_EQ(anew.columns, std::numeric_limits<uint64_t>::max());
}

/*!
 * Test that over 1000 steps a wind turns now and then, some 23 times as it
 * turns at one step in 32 and keeps its direction at one turn in four, and
 * blows in each of the four directions.
 */
TEST_F(SettlingSnowTest, TurnsTheWindNowAndThen) {
  Turns const turns{TurningOver(1000u)};

  EXPECT_GE(turns.count, 10u);
  EXPECT_LE(turns.count, 40u);
  EXPECT_EQ(turns.directions, 0x0Fu);
}

/*!
 * Test that the flakes fall from the lowest up, so that one resting on a
 * flake that lands lands on it, rather than falling into the snow.
 *
 * - Column x 0, y 1 is 6 high, a flake in it at 6 and the one before it in
 *   the flakes at 7 above it, the others waiting above the cube; the wind
 *   blows against the wall, so that neither drifts.
 * - A step later both have landed: the column is full.
 */
TEST_F(SettlingSnowTest, LetsTheLowestFallFirst) {
  internal::SnowPile pile{};
  HeapBy(pile, Flakes{ColumnOf(0u, 1u), 6u});
  internal::SnowFlakes flakes{AllWaitingAbove()};
  flakes[0] = internal::Flake{ColumnOf(0u, 1u), 7u};
  flakes[1] = internal::Flake{ColumnOf(0u, 1u), 6u};

  internal::LetFall(flakes, kWindToMinusX, pile);

  EXPECT_EQ(pile.HeightOf(ColumnOf(0u, 1u)), 8u);
  EXPECT_GE(flakes[0].height, kLedsPerSide);
  EXPECT_GE(flakes[1].height, kLedsPerSide);
}

/*!
 * Test that the one wind drifts all flakes alike: of 16 in the open top
 * layer, each falls a layer, some a voxel toward +y with the wind, the
 * others straight down, none another way.
 */
TEST_F(SettlingSnowTest, DriftsAllFlakesWithTheOneWind) {
  internal::SnowPile pile{};
  internal::SnowFlakes flakes{InTheOpen()};

  internal::LetFall(flakes, kWindToPlusY, pile);

  Drifts const drifts{DriftsFromTheOpen(flakes, kLedsPerSide)};
  EXPECT_GT(drifts.with_the_wind, 0u);
  EXPECT_GT(drifts.straight, 0u);
  EXPECT_EQ(drifts.otherwise, 0u);
}

/*!
 * Test that SettlingSnow has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST_F(SettlingSnowTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<SettlingSnow>::kValue,
                "SettlingSnow is an animation a Player can play");
}

/*!
 * Test that a frame lit in full is dark before the first step, and that the
 * snow is not done.
 */
TEST_F(SettlingSnowTest, ShowsNothingAtFirst) {
  SettlingSnow const snow;
  Frame frame;
  frame.SetVoxels();

  snow.Draw(frame);

  EXPECT_EQ(CountLit(frame), 0u);
  EXPECT_FALSE(snow.IsDone());
}

/*!
 * Test that the first flakes come in at the top layer at the second step, as
 * the first puts them above the cube.
 */
TEST_F(SettlingSnowTest, LetsTheFirstFlakesInAtTheTop) {
  SettlingSnow snow;
  StepBy(snow, 2u);
  Frame frame;

  snow.Draw(frame);

  EXPECT_GT(CountLit(frame), 0u);
  EXPECT_EQ(LitLayers(frame), 0x80u);
}

/*!
 * Test that nothing falls through: a voxel of the bottom layer, once lit, is
 * lit at each step after, until the cube is full.
 */
TEST_F(SettlingSnowTest, KeepsWhatLandsOnTheBottom) {
  SettlingSnow snow;

  bool const kept{KeepsTheBottomLitUntilFull(snow, 1000u)};

  EXPECT_TRUE(kept);
}

/*!
 * Test that the snow fills the whole cube in 240 to 350 steps, 19.2 to 28 s,
 * for each of four seeds.
 */
TEST_P(SettlingSnowSeedTest, FillsTheCube) {
  SettlingSnow snow;

  uint16_t const steps{StepsUntilFull(snow, 1000u)};

  EXPECT_GE(steps, 240u);
  EXPECT_LE(steps, 350u);
}

INSTANTIATE_TEST_SUITE_P(Seeds, SettlingSnowSeedTest,
                         ::testing::Values(1u, 2u, 77u, 12345u),
                         [](::testing::TestParamInfo<uint32_t> const& seed) {
                           return "Seed" + std::to_string(seed.param);
                         });

/*!
 * Test that once the cube is full, the snow sinks a layer each 4 steps, the
 * top layer going dark first, and is done and dark after 8 layers.
 *
 * - Shown full: the flakes may light the last voxels a step before they
 *   land, so the top layer goes dark 4 or 5 steps later, 448 voxels left.
 * - 3 steps after: still 7 layers; 4 steps after: 6.
 * - 27 steps after the first layer sank: not done; 28: done and dark.
 */
TEST_F(SettlingSnowTest, SinksAwayALayerEachFourStepsOnceFull) {
  SettlingSnow snow;
  StepsUntilFull(snow, 1000u);
  Frame frame;

  uint16_t const steps_to_sink{StepsUntilTopLayerDark(snow, 100u)};
  snow.Draw(frame);
  uint8_t const layers_sunk_once{LitLayers(frame)};
  uint16_t const lit_sunk_once{CountLit(frame)};
  StepBy(snow, 3u);
  snow.Draw(frame);
  uint8_t const layers_3_later{LitLayers(frame)};
  snow.Step();
  snow.Draw(frame);
  uint8_t const layers_4_later{LitLayers(frame)};
  StepBy(snow, 23u);
  bool const done_27_later{snow.IsDone()};
  snow.Step();
  snow.Draw(frame);

  EXPECT_GE(steps_to_sink, 4u);
  EXPECT_LE(steps_to_sink, 5u);
  EXPECT_EQ(layers_sunk_once, 0x7Fu);
  EXPECT_EQ(lit_sunk_once, 448u);
  EXPECT_EQ(layers_3_later, 0x7Fu);
  EXPECT_EQ(layers_4_later, 0x3Fu);
  EXPECT_FALSE(done_27_later);
  EXPECT_TRUE(snow.IsDone());
  EXPECT_EQ(CountLit(frame), 0u);
}

/*!
 * Test that once done, the snow stays done and dark however long it is
 * stepped on.
 *
 * - Shown full, then 40 steps, more than the 33 it takes to sink: done.
 * - 600 steps more: still done, and dark.
 */
TEST_F(SettlingSnowTest, StaysDoneAndDark) {
  SettlingSnow snow;
  StepsUntilFull(snow, 1000u);
  StepBy(snow, 40u);
  bool const done_once_sunk{snow.IsDone()};

  StepBy(snow, 600u);
  Frame frame;
  snow.Draw(frame);

  EXPECT_TRUE(done_once_sunk);
  EXPECT_TRUE(snow.IsDone());
  EXPECT_EQ(CountLit(frame), 0u);
}

/*!
 * Test that the snow is not done while it snows, over its first 200 steps,
 * before the cube can be full.
 */
TEST_F(SettlingSnowTest, IsNotDoneWhileItSnows) {
  SettlingSnow snow;

  bool const done{IsDoneWithin(snow, 200u)};

  EXPECT_FALSE(done);
}

/*!
 * Test that a step takes 80 ms where it is made with no time of its own.
 */
TEST_F(SettlingSnowTest, StepsEach80Milliseconds) {
  SettlingSnow const effect{};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 80u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(SettlingSnowTest, StepsEachTimeItIsMadeWith) {
  SettlingSnow const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
