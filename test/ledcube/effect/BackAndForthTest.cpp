// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/BackAndForth.h"

#include <gtest/gtest.h>
#include <stdint.h>

namespace ledcube::internal {
namespace {

// Made of a `last` known only at run time, as an effect's member is made
// when the effect is, so that the constructor runs at all.
BackAndForth MadeTo(uint8_t last) { return BackAndForth{last}; }

TEST(BackAndForthTest, StartsAtZero) {
  BackAndForth const bounce{MadeTo(3u)};

  EXPECT_EQ(bounce.position(), 0u);
}

TEST(BackAndForthTest, CountsUpToItsLast) {
  BackAndForth bounce{3u};

  bounce.Step();
  bounce.Step();
  bounce.Step();

  EXPECT_EQ(bounce.position(), 3u);
}

TEST(BackAndForthTest, TurnsBackAtItsLast) {
  BackAndForth bounce{3u};
  bounce.Step();
  bounce.Step();
  bounce.Step();

  bounce.Step();

  EXPECT_EQ(bounce.position(), 2u);
}

TEST(BackAndForthTest, EndsARoundBackAtZero) {
  BackAndForth bounce{2u};
  ASSERT_FALSE(bounce.Step());
  ASSERT_FALSE(bounce.Step());
  ASSERT_FALSE(bounce.Step());

  EXPECT_TRUE(bounce.Step());
  EXPECT_EQ(bounce.position(), 0u);
}

TEST(BackAndForthTest, GoesUpAgainAfterARound) {
  BackAndForth bounce{1u};
  ASSERT_FALSE(bounce.Step());
  ASSERT_TRUE(bounce.Step());

  EXPECT_FALSE(bounce.Step());

  EXPECT_EQ(bounce.position(), 1u);
}

}  // namespace
}  // namespace ledcube::internal
