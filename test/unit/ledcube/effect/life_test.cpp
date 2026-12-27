// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/life.h"

#include <gtest/gtest.h>

namespace ledcube::internal {
namespace {

/*!
 * Test that the coordinates beside one are the one before it, itself and the
 * one after it, and wrap around the edges, when compiling as well.
 */
TEST(BesideTest, WrapsAroundTheEdges) {
  static_assert(Beside(3u, 0u) == 2u, "known when compiling");
  EXPECT_EQ(Beside(3u, 0u), 2u);
  EXPECT_EQ(Beside(3u, 1u), 3u);
  EXPECT_EQ(Beside(3u, 2u), 4u);
  EXPECT_EQ(Beside(0u, 0u), 7u);
  EXPECT_EQ(Beside(7u, 2u), 0u);
}

}  // namespace
}  // namespace ledcube::internal
