// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/columns.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "test/support/frames.h"

namespace ledcube::internal {
namespace {

/*!
 * Test that it visits the 64 columns once each, given by their voxels of the
 * bottom layer: as many visits as columns, which light all of that layer.
 */
TEST(ColumnsTest, VisitsEachColumnOnce) {
  Frame visited;
  uint16_t visits{0u};

  ForEachColumn([&visited, &visits](Voxel column) {
    visited.SetVoxel(column.x, column.y, column.z);
    visits++;
  });

  EXPECT_EQ(visits, 64u);
  EXPECT_EQ(CountLit(visited), 64u);
  EXPECT_EQ(LitLayers(visited), 0x01u);
}

/*!
 * Test that a height of 0 lights nothing, one of 3 the lowest three voxels and
 * one of 8 the whole column, whose mask takes more than a byte on its way.
 */
TEST(ColumnsTest, FillsAColumnUpToAHeight) {
  static_assert(LowestLayers(3u) == 0x07u, "known when compiling");
  EXPECT_EQ(LowestLayers(0u), 0x00u);
  EXPECT_EQ(LowestLayers(3u), 0x07u);
  EXPECT_EQ(LowestLayers(8u), 0xFFu);
}

}  // namespace
}  // namespace ledcube::internal
