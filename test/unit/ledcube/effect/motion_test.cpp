// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/motion.h"

#include <gtest/gtest.h>
#include <stdint.h>

namespace ledcube {
namespace {

/*!
 * Test that a motion within its bounds moves by its speed, forward and back,
 * and keeps it.
 */
TEST(MotionTest, MovesByItsSpeedWithinTheBounds) {
  internal::Motion forward{8u, 3};
  internal::Motion back{8u, -3};

  internal::MoveAndBounce(forward, 20u);
  internal::MoveAndBounce(back, 20u);

  EXPECT_EQ(forward.quarters, 11u);
  EXPECT_EQ(forward.speed, 3);
  EXPECT_EQ(back.quarters, 5u);
  EXPECT_EQ(back.speed, -3);
}

/*!
 * Test that a motion that would pass the upper bound by 2 quarters stops 2
 * short of it, and turns.
 */
TEST(MotionTest, BouncesOffTheUpperBound) {
  internal::Motion motion{19u, 3};

  internal::MoveAndBounce(motion, 20u);

  EXPECT_EQ(motion.quarters, 18u);
  EXPECT_EQ(motion.speed, -3);
}

/*!
 * Test that a motion that would pass 0 by 2 quarters stops 2 short of it, and
 * turns.
 */
TEST(MotionTest, BouncesOffZero) {
  internal::Motion motion{1u, -3};

  internal::MoveAndBounce(motion, 20u);

  EXPECT_EQ(motion.quarters, 2u);
  EXPECT_EQ(motion.speed, 3);
}

/*!
 * Test that a motion that ends on a bound stays there and keeps its speed:
 * it turns only once it would pass it.
 */
TEST(MotionTest, ReachesABoundWithoutTurning) {
  internal::Motion up{17u, 3};
  internal::Motion down{3u, -3};

  internal::MoveAndBounce(up, 20u);
  internal::MoveAndBounce(down, 20u);

  EXPECT_EQ(up.quarters, 20u);
  EXPECT_EQ(up.speed, 3);
  EXPECT_EQ(down.quarters, 0u);
  EXPECT_EQ(down.speed, -3);
}

/*!
 * Test that a motion at rest stays where it is.
 */
TEST(MotionTest, StaysAtASpeedOfZero) {
  internal::Motion motion{20u, 0};

  internal::MoveAndBounce(motion, 20u);

  EXPECT_EQ(motion.quarters, 20u);
  EXPECT_EQ(motion.speed, 0);
}

/*!
 * Test that a place in quarters shows at the nearest voxel, and a place half
 * between two at the upper.
 */
TEST(MotionTest, RoundsAPlaceToTheNearestVoxel) {
  EXPECT_EQ(internal::ToVoxel(0u), 0u);
  EXPECT_EQ(internal::ToVoxel(1u), 0u);
  EXPECT_EQ(internal::ToVoxel(2u), 1u);
  EXPECT_EQ(internal::ToVoxel(5u), 1u);
  EXPECT_EQ(internal::ToVoxel(6u), 2u);
  EXPECT_EQ(internal::ToVoxel(28u), 7u);
}

/*!
 * Test that a coordinate moves a voxel toward another, up or down, and stays
 * once it is there.
 */
TEST(MotionTest, MovesAVoxelNearer) {
  EXPECT_EQ(internal::Nearer(2u, 7u), 3u);
  EXPECT_EQ(internal::Nearer(2u, 0u), 1u);
  EXPECT_EQ(internal::Nearer(2u, 2u), 2u);
}

}  // namespace
}  // namespace ledcube
