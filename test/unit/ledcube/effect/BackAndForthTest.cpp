// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/BackAndForth.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "test/support/fixtures/unit/ledcube/effect/BackAndForthFixture.h"

namespace ledcube::internal {
namespace {

// Tests the position before the first step, of one made at run time, as an
// effect's member is.
TEST(BackAndForthTest, StartsAtZero) {
  BackAndForth const bounce{MadeTo(3u)};

  EXPECT_EQ(bounce.position(), 0u);
}

// Tests a last of 3, reached in as many steps.
TEST(BackAndForthTest, CountsUpToItsLast) {
  BackAndForth bounce{3u};

  bounce.Step();
  bounce.Step();
  bounce.Step();

  EXPECT_EQ(bounce.position(), 3u);
}

// Tests the step after the last, which goes down rather than past it.
TEST(BackAndForthTest, TurnsBackAtItsLast) {
  BackAndForth bounce{3u};
  bounce.Step();
  bounce.Step();
  bounce.Step();

  bounce.Step();

  EXPECT_EQ(bounce.position(), 2u);
}

// Tests a last of 2: two steps up and two down, of which only the last ends the
// round.
TEST(BackAndForthTest, EndsARoundBackAtZero) {
  BackAndForth bounce{2u};
  ASSERT_FALSE(bounce.Step());
  ASSERT_FALSE(bounce.Step());
  ASSERT_FALSE(bounce.Step());

  EXPECT_TRUE(bounce.Step());
  EXPECT_EQ(bounce.position(), 0u);
}

// Tests a last of 1, the least, whose round is two steps: the third goes up
// again.
TEST(BackAndForthTest, GoesUpAgainAfterARound) {
  BackAndForth bounce{1u};
  ASSERT_FALSE(bounce.Step());
  ASSERT_TRUE(bounce.Step());

  EXPECT_FALSE(bounce.Step());

  EXPECT_EQ(bounce.position(), 1u);
}

}  // namespace
}  // namespace ledcube::internal
