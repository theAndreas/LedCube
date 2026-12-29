// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/progress.h"

#include <gtest/gtest.h>

namespace ledcube::internal {
namespace {

/*!
 * Test that a movement of 7 steps that starts after 3 has gone 0 steps at 3, 1
 * at 4, 7 at 10 and no more later, when compiling as well.
 */
TEST(ProgressTest, CountsTheStepsOfAMovement) {
  static_assert(StepsInto(4u, Movement{3u, 7u}) == 1u, "one step in");
  EXPECT_EQ(StepsInto(0u, Movement{3u, 7u}), 0u);
  EXPECT_EQ(StepsInto(3u, Movement{3u, 7u}), 0u);
  EXPECT_EQ(StepsInto(9u, Movement{3u, 7u}), 6u);
  EXPECT_EQ(StepsInto(10u, Movement{3u, 7u}), 7u);
  EXPECT_EQ(StepsInto(255u, Movement{3u, 7u}), 7u);
}

/*!
 * Test that what goes from 1 to 7 in 4 steps after 3 stays at 1 up to step 3,
 * is at 3, 4 and 6 then, rounded up from 2.5 and 5.5, and stays at 7 from step
 * 7 on, and that it goes back alike, when compiling as well.
 */
TEST(ProgressTest, GoesStraightOn) {
  constexpr Movement kMovement{3u, 4u};

  static_assert(OnTheWay(Way{1u, 7u}, 5u, kMovement) == 4u, "halfway");
  EXPECT_EQ(OnTheWay(Way{1u, 7u}, 0u, kMovement), 1u);
  EXPECT_EQ(OnTheWay(Way{1u, 7u}, 3u, kMovement), 1u);
  EXPECT_EQ(OnTheWay(Way{1u, 7u}, 4u, kMovement), 3u);
  EXPECT_EQ(OnTheWay(Way{1u, 7u}, 5u, kMovement), 4u);
  EXPECT_EQ(OnTheWay(Way{1u, 7u}, 6u, kMovement), 6u);
  EXPECT_EQ(OnTheWay(Way{1u, 7u}, 7u, kMovement), 7u);
  EXPECT_EQ(OnTheWay(Way{1u, 7u}, 255u, kMovement), 7u);
  EXPECT_EQ(OnTheWay(Way{7u, 1u}, 4u, kMovement), 6u);
}

}  // namespace
}  // namespace ledcube::internal
