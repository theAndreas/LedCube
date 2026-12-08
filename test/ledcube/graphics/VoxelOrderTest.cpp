// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/graphics/VoxelOrder.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube::internal {
namespace {

// Lights the next `count` voxels of `order` on `frame`.
void LightNext(VoxelOrder& order, Frame& frame, uint16_t count) {
  for (uint16_t i{0u}; i < count; i++) {
    Voxel const voxel{order.Next()};
    frame.SetVoxelFast(voxel.x, voxel.y, voxel.z);
  }
}

uint16_t CountLit(Frame const& frame) {
  uint16_t lit{0u};
  for (uint8_t z{0u}; z < kLedsPerSide; z++) {
    for (uint8_t y{0u}; y < kLedsPerSide; y++) {
      for (uint8_t x{0u}; x < kLedsPerSide; x++) {
        lit = static_cast<uint16_t>(lit + frame.GetVoxelFast(x, y, z));
      }
    }
  }
  return lit;
}

// The LFSR from 1: the voxel 1, at x 1, then 272, at x 0, y 2 and z 4.
TEST(VoxelOrderTest, GivesTheVoxelsOfTheLfsrFromItsStart) {
  VoxelOrder order{1u};

  Voxel const first{order.Next()};
  Voxel const second{order.Next()};

  EXPECT_EQ(first.x, 1u);
  EXPECT_EQ(first.y, 0u);
  EXPECT_EQ(first.z, 0u);
  EXPECT_EQ(second.x, 0u);
  EXPECT_EQ(second.y, 2u);
  EXPECT_EQ(second.z, 4u);
}

// From 138, the voxel at x 2, y 1 and z 2.
TEST(VoxelOrderTest, StartsWhereItIsTold) {
  VoxelOrder order{138u};

  Voxel const first{order.Next()};

  EXPECT_EQ(first.x, 2u);
  EXPECT_EQ(first.y, 1u);
  EXPECT_EQ(first.z, 2u);
}

TEST(VoxelOrderTest, GivesEveryVoxelOnceIn512) {
  VoxelOrder order{138u};
  Frame frame;

  LightNext(order, frame, 512u);

  EXPECT_EQ(CountLit(frame), 512u);
}

TEST(VoxelOrderTest, GivesTheVoxelZeroLast) {
  VoxelOrder order{138u};
  Frame frame;
  LightNext(order, frame, 511u);
  ASSERT_EQ(frame.GetVoxelFast(0, 0, 0), 0u);

  Voxel const last{order.Next()};

  EXPECT_EQ(last.x, 0u);
  EXPECT_EQ(last.y, 0u);
  EXPECT_EQ(last.z, 0u);
}

}  // namespace
}  // namespace ledcube::internal
