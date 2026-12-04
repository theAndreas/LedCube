// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/animation/traits.h"

#include <gtest/gtest.h>
#include <stdint.h>

namespace ledcube::internal {
namespace {

struct Plain {
  uint8_t value;
};

// Made only of a value, never of nothing.
struct Bound {
  Bound() = delete;
  uint8_t value;
};

TEST(IsDefaultConstructibleTest, TakesATypeMadeOfNothing) {
  static_assert(IsDefaultConstructible<Plain>::kValue, "Plain{}");
}

TEST(IsDefaultConstructibleTest, RefusesATypeThatNeedsAnArgument) {
  static_assert(!IsDefaultConstructible<Bound>::kValue, "a reference");
}

TEST(IsSameTest, HoldsForATypeAndItself) {
  static_assert(IsSame<uint16_t, uint16_t>::kValue, "the same");
}

TEST(IsSameTest, FailsForTwoTypes) {
  static_assert(!IsSame<uint8_t, uint16_t>::kValue, "two widths");
}

TEST(AllOfTest, HoldsForNoType) {
  static_assert(AllOf<IsDefaultConstructible>::kValue, "none");
}

TEST(AllOfTest, HoldsWhereItHoldsForEach) {
  static_assert(AllOf<IsDefaultConstructible, Plain, Plain>::kValue, "both");
}

TEST(AllOfTest, FailsWhereItFailsForOne) {
  static_assert(!AllOf<IsDefaultConstructible, Plain, Bound>::kValue,
                "the second");
}

}  // namespace
}  // namespace ledcube::internal
