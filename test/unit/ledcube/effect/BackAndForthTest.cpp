// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/BackAndForth.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "test/support/fixtures/unit/ledcube/effect/BackAndForthFixture.h"

namespace ledcube::internal {
namespace {

/*!
 * Test that one made at run time, as an effect's member is, is at position 0
 * before the first step.
 */
TEST(BackAndForthTest, StartsAtZero) {
  BackAndForth const bounce{MadeTo(3u)};

  EXPECT_EQ(bounce.position(), 0u);
}

/*!
 * Test that a last of 3 is reached in as many steps.
 */
TEST(BackAndForthTest, CountsUpToItsLast) {
  BackAndForth bounce{3u};

  bounce.Step();
  bounce.Step();
  bounce.Step();

  EXPECT_EQ(bounce.position(), 3u);
}

/*!
 * Test that the step after the last goes down, to 2, rather than past it.
 */
TEST(BackAndForthTest, TurnsBackAtItsLast) {
  BackAndForth bounce{3u};
  bounce.Step();
  bounce.Step();
  bounce.Step();

  bounce.Step();

  EXPECT_EQ(bounce.position(), 2u);
}

/*!
 * Test that a round of a last of 2, two steps up and two down, ends only with
 * the last of them, back at 0.
 *
 * - The first three steps do not end the round.
 * - The fourth does, at position 0.
 */
TEST(BackAndForthTest, EndsARoundBackAtZero) {
  BackAndForth bounce{2u};
  ASSERT_FALSE(bounce.Step());
  ASSERT_FALSE(bounce.Step());
  ASSERT_FALSE(bounce.Step());

  EXPECT_TRUE(bounce.Step());
  EXPECT_EQ(bounce.position(), 0u);
}

/*!
 * Test that a last of 1, the least, whose round is two steps, goes up again at
 * the third.
 *
 * - The second step ends the round.
 * - The third ends none, and goes up to 1.
 */
TEST(BackAndForthTest, GoesUpAgainAfterARound) {
  BackAndForth bounce{1u};
  ASSERT_FALSE(bounce.Step());
  ASSERT_TRUE(bounce.Step());

  EXPECT_FALSE(bounce.Step());

  EXPECT_EQ(bounce.position(), 1u);
}

}  // namespace
}  // namespace ledcube::internal
