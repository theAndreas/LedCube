// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Wanderer.h"

#include <gtest/gtest.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/random.h"
#include "test/support/fixtures/unit/ledcube/effect/WandererFixture.h"

namespace ledcube::internal {
namespace {

/*!
 * Test that it is where it was made before a step.
 */
TEST(WandererTest, StartsWhereItIsMade) {
  Wanderer const wanderer{Voxel{1u, 2u, 3u}};

  EXPECT_EQ(wanderer.place().x, 1u);
  EXPECT_EQ(wanderer.place().y, 2u);
  EXPECT_EQ(wanderer.place().z, 3u);
}

/*!
 * Test that seeded with 1, over 2000 steps from a corner, each step moves it
 * one voxel and none out of the cube, and that it comes to every plane along
 * each axis, the walls among them.
 */
TEST(WandererTest, MovesAVoxelAStepAndComesToEveryWall) {
  SeedEffects(1u);
  Wanderer wanderer{Voxel{7u, 0u, 0u}};

  Walk const walk{WalkOf(wanderer, 7u, 2000u)};

  EXPECT_TRUE(walk.single_voxels);
  EXPECT_EQ(walk.planes[0], 0xFFu);
  EXPECT_EQ(walk.planes[1], 0xFFu);
  EXPECT_EQ(walk.planes[2], 0xFFu);
}

/*!
 * Test that kept to 6, as the corner of what is 2 voxels wide, it moves a voxel
 * each step as well, comes to 6 along each axis and never to 7.
 */
TEST(WandererTest, TurnsBackAtTheLastItIsKeptTo) {
  SeedEffects(1u);
  Wanderer wanderer{Voxel{3u, 3u, 3u}};

  Walk const walk{WalkOf(wanderer, 6u, 2000u)};

  EXPECT_TRUE(walk.single_voxels);
  EXPECT_EQ(walk.planes[0], 0x7Fu);
  EXPECT_EQ(walk.planes[1], 0x7Fu);
  EXPECT_EQ(walk.planes[2], 0x7Fu);
}

}  // namespace
}  // namespace ledcube::internal
