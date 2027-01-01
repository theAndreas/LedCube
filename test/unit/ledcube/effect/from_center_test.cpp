// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/from_center.h"

#include <gtest/gtest.h>
#include <stdint.h>

namespace ledcube::internal {
namespace {

/*!
 * Test that the places from one face to the other give 0 to 7, and that the
 * center, between two voxels, gives the upper one.
 */
TEST(FromCenterTest, GivesTheVoxelOfAPlace) {
  static_assert(ToVoxelAt(0) == 4u, "known when compiling");
  EXPECT_EQ(ToVoxelAt(-kFaceFromCenter), 0u);
  EXPECT_EQ(ToVoxelAt(-1), 3u);
  EXPECT_EQ(ToVoxelAt(0), 4u);
  EXPECT_EQ(ToVoxelAt(kFaceFromCenter - 1), 7u);
}

/*!
 * Test that a voxel is two halves of eight parts wide: its last part still
 * gives it, and the next the voxel beside it.
 */
TEST(FromCenterTest, TakesAVoxelForTwoHalves) {
  constexpr int16_t kVoxel{2 * kPartsPerHalfVoxel};

  EXPECT_EQ(ToVoxelAt(kVoxel - 1), 4u);
  EXPECT_EQ(ToVoxelAt(kVoxel), 5u);
}

}  // namespace
}  // namespace ledcube::internal
