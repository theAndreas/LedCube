// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/way.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube::internal {
namespace {

/*!
 * Test that the ways lead up and down along x, then y, then z.
 */
TEST(WayTest, LeadsToEachNeighbour) {
  Voxel const from{3u, 4u, 5u};

  EXPECT_EQ(NextOn(0u, from).x, 4u);
  EXPECT_EQ(NextOn(1u, from).x, 2u);
  EXPECT_EQ(NextOn(2u, from).y, 5u);
  EXPECT_EQ(NextOn(3u, from).y, 3u);
  EXPECT_EQ(NextOn(4u, from).z, 6u);
  EXPECT_EQ(NextOn(5u, from).z, 4u);
}

/*!
 * Test that the ways are tried from the one asked for on, the first after the
 * last: where only the way up along y, 2, is free, it is found from before it,
 * from itself and from behind it.
 */
TEST(WayTest, FindsTheFreeWayFromEach) {
  auto const above{[](Voxel voxel) { return voxel.y == 5u; }};
  Voxel const from{3u, 4u, 5u};

  EXPECT_EQ(FirstFreeWay(0u, from, above), 2u);
  EXPECT_EQ(FirstFreeWay(2u, from, above), 2u);
  EXPECT_EQ(FirstFreeWay(3u, from, above), 2u);
  EXPECT_EQ(FirstFreeWay(5u, from, above), 2u);
}

/*!
 * Test that it gives kWays, which is no way, where none is free.
 */
TEST(WayTest, FindsNoWayWhereNoneIsFree) {
  auto const nowhere{[](Voxel /*voxel*/) { return false; }};

  EXPECT_EQ(FirstFreeWay(3u, Voxel{3u, 4u, 5u}, nowhere), kWays);
}

/*!
 * Test that the lit voxels beside a voxel are counted along each axis, neither
 * itself nor one across a corner, and none beyond the cube.
 */
TEST(WayTest, CountsTheLitBeside) {
  Frame full;
  full.SetVoxels();
  Frame across;
  across.SetVoxel(3u, 3u, 3u);
  across.SetVoxel(4u, 4u, 3u);

  EXPECT_EQ(LitBeside(full, Voxel{3u, 3u, 3u}), 6u);
  EXPECT_EQ(LitBeside(full, Voxel{0u, 0u, 7u}), 3u);
  EXPECT_EQ(LitBeside(across, Voxel{3u, 3u, 3u}), 0u);
}

}  // namespace
}  // namespace ledcube::internal
