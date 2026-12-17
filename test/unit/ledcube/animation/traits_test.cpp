// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/animation/traits.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "test/support/fixtures/unit/ledcube/animation/traits_fixture.h"

namespace ledcube::internal {
namespace {

/*!
 * Test that IsDefaultConstructible holds for a struct of one value and no
 * constructor, which `Plain()` makes.
 */
TEST(IsDefaultConstructibleTest, TakesATypeMadeOfNothing) {
  static_assert(IsDefaultConstructible<Plain>::kValue, "Plain{}");
}

/*!
 * Test that IsDefaultConstructible fails for a struct whose default constructor
 * is deleted, as for an animation that Player::StartAt() cannot make.
 */
TEST(IsDefaultConstructibleTest, RefusesATypeThatNeedsAnArgument) {
  static_assert(!IsDefaultConstructible<Bound>::kValue, "a reference");
}

/*!
 * Test that IsSame holds for a type given twice, which the partial
 * specialization takes.
 */
TEST(IsSameTest, HoldsForATypeAndItself) {
  static_assert(IsSame<uint16_t, uint16_t>::kValue, "the same");
}

/*!
 * Test that IsSame fails for two integers of other widths, which the primary
 * template takes.
 */
TEST(IsSameTest, FailsForTwoTypes) {
  static_assert(!IsSame<uint8_t, uint16_t>::kValue, "two widths");
}

/*!
 * Test that AllOf holds for no type, the end of the recursion, as
 * std::conjunction does.
 */
TEST(AllOfTest, HoldsForNoType) {
  static_assert(AllOf<IsDefaultConstructible>::kValue, "none");
}

/*!
 * Test that AllOf holds for two types the trait holds for, through each step of
 * the recursion.
 */
TEST(AllOfTest, HoldsWhereItHoldsForEach) {
  static_assert(AllOf<IsDefaultConstructible, Plain, Plain>::kValue, "both");
}

/*!
 * Test that AllOf fails for a type the trait fails for in the second place,
 * after one it holds for, so that not only the first counts.
 */
TEST(AllOfTest, FailsWhereItFailsForOne) {
  static_assert(!AllOf<IsDefaultConstructible, Plain, Bound>::kValue,
                "the second");
}

}  // namespace
}  // namespace ledcube::internal
