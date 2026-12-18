// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/math/divide_up.h"

#include <gtest/gtest.h>

namespace ledcube::internal {
namespace {

/*!
 * Test that a dividend that the divisor divides gives its quotient, not one
 * more.
 */
TEST(DivideUpTest, GivesTheQuotientOfAMultiple) {
  EXPECT_EQ(DivideUp(16u, 8u), 2u);
  EXPECT_EQ(DivideUp(0u, 8u), 0u);
}

/*!
 * Test that a remainder, however small, rounds the quotient up.
 */
TEST(DivideUpTest, RoundsARemainderUp) {
  EXPECT_EQ(DivideUp(17u, 8u), 3u);
  EXPECT_EQ(DivideUp(23u, 8u), 3u);
}

/*!
 * Test that the quotient is computed by the compiler, as the function is
 * constexpr.
 */
TEST(DivideUpTest, IsComputedWhenCompiling) {
  static_assert(DivideUp(17u, 8u) == 3u, "a remainder of 1 rounds 2 up to 3");
}

}  // namespace
}  // namespace ledcube::internal
