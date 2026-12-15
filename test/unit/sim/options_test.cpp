// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "sim/options.h"

#include <gtest/gtest.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/span.h>

#include <optional>

#include "test/support/fixtures/unit/sim/options_fixture.h"

namespace ledcube::sim {
namespace {

// Tests the program's name alone, as the terminal starts it without options.
TEST(OptionsTest, GivesTheSeedOtherwiseWithoutOptions) {
  utl::array<char const*, 1> const arguments{{"ledcube_sim"}};
  std::optional<uint32_t> const seed{ReadSeed(arguments, kOtherwise)};

  EXPECT_EQ(seed, std::optional<uint32_t>{kOtherwise});
}

// Tests a seed of two digits after the option.
TEST(OptionsTest, TakesTheSeedOfTheOption) {
  utl::array<char const*, 3> const arguments{{"ledcube_sim", "--seed", "42"}};
  std::optional<uint32_t> const seed{ReadSeed(arguments, kOtherwise)};

  EXPECT_EQ(seed, std::optional<uint32_t>{42u});
}

// Tests 0, the least seed, at the lower end of the range.
TEST(OptionsTest, TakesTheLeastSeed) {
  utl::array<char const*, 3> const arguments{{"ledcube_sim", "--seed", "0"}};
  std::optional<uint32_t> const seed{ReadSeed(arguments, kOtherwise)};

  EXPECT_EQ(seed, std::optional<uint32_t>{0u});
}

// Tests 2^32 - 1, the largest seed that 32 bits hold.
TEST(OptionsTest, TakesTheLargestSeed) {
  utl::array<char const*, 3> const arguments{
      {"ledcube_sim", "--seed", "4294967295"}};
  std::optional<uint32_t> const seed{ReadSeed(arguments, kOtherwise)};

  EXPECT_EQ(seed, std::optional<uint32_t>{4294967295u});
}

// Tests 2^32, one beyond the largest seed, which must not wrap to 0.
TEST(OptionsTest, RefusesASeedBeyond32Bits) {
  utl::array<char const*, 3> const arguments{
      {"ledcube_sim", "--seed", "4294967296"}};
  std::optional<uint32_t> const seed{ReadSeed(arguments, kOtherwise)};

  EXPECT_EQ(seed, std::nullopt);
}

// Tests a word in the place of the seed.
TEST(OptionsTest, RefusesASeedThatIsNoNumber) {
  utl::array<char const*, 3> const arguments{{"ledcube_sim", "--seed", "rain"}};
  std::optional<uint32_t> const seed{ReadSeed(arguments, kOtherwise)};

  EXPECT_EQ(seed, std::nullopt);
}

// Tests an empty argument after the option, which holds no digit.
TEST(OptionsTest, RefusesAnEmptySeed) {
  utl::array<char const*, 3> const arguments{{"ledcube_sim", "--seed", ""}};
  std::optional<uint32_t> const seed{ReadSeed(arguments, kOtherwise)};

  EXPECT_EQ(seed, std::nullopt);
}

// Tests a number followed by a letter, which a parse of the leading digits
// would take as 42.
TEST(OptionsTest, RefusesASeedFollowedByMore) {
  utl::array<char const*, 3> const arguments{{"ledcube_sim", "--seed", "42x"}};
  std::optional<uint32_t> const seed{ReadSeed(arguments, kOtherwise)};

  EXPECT_EQ(seed, std::nullopt);
}

// Tests -1, which a parse into an unsigned number would turn into 2^32 - 1.
TEST(OptionsTest, RefusesANegativeSeed) {
  utl::array<char const*, 3> const arguments{{"ledcube_sim", "--seed", "-1"}};
  std::optional<uint32_t> const seed{ReadSeed(arguments, kOtherwise)};

  EXPECT_EQ(seed, std::nullopt);
}

// Tests the option as the last argument, with nothing after it.
TEST(OptionsTest, RefusesTheOptionWithoutItsSeed) {
  utl::array<char const*, 2> const arguments{{"ledcube_sim", "--seed"}};
  std::optional<uint32_t> const seed{ReadSeed(arguments, kOtherwise)};

  EXPECT_EQ(seed, std::nullopt);
}

// Tests an option the simulator does not know, though a number follows it.
TEST(OptionsTest, RefusesAnotherOption) {
  utl::array<char const*, 3> const arguments{{"ledcube_sim", "--speed", "42"}};
  std::optional<uint32_t> const seed{ReadSeed(arguments, kOtherwise)};

  EXPECT_EQ(seed, std::nullopt);
}

// Tests a seed followed by a further argument.
TEST(OptionsTest, RefusesMoreAfterTheSeed) {
  utl::array<char const*, 4> const arguments{
      {"ledcube_sim", "--seed", "42", "--seed"}};
  std::optional<uint32_t> const seed{ReadSeed(arguments, kOtherwise)};

  EXPECT_EQ(seed, std::nullopt);
}

// Tests no arguments, not even the program's name that main() is given.
TEST(OptionsTest, RefusesNoArgumentsAtAll) {
  utl::span<char const* const> const arguments{};
  std::optional<uint32_t> const seed{ReadSeed(arguments, kOtherwise)};

  EXPECT_EQ(seed, std::nullopt);
}

}  // namespace
}  // namespace ledcube::sim
