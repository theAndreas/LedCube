// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/graphics/hilbert.h"

#include <gtest/gtest.h>

#include "ledcube/Frame.h"
#include "test/support/fixtures/unit/ledcube/graphics/hilbert_fixture.h"
#include "test/support/frames.h"
#include "test/support/voxels.h"

namespace ledcube::internal {
namespace {

/*!
 * Test that its 512 voxels are the whole cube, so that none comes twice.
 */
TEST(HilbertTest, PassesEveryVoxelOnce) {
  EXPECT_EQ(CountLit(WholeCurve()), 512u);
}

/*!
 * Test that each voxel touches the one before at a face.
 */
TEST(HilbertTest, MovesToANeighbourEachTime) { EXPECT_EQ(CountJumps(), 0u); }

/*!
 * Test that it starts at 0, 0, 0 and ends at a corner beside it, 7 voxels away.
 */
TEST(HilbertTest, RunsFromACornerToTheOneBeside) {
  Voxel const start{VoxelOnHilbertCurve(0u)};
  Voxel const end{VoxelOnHilbertCurve(511u)};

  EXPECT_EQ(DistanceBetween(start, Voxel{0u, 0u, 0u}), 0);
  EXPECT_EQ(DistanceBetween(start, end), 7);
}

}  // namespace
}  // namespace ledcube::internal
