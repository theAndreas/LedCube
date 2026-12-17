// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "sim/rows.h"

#include <gtest/gtest.h>

#include "ledcube/Frame.h"

namespace ledcube::sim {
namespace {

/*!
 * Test that a dark frame gives each of its 64 rows as 0.
 */
TEST(RowsTest, GivesADarkFrameAsZeros) {
  Frame const frame{};

  Rows const rows{ToRows(frame)};

  EXPECT_EQ(rows, Rows{});
}

/*!
 * Test that two opposite corners and a voxel whose y and z differ, at
 * 3 * 8 + 5, give the bytes of their rows, and the rows next to the first
 * along y and z stay 0.
 */
TEST(RowsTest, GivesTheRowAlongXAtYAndZAsTheByteAtZTimes8PlusY) {
  Frame frame{};
  frame.SetVoxelFast(0, 0, 0);
  frame.SetVoxelFast(7, 7, 7);
  frame.SetVoxelFast(2, 5, 3);

  Rows const rows{ToRows(frame)};

  EXPECT_EQ(rows[0], 0x01);
  EXPECT_EQ(rows[63], 0x80);
  EXPECT_EQ(rows[29], 0x04);
  EXPECT_EQ(rows[1], 0x00);
  EXPECT_EQ(rows[8], 0x00);
}

}  // namespace
}  // namespace ledcube::sim
