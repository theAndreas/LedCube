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

}  // namespace
}  // namespace ledcube::internal
