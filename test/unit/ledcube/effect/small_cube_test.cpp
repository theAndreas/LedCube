// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/small_cube.h"

#include <gtest/gtest.h>

#include "ledcube/Frame.h"
#include "test/support/frames.h"

namespace ledcube::internal {
namespace {

/*!
 * Test that at 6, 6, 6, its last place, it lights the 8 voxels up to 7, 7, 7,
 * and keeps what the frame held.
 */
TEST(SmallCubeTest, LightsEightVoxelsFromItsCorner) {
  Frame frame;
  frame.SetVoxel(0u, 0u, 0u);

  DrawSmallCube(frame, Voxel{6u, 6u, 6u});

  EXPECT_EQ(CountLit(frame), 9u);
  EXPECT_EQ(frame.GetVoxelsX(6u, 6u), 0xC0u);
  EXPECT_EQ(frame.GetVoxelsX(7u, 7u), 0xC0u);
}

}  // namespace
}  // namespace ledcube::internal
