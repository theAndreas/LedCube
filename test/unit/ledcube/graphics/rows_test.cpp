// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/graphics/rows.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "test/support/frames.h"

namespace ledcube::internal {
namespace {

/*!
 * Test that the voxel at x is bit x of the row, with both ends of the row and
 * one within it lit, so that a row turned round would show.
 */
TEST(RowsTest, SetsTheBitOfEachVoxelLit) {
  uint8_t const row{
      RowWhere([](uint8_t x) { return (x == 0u) || (x == 2u) || (x == 7u); })};

  EXPECT_EQ(row, 0x85u);
}

/*!
 * Test that each of the 64 rows is asked for once, by its voxel at x 0, and
 * written where it lies: two rows whose y and z are swapped differ, and the
 * others are darkened on a frame with every voxel lit.
 */
TEST(RowsTest, WritesEachRowOnceWhereItLies) {
  Frame frame;
  frame.SetVoxels();
  uint16_t rows{0u};

  WriteRows(frame, [&rows](Voxel start) {
    rows++;
    bool const first{(start.x == 0u) && (start.y == 1u) && (start.z == 6u)};
    bool const second{(start.x == 0u) && (start.y == 6u) && (start.z == 1u)};
    uint8_t const second_row{second ? uint8_t{0x30u} : uint8_t{0u}};
    return first ? uint8_t{0x07u} : second_row;
  });

  EXPECT_EQ(rows, 64u);
  EXPECT_EQ(frame.GetVoxelsX(1u, 6u), 0x07u);
  EXPECT_EQ(frame.GetVoxelsX(6u, 1u), 0x30u);
  EXPECT_EQ(CountLit(frame), 5u);
}

}  // namespace
}  // namespace ledcube::internal
