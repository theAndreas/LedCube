// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "sim/options.h"

#include <gtest/gtest.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/span.h>

#include <optional>

namespace ledcube::sim {
namespace {

constexpr uint32_t kOtherwise{12345u};

TEST(OptionsTest, GivesTheSeedOtherwiseWithoutOptions) {
  utl::array<char const*, 1> const arguments{{"ledcube_sim"}};
  std::optional<uint32_t> const seed{ReadSeed(arguments, kOtherwise)};

  EXPECT_EQ(seed, std::optional<uint32_t>{kOtherwise});
}

TEST(OptionsTest, TakesTheSeedOfTheOption) {
  utl::array<char const*, 3> const arguments{{"ledcube_sim", "--seed", "42"}};
  std::optional<uint32_t> const seed{ReadSeed(arguments, kOtherwise)};

  EXPECT_EQ(seed, std::optional<uint32_t>{42u});
}

TEST(OptionsTest, TakesTheLeastSeed) {
  utl::array<char const*, 3> const arguments{{"ledcube_sim", "--seed", "0"}};
  std::optional<uint32_t> const seed{ReadSeed(arguments, kOtherwise)};

  EXPECT_EQ(seed, std::optional<uint32_t>{0u});
}

TEST(OptionsTest, TakesTheLargestSeed) {
  utl::array<char const*, 3> const arguments{
      {"ledcube_sim", "--seed", "4294967295"}};
  std::optional<uint32_t> const seed{ReadSeed(arguments, kOtherwise)};

  EXPECT_EQ(seed, std::optional<uint32_t>{4294967295u});
}

TEST(OptionsTest, RefusesASeedBeyond32Bits) {
  utl::array<char const*, 3> const arguments{
      {"ledcube_sim", "--seed", "4294967296"}};
  std::optional<uint32_t> const seed{ReadSeed(arguments, kOtherwise)};

  EXPECT_EQ(seed, std::nullopt);
}

TEST(OptionsTest, RefusesASeedThatIsNoNumber) {
  utl::array<char const*, 3> const arguments{{"ledcube_sim", "--seed", "rain"}};
  std::optional<uint32_t> const seed{ReadSeed(arguments, kOtherwise)};

  EXPECT_EQ(seed, std::nullopt);
}

TEST(OptionsTest, RefusesAnEmptySeed) {
  utl::array<char const*, 3> const arguments{{"ledcube_sim", "--seed", ""}};
  std::optional<uint32_t> const seed{ReadSeed(arguments, kOtherwise)};

  EXPECT_EQ(seed, std::nullopt);
}

TEST(OptionsTest, RefusesASeedFollowedByMore) {
  utl::array<char const*, 3> const arguments{{"ledcube_sim", "--seed", "42x"}};
  std::optional<uint32_t> const seed{ReadSeed(arguments, kOtherwise)};

  EXPECT_EQ(seed, std::nullopt);
}

TEST(OptionsTest, RefusesANegativeSeed) {
  utl::array<char const*, 3> const arguments{{"ledcube_sim", "--seed", "-1"}};
  std::optional<uint32_t> const seed{ReadSeed(arguments, kOtherwise)};

  EXPECT_EQ(seed, std::nullopt);
}

TEST(OptionsTest, RefusesTheOptionWithoutItsSeed) {
  utl::array<char const*, 2> const arguments{{"ledcube_sim", "--seed"}};
  std::optional<uint32_t> const seed{ReadSeed(arguments, kOtherwise)};

  EXPECT_EQ(seed, std::nullopt);
}

TEST(OptionsTest, RefusesAnotherOption) {
  utl::array<char const*, 3> const arguments{{"ledcube_sim", "--speed", "42"}};
  std::optional<uint32_t> const seed{ReadSeed(arguments, kOtherwise)};

  EXPECT_EQ(seed, std::nullopt);
}

TEST(OptionsTest, RefusesMoreAfterTheSeed) {
  utl::array<char const*, 4> const arguments{
      {"ledcube_sim", "--seed", "42", "--seed"}};
  std::optional<uint32_t> const seed{ReadSeed(arguments, kOtherwise)};

  EXPECT_EQ(seed, std::nullopt);
}

TEST(OptionsTest, RefusesNoArgumentsAtAll) {
  utl::span<char const* const> const arguments{};
  std::optional<uint32_t> const seed{ReadSeed(arguments, kOtherwise)};

  EXPECT_EQ(seed, std::nullopt);
}

}  // namespace
}  // namespace ledcube::sim
