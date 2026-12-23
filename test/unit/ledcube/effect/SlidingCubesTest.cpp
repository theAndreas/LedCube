// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/SlidingCubes.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include <limits>
#include <string>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/SlidingCubesFixture.h"
#include "test/support/frames.h"

namespace ledcube {
namespace {

/*!
 * Test that the cell beside another is the one a cell on along each of the
 * six ways, and free where no cube lies there.
 */
TEST(CubeGridTest, FindsTheCellBesideEachWay) {
  internal::CubeGrid const grid{};
  uint8_t const middle{CellOf(1u, 1u, 1u)};

  internal::CellBeside const plus_x{
      internal::BesideOf(grid, middle, internal::Slide::kPlusX)};
  internal::CellBeside const minus_x{
      internal::BesideOf(grid, middle, internal::Slide::kMinusX)};
  internal::CellBeside const plus_y{
      internal::BesideOf(grid, middle, internal::Slide::kPlusY)};
  internal::CellBeside const minus_y{
      internal::BesideOf(grid, middle, internal::Slide::kMinusY)};
  internal::CellBeside const plus_z{
      internal::BesideOf(grid, middle, internal::Slide::kPlusZ)};
  internal::CellBeside const minus_z{
      internal::BesideOf(grid, middle, internal::Slide::kMinusZ)};

  EXPECT_EQ(plus_x.cell, CellOf(2u, 1u, 1u));
  EXPECT_EQ(minus_x.cell, CellOf(0u, 1u, 1u));
  EXPECT_EQ(plus_y.cell, CellOf(1u, 2u, 1u));
  EXPECT_EQ(minus_y.cell, CellOf(1u, 0u, 1u));
  EXPECT_EQ(plus_z.cell, CellOf(1u, 1u, 2u));
  EXPECT_EQ(minus_z.cell, CellOf(1u, 1u, 0u));
  EXPECT_TRUE(plus_x.free);
  EXPECT_TRUE(minus_z.free);
}

/*!
 * Test that the cell beside another is not free where a cube lies on it.
 */
TEST(CubeGridTest, FindsTheCellBesideTakenByACube) {
  internal::CubeGrid const grid{GridWith({CellOf(2u, 1u, 1u)})};

  internal::CellBeside const beside{
      internal::BesideOf(grid, CellOf(1u, 1u, 1u), internal::Slide::kPlusX)};

  EXPECT_FALSE(beside.free);
}

/*!
 * Test that there is no free cell beyond a wall, at each of the six walls.
 */
TEST(CubeGridTest, FindsNoCellBeyondTheWalls) {
  internal::CubeGrid const grid{};

  EXPECT_FALSE(
      internal::BesideOf(grid, CellOf(3u, 1u, 1u), internal::Slide::kPlusX)
          .free);
  EXPECT_FALSE(
      internal::BesideOf(grid, CellOf(0u, 1u, 1u), internal::Slide::kMinusX)
          .free);
  EXPECT_FALSE(
      internal::BesideOf(grid, CellOf(1u, 3u, 1u), internal::Slide::kPlusY)
          .free);
  EXPECT_FALSE(
      internal::BesideOf(grid, CellOf(1u, 0u, 1u), internal::Slide::kMinusY)
          .free);
  EXPECT_FALSE(
      internal::BesideOf(grid, CellOf(1u, 1u, 3u), internal::Slide::kPlusZ)
          .free);
  EXPECT_FALSE(
      internal::BesideOf(grid, CellOf(1u, 1u, 0u), internal::Slide::kMinusZ)
          .free);
}

/*!
 * Test that a cube sliding on moves half into the next cell at its first
 * voxel and into it whole at its second, where the grid moves it.
 *
 * - At cell 0, sliding +x on an otherwise empty grid.
 * - A voxel on: still on cell 0, a voxel moved, not resting.
 * - Two voxels on: on cell 1, which the grid holds, and cell 0 free.
 */
TEST(CubeSlideTest, MovesAVoxelAStep) {
  internal::CubeGrid grid{GridWith({0u})};

  internal::Sliding const half{
      internal::SlidOn(StartingAt(0u, internal::Slide::kPlusX), grid)};
  bool const on_0_at_half{grid[0u]};
  internal::Sliding const whole{internal::SlidOn(half, grid)};

  EXPECT_EQ(half.cell, 0u);
  EXPECT_EQ(half.voxels, 1u);
  EXPECT_FALSE(half.resting);
  EXPECT_TRUE(on_0_at_half);
  EXPECT_EQ(whole.cell, 1u);
  EXPECT_EQ(whole.voxels, 0u);
  EXPECT_FALSE(whole.resting);
  EXPECT_TRUE(grid[1u]);
  EXPECT_FALSE(grid[0u]);
}

/*!
 * Test that a cube slides on until the wall: from cell 0 along +x, it rests
 * on cell 3 after 6 voxels, and not before.
 */
TEST(CubeSlideTest, SlidesUntilTheWall) {
  internal::CubeGrid grid{GridWith({0u})};

  internal::Sliding const five{
      SlidOnBy(StartingAt(0u, internal::Slide::kPlusX), grid, 5u)};
  internal::Sliding const six{internal::SlidOn(five, grid)};

  EXPECT_FALSE(five.resting);
  EXPECT_EQ(six.cell, CellOf(3u, 0u, 0u));
  EXPECT_TRUE(six.resting);
  EXPECT_TRUE(grid[CellOf(3u, 0u, 0u)]);
  EXPECT_EQ(grid.count(), 1u);
}

/*!
 * Test that a cube slides on until another cube: from cell 0 along +z, with
 * a cube on z 3, it rests on z 2 after 4 voxels.
 */
TEST(CubeSlideTest, SlidesUntilAnotherCube) {
  internal::CubeGrid grid{GridWith({0u, CellOf(0u, 0u, 3u)})};

  internal::Sliding const four{
      SlidOnBy(StartingAt(0u, internal::Slide::kPlusZ), grid, 4u)};

  EXPECT_EQ(four.cell, CellOf(0u, 0u, 2u));
  EXPECT_TRUE(four.resting);
  EXPECT_TRUE(grid[CellOf(0u, 0u, 2u)]);
  EXPECT_TRUE(grid[CellOf(0u, 0u, 3u)]);
  EXPECT_EQ(grid.count(), 2u);
}

/*!
 * Test that of 50 grids of chance of 24 cubes, each holds 24, and together
 * they take each of the 64 cells.
 */
TEST_F(SlidingCubesTest, LaysTheCubesOnCellsOfChance) {
  GridsOfChance const made{Making50Grids(24u)};

  EXPECT_EQ(made.fewest, 24u);
  EXPECT_EQ(made.most, 24u);
  EXPECT_EQ(made.cells, std::numeric_limits<uint64_t>::max());
}

/*!
 * Test that a slide of chance takes a cube and a way it can slide, each
 * such at times: of the cubes on cells 0 and 1 side by side along x, the one
 * on 0 can slide +y and +z, the one on 1 +x, +y and +z.
 *
 * - The ways of the cube on 0 over 500 slides: +y and +z, bits 2 and 4.
 * - Of the cube on 1: +x, +y and +z, bits 0, 2 and 4.
 */
TEST_F(SlidingCubesTest, SlidesACubeAWayItCan) {
  internal::CubeGrid const grid{GridWith({0u, 1u})};

  WaysDrawn const of_0{WaysOf500Slides(grid, 0u)};
  WaysDrawn const of_1{WaysOf500Slides(grid, 1u)};

  EXPECT_EQ(of_0.ways, 0x14u);
  EXPECT_EQ(of_1.ways, 0x15u);
}

/*!
 * Test that a cube in the open slides each of the six ways at times, those
 * back along x, y and z as those on: alone on cell x 1, y 1, z 1, over 500
 * slides.
 */
TEST_F(SlidingCubesTest, SlidesEachOfTheSixWays) {
  internal::CubeGrid const grid{GridWith({CellOf(1u, 1u, 1u)})};

  WaysDrawn const drawn{WaysOf500Slides(grid, CellOf(1u, 1u, 1u))};

  EXPECT_EQ(drawn.ways, 0x3Fu);
  EXPECT_EQ(drawn.of_other_cells, 0u);
}

/*!
 * Test that SlidingCubes has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST_F(SlidingCubesTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<SlidingCubes>::kValue,
                "SlidingCubes is an animation a Player can play");
}

/*!
 * Test that a frame lit in full is dark before the first step, which lays
 * the cubes on their cells.
 */
TEST_F(SlidingCubesTest, ShowsNothingAtFirst) {
  SlidingCubes const cubes;
  Frame frame;
  frame.SetVoxels();

  cubes.Draw(frame);

  EXPECT_EQ(CountLit(frame), 0u);
  EXPECT_FALSE(cubes.IsDone());
}

/*!
 * Test that the first step shows the 24 cubes, 192 voxels.
 */
TEST_F(SlidingCubesTest, ShowsTheCubesAtTheFirstStep) {
  SlidingCubes cubes;
  Frame frame;

  cubes.Step();
  cubes.Draw(frame);

  EXPECT_EQ(CountLit(frame), 192u);
}

/*!
 * Test that until done, each step moves one cube a voxel, 4 voxels going
 * dark and 4 lit, and the 24 cubes keep their 192 voxels, as they never
 * overlap.
 */
TEST_F(SlidingCubesTest, MovesOneCubeAVoxelAStep) {
  SlidingCubes cubes;

  Played const played{PlayingUntilDone(cubes, 5000u)};

  EXPECT_EQ(played.steps_not_a_voxel_on, 0u);
  EXPECT_EQ(played.fewest_lit, 192u);
  EXPECT_EQ(played.most_lit, 192u);
}

/*!
 * Test that once done, the cubes rest: a step more shows what the last
 * showed.
 */
TEST_F(SlidingCubesTest, RestsOnceDone) {
  SlidingCubes cubes;
  PlayingUntilDone(cubes, 5000u);
  Frame done;
  cubes.Draw(done);
  Frame after;

  cubes.Step();
  cubes.Draw(after);

  EXPECT_TRUE(cubes.IsDone());
  EXPECT_EQ(CountDiffering(done, after), 0u);
}

/*!
 * Test that the cubes are done after 200 slides, as counted from the
 * frames, for each of four seeds.
 */
TEST_P(SlidingCubesSeedTest, IsDoneAfter200Slides) {
  SlidingCubes cubes;

  Played const played{PlayingUntilDone(cubes, 5000u)};

  EXPECT_EQ(played.slides, 200u);
}

/*!
 * Test that the 200 slides take 620 to 830 steps of 40 ms, 24.8 to 33.2 s,
 * for each of four seeds, as a slide takes 2 steps a cell.
 */
TEST_P(SlidingCubesSeedTest, IsDoneInSome25To33Seconds) {
  SlidingCubes cubes;

  Played const played{PlayingUntilDone(cubes, 5000u)};

  EXPECT_GE(played.steps, 620u);
  EXPECT_LE(played.steps, 830u);
}

INSTANTIATE_TEST_SUITE_P(Seeds, SlidingCubesSeedTest,
                         ::testing::Values(1u, 2u, 77u, 12345u),
                         [](::testing::TestParamInfo<uint32_t> const& seed) {
                           return "Seed" + std::to_string(seed.param);
                         });

/*!
 * Test that a step takes 40 ms where it is made with no time of its own.
 */
TEST_F(SlidingCubesTest, StepsEach40Milliseconds) {
  SlidingCubes const effect{};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 40u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(SlidingCubesTest, StepsEachTimeItIsMadeWith) {
  SlidingCubes const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
