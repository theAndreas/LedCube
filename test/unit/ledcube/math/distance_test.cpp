// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/math/distance.h"

#include <gtest/gtest.h>

namespace ledcube {
namespace {

TEST(SquaredDistanceToCenterTest, IsLeastNextToTheCenter) {
  EXPECT_EQ(SquaredDistanceToCenter(3, 3, 3), 3u);
  EXPECT_EQ(SquaredDistanceToCenter(4, 4, 4), 3u);
}

TEST(SquaredDistanceToCenterTest, IsGreatestAtACorner) {
  EXPECT_EQ(SquaredDistanceToCenter(0, 0, 0), 147u);
  EXPECT_EQ(SquaredDistanceToCenter(7, 7, 7), 147u);
}

TEST(SquaredDistanceToCenterTest, CountsHalfVoxels) {
  EXPECT_EQ(SquaredDistanceToCenter(0, 3, 4), 51u);
}

TEST(SquaredDistanceToCenterTest, AddsTheSquaresOfEachAxis) {
  EXPECT_EQ(SquaredDistanceToCenter(7, 0, 5), 107u);
}

TEST(SquaredDistanceToCenterTest, IsComputedWhenCompiling) {
  static_assert(SquaredDistanceToCenter(0, 0, 0) == 147u,
                "a corner is 7 half voxels from the center along each axis");
}

}  // namespace
}  // namespace ledcube
