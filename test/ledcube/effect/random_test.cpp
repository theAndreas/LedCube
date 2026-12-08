// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/random.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/attributes.h"

namespace ledcube {
namespace {

// The numbers of a Xorshift32 of seed 1: 25 of 64, then 6 of 8.
TEST(RandomTest, DrawsFromTheSeedTheSketchGives) {
  SeedEffects(1u);

  uint32_t const first{internal::EffectRandom().Below(64u)};
  uint32_t const second{internal::EffectRandom().Below(8u)};

  EXPECT_EQ(first, 25u);
  EXPECT_EQ(second, 6u);
}

TEST(RandomTest, StartsOverWhenSeededAgain) {
  SeedEffects(1u);
  Discard(internal::EffectRandom().Below(64u));  // a number drawn before

  SeedEffects(1u);

  EXPECT_EQ(internal::EffectRandom().Below(64u), 25u);
}

}  // namespace
}  // namespace ledcube
