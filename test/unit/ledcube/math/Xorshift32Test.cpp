// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/math/Xorshift32.h"

#include <gtest/gtest.h>
#include <stdint.h>

namespace ledcube {
namespace {

// A seed of 0 takes the state Marsaglia's paper, "Xorshift RNGs" (2003),
// starts from, 2463534242, whose first number it gives as 723471715.
constexpr uint32_t kSeedOfThePaper{0u};

// Made when compiling, as a global generator of a sketch is (M-5).
constexpr Xorshift32 kMadeWhenCompiling{1u};

TEST(Xorshift32Test, GivesTheNumbersOfMarsagliasPaperForASeedOfZero) {
  Xorshift32 random{kSeedOfThePaper};

  uint32_t const first{random()};
  uint32_t const second{random()};
  uint32_t const third{random()};

  EXPECT_EQ(first, 723471715u);
  EXPECT_EQ(second, 2497366906u);
  EXPECT_EQ(third, 2064144800u);
}

// The seed is mixed first, times 0x9E3779B9: a seed of 1 starts from that.
TEST(Xorshift32Test, GivesTheNumbersOfASeedOfOne) {
  Xorshift32 random{1u};

  uint32_t const first{random()};
  uint32_t const second{random()};
  uint32_t const third{random()};

  EXPECT_EQ(first, 1359758873u);
  EXPECT_EQ(second, 3761132862u);
  EXPECT_EQ(third, 2075758394u);
}

// Two seeds next to each other, as analogRead() gives them, start far
// apart.
TEST(Xorshift32Test, MixesNeighbouringSeeds) {
  Xorshift32 random{500u};
  Xorshift32 neighbour{501u};

  uint32_t const first{random()};
  uint32_t const neighbours_first{neighbour()};

  EXPECT_EQ(first, 1301786893u);
  EXPECT_EQ(neighbours_first, 174748565u);
}

TEST(Xorshift32Test, IsMadeWhenCompiling) {
  Xorshift32 random{kMadeWhenCompiling};

  EXPECT_EQ(random(), 1359758873u);
}

// 723471715 % 10.
TEST(Xorshift32Test, DrawsANumberBelowTheBound) {
  Xorshift32 random{kSeedOfThePaper};

  EXPECT_EQ(random.Below(10u), 5u);
}

TEST(Xorshift32Test, DrawsZeroBelowABoundOfOne) {
  Xorshift32 random{kSeedOfThePaper};

  EXPECT_EQ(random.Below(1u), 0u);
}

TEST(Xorshift32Test, DrawsZeroForABoundOfZero) {
  Xorshift32 random{kSeedOfThePaper};

  EXPECT_EQ(random.Below(0u), 0u);
}

TEST(Xorshift32Test, DrawsTheNumberItselfBelowTheLargestBound) {
  Xorshift32 random{kSeedOfThePaper};

  EXPECT_EQ(random.Below(0xFFFFFFFFu), 723471715u);
}

}  // namespace
}  // namespace ledcube
