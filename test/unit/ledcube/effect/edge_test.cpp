// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/edge.h"

#include <gtest/gtest.h>

#include "ledcube/Frame.h"

namespace ledcube::internal {
namespace {

/*!
 * Test that a column on a face is 0 voxels from it, one about the axis 3, and
 * one between as many as to the nearer face, when compiling as well.
 */
TEST(EdgeTest, CountsTheVoxelsToTheNearestFace) {
  static_assert(VoxelsToTheEdge(Voxel{3u, 4u, 0u}) == 3u, "about the axis");
  EXPECT_EQ(VoxelsToTheEdge(Voxel{0u, 4u, 0u}), 0u);
  EXPECT_EQ(VoxelsToTheEdge(Voxel{3u, 7u, 0u}), 0u);
  EXPECT_EQ(VoxelsToTheEdge(Voxel{6u, 2u, 0u}), 1u);
  EXPECT_EQ(VoxelsToTheEdge(Voxel{4u, 5u, 0u}), 2u);
}

}  // namespace
}  // namespace ledcube::internal
