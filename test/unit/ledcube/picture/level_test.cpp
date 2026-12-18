// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/picture/level.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include <string>

#include "test/support/fixtures/unit/ledcube/picture/level_fixture.h"

namespace ledcube::internal {
namespace {

/*!
 * Test that level 0, the first entry of the table, lights no bit plane.
 */
TEST(LevelTest, CodesNothingAtZero) { EXPECT_EQ(ToCode(0u), 0u); }

/*!
 * Test that level 1, the darkest lit, is code 1: bit plane 0 alone, a
 * fifteenth of the time.
 */
TEST(LevelTest, CodesTheDarkestLevelAsTheShortestPlane) {
  EXPECT_EQ(ToCode(1u), 1u);
}

/*!
 * Test that level 6 is code 7, as none of the 16 levels of the global
 * brightness rounds to code 6: 5.4 fifteenths round to 5, 6.8 to 7.
 */
TEST(LevelTest, SkipsACodeTooNearTheOneBelow) { EXPECT_EQ(ToCode(6u), 7u); }

/*!
 * Test that level 9 is code 13, the 14th of the 16 levels of the global
 * brightness rounded to a fifteenth.
 */
TEST(LevelTest, CodesTheLevelBelowTheFull) { EXPECT_EQ(ToCode(9u), 13u); }

/*!
 * Test that the full level is code 15, every bit plane lit.
 */
TEST(LevelTest, CodesTheFullLevelInEveryPlane) {
  EXPECT_EQ(ToCode(kMaxLevel), 15u);
}

/*!
 * Test that code 6, which no level has, reads as level 6, whose code 7 is the
 * least above it.
 */
TEST(LevelTest, ReadsACodeNoLevelHasAsTheLevelAbove) {
  EXPECT_EQ(ToLevel(6u), 6u);
}

/*!
 * Test that code 16, above the code of the full level, reads as the full level.
 */
TEST(LevelTest, ReadsACodeAboveTheFullAsTheFull) {
  EXPECT_EQ(ToLevel(16u), kMaxLevel);
}

/*!
 * Test that each of the 10 levels above 0 has a greater code than the one
 * below, so that no two look alike.
 */
TEST_P(LevelStepTest, CodesMoreThanTheLevelBelow) {
  uint8_t const level{GetParam()};
  uint8_t const below{static_cast<uint8_t>(level - 1u)};

  EXPECT_GT(ToCode(level), ToCode(below));
}

INSTANTIATE_TEST_SUITE_P(
    Levels, LevelStepTest, ::testing::Range(uint8_t{1u}, uint8_t{11u}),
    [](::testing::TestParamInfo<uint8_t> const& level_info) {
      return "Level" + std::to_string(level_info.param);
    });

/*!
 * Test that the code of each of the 11 levels reads back as that level.
 */
TEST_P(LevelCodeTest, ReadsItsCodeBackAsTheLevel) {
  uint8_t const level{GetParam()};

  EXPECT_EQ(ToLevel(ToCode(level)), level);
}

INSTANTIATE_TEST_SUITE_P(
    Levels, LevelCodeTest, ::testing::Range(uint8_t{0u}, uint8_t{11u}),
    [](::testing::TestParamInfo<uint8_t> const& level_info) {
      return "Level" + std::to_string(level_info.param);
    });

}  // namespace
}  // namespace ledcube::internal
