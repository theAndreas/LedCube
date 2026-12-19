// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/math/clamp.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include <limits>

#include "test/support/fixtures/unit/ledcube/math/clamp_fixture.h"

namespace ledcube::internal {
namespace {

TYPED_TEST_SUITE(ClampTest, ClampTypes);

/*!
 * Test that a value within the range is kept as it is.
 */
TYPED_TEST(ClampTest, KeepsAValueWithin) {
  EXPECT_EQ(Clamp<TypeParam>(5, 2, 9), TypeParam{5});
}

/*!
 * Test that a value below the range gives its least.
 */
TYPED_TEST(ClampTest, RaisesAValueBelowToTheLeast) {
  EXPECT_EQ(Clamp<TypeParam>(1, 2, 9), TypeParam{2});
}

/*!
 * Test that a value above the range gives its most.
 */
TYPED_TEST(ClampTest, LowersAValueAboveToTheMost) {
  EXPECT_EQ(Clamp<TypeParam>(10, 2, 9), TypeParam{9});
}

/*!
 * Test that a value at either end of the range is kept, as it lies within.
 */
TYPED_TEST(ClampTest, KeepsAValueAtEitherEnd) {
  EXPECT_EQ(Clamp<TypeParam>(2, 2, 9), TypeParam{2});
  EXPECT_EQ(Clamp<TypeParam>(9, 2, 9), TypeParam{9});
}

/*!
 * Test that a range of one value gives it, whatever the value.
 */
TYPED_TEST(ClampTest, GivesTheOneValueOfARangeOfOne) {
  EXPECT_EQ(Clamp<TypeParam>(1, 4, 4), TypeParam{4});
  EXPECT_EQ(Clamp<TypeParam>(9, 4, 4), TypeParam{4});
}

/*!
 * Test that a range of negative values clamps either way, as the effects keep
 * a speed within its top speed either way.
 */
TEST(ClampSignedTest, ClampsWithinANegativeLeast) {
  EXPECT_EQ(Clamp<int8_t>(-8, -4, 4), -4);
  EXPECT_EQ(Clamp<int8_t>(8, -4, 4), 4);
  EXPECT_EQ(Clamp<int8_t>(-3, -4, 4), -3);
}

/*!
 * Test that the least and the greatest value of the type are clamped, with no
 * overflow on the way.
 */
TYPED_TEST(ClampTest, ClampsTheEdgesOfTheType) {
  TypeParam const lowest{std::numeric_limits<TypeParam>::min()};
  TypeParam const highest{std::numeric_limits<TypeParam>::max()};
  auto const above_lowest{static_cast<TypeParam>(lowest + 1)};
  auto const below_highest{static_cast<TypeParam>(highest - 1)};

  EXPECT_EQ(Clamp<TypeParam>(lowest, above_lowest, highest), above_lowest);
  EXPECT_EQ(Clamp<TypeParam>(highest, lowest, below_highest), below_highest);
}

/*!
 * Test that the value is computed by the compiler, as the function is
 * constexpr.
 */
TYPED_TEST(ClampTest, IsComputedWhenCompiling) {
  static_assert(Clamp<TypeParam>(1, 2, 9) == 2, "1 raised to 2");
}

}  // namespace
}  // namespace ledcube::internal
