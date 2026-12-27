// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/math/square_root.h"

#include <gtest/gtest.h>
#include <stdint.h>

namespace ledcube {
namespace {

/*!
 * Test that the root of a square is exact, from 0 to the greatest of a byte.
 */
TEST(SquareRootTest, TakesTheRootOfASquare) {
  EXPECT_EQ(internal::SquareRoot(0u), 0u);
  EXPECT_EQ(internal::SquareRoot(1u), 1u);
  EXPECT_EQ(internal::SquareRoot(4u), 2u);
  EXPECT_EQ(internal::SquareRoot(9216u), 96u);
  EXPECT_EQ(internal::SquareRoot(65025u), 255u);
}

/*!
 * Test that any other root is rounded down, just below a square as at the
 * greatest value of 16 bits.
 */
TEST(SquareRootTest, RoundsDown) {
  EXPECT_EQ(internal::SquareRoot(3u), 1u);
  EXPECT_EQ(internal::SquareRoot(9215u), 95u);
  EXPECT_EQ(internal::SquareRoot(65535u), 255u);
}

}  // namespace
}  // namespace ledcube
