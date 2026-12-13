// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/hardware/brightness.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include <string>

namespace ledcube::internal {
namespace {

TEST(BrightnessTest, LightsNothingAtZero) { EXPECT_EQ(ToLitFraction(0u), 0u); }

TEST(BrightnessTest, LightsTheDarkestLevelOnTheLinearPartOfTheCurve) {
  EXPECT_EQ(ToLitFraction(1u), 484u);
}

TEST(BrightnessTest, LightsTheMiddleLevelAFifthOfTheTime) {
  EXPECT_EQ(ToLitFraction(8u), 13994u);
}

TEST(BrightnessTest, LightsTheLevelBelowTheFullAlmostAllOfTheTime) {
  EXPECT_EQ(ToLitFraction(14u), 54874u);
}

TEST(BrightnessTest, LightsTheFullLevelAllOfTheTime) {
  EXPECT_EQ(ToLitFraction(kMaxBrightness), 65535u);
}

TEST(FineBrightnessTest, LightsNothingAtZero) {
  EXPECT_EQ(ToFineLitFraction(0u), 0u);
}

TEST(FineBrightnessTest, LightsTheDarkestLevelASeventeenthOfTheCoarseOne) {
  EXPECT_EQ(ToFineLitFraction(1u), 28u);
}

TEST(FineBrightnessTest, LightsEverySeventeenthLevelAsTheCoarseOne) {
  EXPECT_EQ(ToFineLitFraction(136u), 13994u);
}

TEST(FineBrightnessTest, LightsALevelBetweenTwoCoarseOnesBetweenThem) {
  EXPECT_EQ(ToFineLitFraction(58u), 2495u);
}

TEST(FineBrightnessTest, LightsTheLevelBelowTheFullAlmostAllOfTheTime) {
  EXPECT_EQ(ToFineLitFraction(254u), 64907u);
}

TEST(FineBrightnessTest, LightsTheFullLevelAllOfTheTime) {
  EXPECT_EQ(ToFineLitFraction(kMaxFineBrightness), 65535u);
}

class FineBrightnessStepTest : public ::testing::TestWithParam<int> {};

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
