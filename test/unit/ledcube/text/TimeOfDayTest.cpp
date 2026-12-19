// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/text/TimeOfDay.h"

#include <gtest/gtest.h>

#include "test/support/fixtures/unit/ledcube/text/TimeOfDayFixture.h"

namespace ledcube {
namespace {

/*!
 * Test that a time lies within the day from 0:00 to 23:59, and not with an
 * hour from 24 or a minute from 60, each alone or both.
 */
TEST_P(IsWithinTheDayTest, TellsATimeWithinTheDay) {
  WithinTheDayCase const& sample{GetParam()};

  EXPECT_EQ(internal::IsWithinTheDay(sample.time), sample.expected);
}

INSTANTIATE_TEST_SUITE_P(
    Times, IsWithinTheDayTest,
    ::testing::Values(
        WithinTheDayCase{"Midnight", TimeOfDay{0u, 0u}, true},
        WithinTheDayCase{"TheLastMinute", TimeOfDay{23u, 59u}, true},
        WithinTheDayCase{"Hour24", TimeOfDay{24u, 0u}, false},
        WithinTheDayCase{"Minute60", TimeOfDay{23u, 60u}, false},
        WithinTheDayCase{"BothBeyond", TimeOfDay{255u, 255u}, false}),
    NameOfWithinTheDay);

/*!
 * Test that whether a time lies within the day is computed where the
 * compiler computes it.
 */
TEST(IsWithinTheDayTest, IsComputedWhenCompiling) {
  static_assert(internal::IsWithinTheDay(TimeOfDay{12u, 0u}), "noon");
  EXPECT_FALSE(internal::IsWithinTheDay(TimeOfDay{24u, 0u}));
}

}  // namespace
}  // namespace ledcube
