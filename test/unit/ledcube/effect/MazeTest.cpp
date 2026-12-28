// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Maze.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "ledcube/effect/random.h"
#include "ledcube/effect/way.h"
#include "test/support/fixtures/unit/ledcube/effect/MazeFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that Maze has the members a Player calls, of the types Animation.h
 * names, as the compiler checks.
 */
TEST_F(MazeTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Maze>::value,
                "Maze is an animation a Player can play");
}

/*!
 * Test that the cells lie at 0, 2, 5 and 7 along each axis, and a voxel off
 * them along one axis alone is none.
 */
TEST_F(MazeTest, PutsItsCellsAt0And2And5And7) {
  static_assert(internal::IsCell(Voxel{0u, 2u, 5u}), "a cell");
  EXPECT_TRUE(internal::IsCell(Voxel{7u, 7u, 7u}));
  EXPECT_FALSE(internal::IsCell(Voxel{1u, 0u, 0u}));
  EXPECT_FALSE(internal::IsCell(Voxel{0u, 3u, 0u}));
  EXPECT_FALSE(internal::IsCell(Voxel{0u, 0u, 4u}));
  EXPECT_FALSE(internal::IsCell(Voxel{6u, 0u, 0u}));
}

/*!
 * Test that the next cell on a way is the one after the voxels between, and
 * none beyond the walls.
 */
TEST_F(MazeTest, FindsTheNextCell) {
  EXPECT_EQ(internal::NextCellOn(0u, Voxel{0u, 0u, 0u}).x, 2u);
  EXPECT_EQ(internal::NextCellOn(0u, Voxel{2u, 0u, 0u}).x, 5u);
  EXPECT_EQ(internal::NextCellOn(3u, Voxel{0u, 5u, 0u}).y, 2u);
  EXPECT_EQ(internal::NextCellOn(4u, Voxel{0u, 0u, 5u}).z, 7u);
  EXPECT_FALSE(internal::IsInside(internal::NextCellOn(0u, Voxel{7u, 0u, 0u})));
  EXPECT_FALSE(internal::IsInside(internal::NextCellOn(1u, Voxel{0u, 0u, 0u})));
}

/*!
 * Test that a way branches off at the one cell lit, toward one of the three
 * beside it, and nowhere once every cell is lit.
 */
TEST_F(MazeTest, BranchesOffWhereACellIsDark) {
  Frame corner;
  corner.SetVoxel(0u, 0u, 0u);
  corner.SetVoxel(1u, 0u, 0u);
  Frame full;
  full.SetVoxels();

  internal::MazeEnd const branch{internal::BranchOf(corner)};
  internal::MazeEnd const none{internal::BranchOf(full)};

  EXPECT_EQ(branch.voxel.x, 0u);
  EXPECT_TRUE(internal::IsInside(internal::NextOn(branch.way, branch.voxel)));
  EXPECT_EQ(none.way, internal::kWays);
}

/*!
 * Test that the cube is dark at first, and that the maze then grows by a voxel
 * each step, from the corner at 0, 0, 0.
 */
TEST_F(MazeTest, GrowsAVoxelAStep) {
  Maze effect;
  Frame before;
  Frame first;
  Frame later;

  effect.Draw(before);
  effect.Step();
  effect.Draw(first);
  StepBy(effect, 99u);
  effect.Draw(later);

  EXPECT_EQ(CountLit(before), 0u);
  EXPECT_EQ(CountLit(first), 1u);
  EXPECT_EQ(first.GetVoxel(0u, 0u, 0u), 1u);
  EXPECT_EQ(CountLit(later), 100u);
}

/*!
 * Test that the whole maze joins all 64 cells, each by one way alone: it has as
 * many joints as a tree of its voxels.
 */
TEST_F(MazeTest, JoinsEachCellByOneWay) {
  Maze effect;

  Frame const whole{Grown(effect)};

  EXPECT_EQ(CountCells(whole), 64u);
  EXPECT_EQ(JointsOf(whole).sum, 2u * (CountLit(whole) - 1u));
}

/*!
 * Test that the searcher is seen as a gap in the maze, which sets out from the
 * corner at 0, 0, 0.
 */
TEST_F(MazeTest, ShowsTheSearcherAsAGap) {
  Maze effect;

  Frame const whole{Grown(effect)};
  Frame searched;
  effect.Draw(searched);

  EXPECT_EQ(whole.GetVoxel(0u, 0u, 0u), 1u);
  EXPECT_EQ(searched.GetVoxel(0u, 0u, 0u), 0u);
  EXPECT_EQ(CountDiffering(whole, searched), 1u);
}

/*!
 * Test that what is searched in vain goes out while the searcher is on its way:
 * with a seed of 1, more than the gap is dark 60 steps later, and most of the
 * maze is lit.
 */
TEST_F(MazeTest, PutsOutWhatIsSearchedInVain) {
  Maze effect;
  Frame const whole{Grown(effect)};
  Frame searched;

  StepBy(effect, 60u);
  effect.Draw(searched);

  EXPECT_GT(CountDiffering(whole, searched), 5u);
  EXPECT_GT(CountLit(searched), 70u);
}

/*!
 * Test that at last a single way is lit, from the corner at 0, 0, 0 to the one
 * at 7, 7, 7: no voxel has more than two others beside it, and they are joined
 * end to end.
 */
TEST_F(MazeTest, ShowsTheWayThroughAtLast) {
  Maze effect;
  Frame way;

  StepsToTheEnd(effect);
  effect.Draw(way);

  EXPECT_TRUE(effect.IsDone());
  EXPECT_EQ(internal::LitBeside(way, Voxel{0u, 0u, 0u}), 1u);
  EXPECT_EQ(internal::LitBeside(way, Voxel{7u, 7u, 7u}), 1u);
  EXPECT_EQ(way.GetVoxel(7u, 7u, 7u), 1u);
  EXPECT_EQ(JointsOf(way).most, 2u);
  EXPECT_EQ(JointsOf(way).sum, 2u * (CountLit(way) - 1u));
}

/*!
 * Test that it is done after some 10 to 25 s, 200 to 500 steps, with each of
 * 100 seeds; a rare one ends a step or two sooner.
 */
TEST_F(MazeTest, IsDoneWithinItsTime) {
  for (uint32_t seed{1u}; seed <= 100u; seed++) {
    SeedEffects(seed);
    Maze effect;
    uint16_t const steps{StepsToTheEnd(effect)};
    EXPECT_GE(steps, 200u) << "seed " << seed;
    EXPECT_LE(steps, 500u) << "seed " << seed;
  }
}

/*!
 * Test that a step once it is done changes nothing.
 */
TEST_F(MazeTest, StaysAsItIsOnceDone) {
  Maze effect;
  StepsToTheEnd(effect);
  Frame before;
  Frame after;

  effect.Draw(before);
  effect.Step();
  effect.Draw(after);

  EXPECT_TRUE(effect.IsDone());
  EXPECT_EQ(CountDiffering(before, after), 0u);
}

/*!
 * Test that 50 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST_F(MazeTest, DarkensWhatTheFrameHeld) {
  Maze effect;
  StepBy(effect, 50u);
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
TEST_F(MazeTest, StepsEach50Milliseconds) {
  Maze const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 50u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(MazeTest, StepsEachTimeItIsMadeWith) {
  Maze const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
