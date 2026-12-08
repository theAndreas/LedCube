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
