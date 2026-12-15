// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/hardware/brightness.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include <string>

namespace ledcube::internal {
namespace {

// Tests level 0, the first entry of the table: dark.
TEST(BrightnessTest, LightsNothingAtZero) { EXPECT_EQ(ToLitFraction(0u), 0u); }

// Tests level 1, where L* is below 8 and Y is L* / 903.3: 484 of 65536.
TEST(BrightnessTest, LightsTheDarkestLevelOnTheLinearPartOfTheCurve) {
  EXPECT_EQ(ToLitFraction(1u), 484u);
}

// Tests level 8, 13994 of 65536, which the eye takes for half the full.
TEST(BrightnessTest, LightsTheMiddleLevelAFifthOfTheTime) {
  EXPECT_EQ(ToLitFraction(8u), 13994u);
}

// Tests level 14, the last entry computed on the cubic part of the curve.
TEST(BrightnessTest, LightsTheLevelBelowTheFullAlmostAllOfTheTime) {
  EXPECT_EQ(ToLitFraction(14u), 54874u);
}

// Tests the full level, 65535, the greatest a uint16_t holds, not 65536.
TEST(BrightnessTest, LightsTheFullLevelAllOfTheTime) {
  EXPECT_EQ(ToLitFraction(kMaxBrightness), 65535u);
}

// Tests level 0 of 256, a multiple of 17, which takes the table's entry alone.
TEST(FineBrightnessTest, LightsNothingAtZero) {
  EXPECT_EQ(ToFineLitFraction(0u), 0u);
}

// Tests level 1 of 256, a seventeenth of the way from 0 to 484: 28.
TEST(FineBrightnessTest, LightsTheDarkestLevelASeventeenthOfTheCoarseOne) {
  EXPECT_EQ(ToFineLitFraction(1u), 28u);
}

// Tests level 136, 8 times 17, which is coarse level 8 exactly.
TEST(FineBrightnessTest, LightsEverySeventeenthLevelAsTheCoarseOne) {
  EXPECT_EQ(ToFineLitFraction(136u), 13994u);
}

// Tests level 58, 7 of the 17 steps from coarse level 3 to 4:
// 1959 + 1302 * 7 / 17.
TEST(FineBrightnessTest, LightsALevelBetweenTwoCoarseOnesBetweenThem) {
  EXPECT_EQ(ToFineLitFraction(58u), 2495u);
}

// Tests level 254, 16 of the 17 steps from coarse level 14 to the full.
TEST(FineBrightnessTest, LightsTheLevelBelowTheFullAlmostAllOfTheTime) {
  EXPECT_EQ(ToFineLitFraction(254u), 64907u);
}

// Tests level 255, 15 times 17, which has no level above to take a step to.
TEST(FineBrightnessTest, LightsTheFullLevelAllOfTheTime) {
  EXPECT_EQ(ToFineLitFraction(kMaxFineBrightness), 65535u);
}

class FineBrightnessStepTest : public ::testing::TestWithParam<int> {};

// Tests each of the 255 levels against the one below: no step of the straight
// lines between the 16 may round to none, the darkest above all.
TEST_P(FineBrightnessStepTest, LightsLongerThanTheLevelBelow) {
  uint8_t const level{static_cast<uint8_t>(GetParam())};
  uint8_t const below{static_cast<uint8_t>(level - 1u)};

  EXPECT_GT(ToFineLitFraction(level), ToFineLitFraction(below));
}

INSTANTIATE_TEST_SUITE_P(Levels, FineBrightnessStepTest,
                         ::testing::Range(1, 256),
                         [](::testing::TestParamInfo<int> const& level_info) {
                           return "Level" + std::to_string(level_info.param);
                         });

class BrightnessStepTest : public ::testing::TestWithParam<uint8_t> {};

// Tests each of the 15 levels against the one below, so that the table rises
// throughout.
TEST_P(BrightnessStepTest, LightsLongerThanTheLevelBelow) {
  uint8_t const level{GetParam()};
  uint8_t const below{static_cast<uint8_t>(level - 1u)};

  EXPECT_GT(ToLitFraction(level), ToLitFraction(below));
}

INSTANTIATE_TEST_SUITE_P(
    Levels, BrightnessStepTest, ::testing::Range(uint8_t{1u}, uint8_t{16u}),
    [](::testing::TestParamInfo<uint8_t> const& level_info) {
      return "Level" + std::to_string(level_info.param);
    });

}  // namespace
}  // namespace ledcube::internal
