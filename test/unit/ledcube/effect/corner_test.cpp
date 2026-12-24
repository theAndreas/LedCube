// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/corner.h"

#include <gtest/gtest.h>

#include "ledcube/Frame.h"

namespace ledcube::internal {
namespace {

/*!
 * Test that bit 0 of a corner's number is its x, bit 1 its y and bit 2 its z.
 */
TEST(CornerTest, ReadsAnAxisFromEachBit) {
  Voxel const at_x{CornerVoxel(1u)};
  Voxel const at_y_and_z{CornerVoxel(6u)};

  EXPECT_EQ(at_x.x, 7u);
  EXPECT_EQ(at_x.y, 0u);
  EXPECT_EQ(at_x.z, 0u);
  EXPECT_EQ(at_y_and_z.x, 0u);
  EXPECT_EQ(at_y_and_z.y, 7u);
  EXPECT_EQ(at_y_and_z.z, 7u);
}

/*!
 * Test that a box reaches up from 0 and down from 7, as far along each axis as
 * its reach there.
 */
TEST(CornerTest, ReachesInwardFromEitherEnd) {
  Voxel const opposite{Opposite(Voxel{0u, 7u, 7u}, Voxel{2u, 3u, 0u})};

  EXPECT_EQ(opposite.x, 2u);
  EXPECT_EQ(opposite.y, 4u);
  EXPECT_EQ(opposite.z, 7u);
}

}  // namespace
}  // namespace ledcube::internal
