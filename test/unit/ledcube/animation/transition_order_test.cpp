// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/animation/transition_order.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Transition.h"
#include "test/support/fixtures/unit/ledcube/animation/transition_order_fixture.h"

namespace ledcube::internal {
namespace {

/*!
 * Test that a cut has no units, and values cast from numbers which name no
 * transition, 12, the first behind them, and 99, have none either; the unit of
 * a voxel is 0 for a cut and for 99.
 */
TEST(TransitionOrderTest, HasNoUnitsForACut) {
  EXPECT_EQ(UnitsOf(Transition::kCut), 0u);
  EXPECT_EQ(UnitsOf(static_cast<Transition>(12u)), 0u);
  EXPECT_EQ(UnitsOf(static_cast<Transition>(99u)), 0u);
  EXPECT_EQ(UnitOf(Transition::kCut, Voxel{7u, 7u, 7u}), 0u);
  EXPECT_EQ(UnitOf(static_cast<Transition>(99u), Voxel{7u, 7u, 7u}), 0u);
}

/*!
 * Test that a dissolve has a unit for each of the 512 voxels, and leaves their
 * order to another.
 */
TEST(TransitionOrderTest, HasAUnitForEachVoxelOfADissolve) {
  EXPECT_EQ(UnitsOf(Transition::kDissolve), 512u);
  EXPECT_EQ(UnitOf(Transition::kDissolve, Voxel{7u, 7u, 7u}), 0u);
}

/*!
 * Test that a wipe has 8 units, the planes across its axis, from the top for
 * the one down.
 */
TEST(TransitionOrderTest, WipesPlaneByPlane) {
  Voxel const voxel{1u, 2u, 3u};

  EXPECT_EQ(UnitsOf(Transition::kWipeDown), 8u);
  EXPECT_EQ(UnitOf(Transition::kWipeDown, voxel), 4u);
  EXPECT_EQ(UnitOf(Transition::kWipeUp, voxel), 3u);
  EXPECT_EQ(UnitOf(Transition::kWipeAlongX, voxel), 1u);
  EXPECT_EQ(UnitOf(Transition::kWipeAlongY, voxel), 2u);
}

/*!
 * Test that a wipe aslant goes from the corner at 0, 0, 0 to the one opposite
 * in 22 units, the sums of the coordinates.
 */
TEST(TransitionOrderTest, WipesAslantFromCornerToCorner) {
  EXPECT_EQ(UnitsOf(Transition::kWipeAslant), 22u);
  EXPECT_EQ(UnitOf(Transition::kWipeAslant, Voxel{0u, 0u, 0u}), 0u);
  EXPECT_EQ(UnitOf(Transition::kWipeAslant, Voxel{1u, 2u, 3u}), 6u);
  EXPECT_EQ(UnitOf(Transition::kWipeAslant, Voxel{7u, 7u, 7u}), 21u);
}

/*!
 * Test that a ball grows from the 8 voxels about the center to the corners in
 * 12 units, the middle of a face after its half, and shrinks the other way
 * round.
 */
TEST(TransitionOrderTest, GrowsFromTheCenterAndShrinksToIt) {
  EXPECT_EQ(UnitsOf(Transition::kGrow), 12u);
  EXPECT_EQ(UnitOf(Transition::kGrow, Voxel{3u, 4u, 3u}), 0u);
  EXPECT_EQ(UnitOf(Transition::kGrow, Voxel{7u, 4u, 3u}), 6u);
  EXPECT_EQ(UnitOf(Transition::kGrow, Voxel{0u, 7u, 0u}), 11u);
  EXPECT_EQ(UnitsOf(Transition::kShrink), 12u);
  EXPECT_EQ(UnitOf(Transition::kShrink, Voxel{3u, 4u, 3u}), 11u);
  EXPECT_EQ(UnitOf(Transition::kShrink, Voxel{7u, 4u, 3u}), 5u);
  EXPECT_EQ(UnitOf(Transition::kShrink, Voxel{0u, 7u, 0u}), 0u);
}

/*!
 * Test that a hand sweeps about the axis in 32 units, 8 for each quarter, from
 * the column beside the x axis on, counterclockwise from x towards y, the same
 * in each layer.
 */
TEST(TransitionOrderTest, SweepsAboutTheAxis) {
  EXPECT_EQ(UnitsOf(Transition::kSweep), 32u);
  EXPECT_EQ(UnitOf(Transition::kSweep, Voxel{7u, 4u, 0u}), 1u);
  EXPECT_EQ(UnitOf(Transition::kSweep, Voxel{7u, 7u, 0u}), 4u);
  EXPECT_EQ(UnitOf(Transition::kSweep, Voxel{4u, 7u, 7u}), 7u);
  EXPECT_EQ(UnitOf(Transition::kSweep, Voxel{3u, 7u, 0u}), 9u);
  EXPECT_EQ(UnitOf(Transition::kSweep, Voxel{0u, 7u, 0u}), 12u);
  EXPECT_EQ(UnitOf(Transition::kSweep, Voxel{0u, 0u, 5u}), 20u);
  EXPECT_EQ(UnitOf(Transition::kSweep, Voxel{7u, 0u, 0u}), 28u);
  EXPECT_EQ(UnitOf(Transition::kSweep, Voxel{7u, 3u, 0u}), 31u);
}

/*!
 * Test that the 64 blocks of 2 x 2 x 2 voxels come here and there: the first at
 * 0, 0, 0, the one beside it as the 38th, and the voxels of a block together.
 */
TEST(TransitionOrderTest, TakesTheBlocksHereAndThere) {
  EXPECT_EQ(UnitsOf(Transition::kBlocks), 64u);
  EXPECT_EQ(UnitOf(Transition::kBlocks, Voxel{0u, 0u, 0u}), 0u);
  EXPECT_EQ(UnitOf(Transition::kBlocks, Voxel{1u, 1u, 1u}), 0u);
  EXPECT_EQ(UnitOf(Transition::kBlocks, Voxel{2u, 0u, 0u}), 37u);
  EXPECT_EQ(UnitOf(Transition::kBlocks, Voxel{0u, 2u, 0u}), 20u);
  EXPECT_EQ(UnitOf(Transition::kBlocks, Voxel{0u, 0u, 2u}), 16u);
  EXPECT_EQ(UnitOf(Transition::kBlocks, Voxel{7u, 7u, 7u}), 27u);
}

/*!
 * Test that a column pours down from the top layer by layer, in 18 units with
 * the longest delay of 10: the column at 0, 0 at once, those beside it 5 and 7
 * later, and the one on the diagonal 1.
 */
TEST(TransitionOrderTest, PoursDownEachColumnWithADelay) {
  EXPECT_EQ(UnitsOf(Transition::kPour), 18u);
  EXPECT_EQ(UnitOf(Transition::kPour, Voxel{0u, 0u, 7u}), 0u);
  EXPECT_EQ(UnitOf(Transition::kPour, Voxel{0u, 0u, 0u}), 7u);
  EXPECT_EQ(UnitOf(Transition::kPour, Voxel{1u, 0u, 7u}), 5u);
  EXPECT_EQ(UnitOf(Transition::kPour, Voxel{0u, 1u, 7u}), 7u);
  EXPECT_EQ(UnitOf(Transition::kPour, Voxel{1u, 1u, 7u}), 1u);
  EXPECT_EQ(UnitOf(Transition::kPour, Voxel{2u, 0u, 0u}), 17u);
}

/*!
 * Test that every voxel has a unit below their number, and that no unit is
 * empty but where no voxel lies: at 2 half voxels from the center, and in 4 of
 * the 32 sectors.
 */
TEST(TransitionOrderTest, PutsEachVoxelInAUnitBelowTheirNumber) {
  EXPECT_EQ(CountUnitsUsed(Transition::kWipeDown), 8u);
  EXPECT_EQ(CountUnitsUsed(Transition::kWipeUp), 8u);
  EXPECT_EQ(CountUnitsUsed(Transition::kWipeAlongX), 8u);
  EXPECT_EQ(CountUnitsUsed(Transition::kWipeAlongY), 8u);
  EXPECT_EQ(CountUnitsUsed(Transition::kWipeAslant), 22u);
  EXPECT_EQ(CountUnitsUsed(Transition::kGrow), 11u);
  EXPECT_EQ(CountUnitsUsed(Transition::kShrink), 11u);
  EXPECT_EQ(CountUnitsUsed(Transition::kSweep), 28u);
  EXPECT_EQ(CountUnitsUsed(Transition::kBlocks), 64u);
  EXPECT_EQ(CountUnitsUsed(Transition::kPour), 18u);
}

}  // namespace
}  // namespace ledcube::internal
