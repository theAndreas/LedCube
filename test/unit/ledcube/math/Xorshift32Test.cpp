// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/math/Xorshift32.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "test/support/fixtures/unit/ledcube/math/Xorshift32Fixture.h"

namespace ledcube {
namespace {

// Tests the first three numbers of the paper's state, which a seed of 0
// stands in for, against those the paper gives.
TEST(Xorshift32Test, GivesTheNumbersOfMarsagliasPaperForASeedOfZero) {
  Xorshift32 random{kSeedOfThePaper};

  uint32_t const first{random()};
  uint32_t const second{random()};
  uint32_t const third{random()};

  EXPECT_EQ(first, 723471715u);
  EXPECT_EQ(second, 2497366906u);
  EXPECT_EQ(third, 2064144800u);
}

// Tests a seed of 1, which is mixed first, times 0x9E3779B9, and starts from
// that state.
TEST(Xorshift32Test, GivesTheNumbersOfASeedOfOne) {
  Xorshift32 random{1u};

  uint32_t const first{random()};
  uint32_t const second{random()};
  uint32_t const third{random()};

  EXPECT_EQ(first, 1359758873u);
  EXPECT_EQ(second, 3761132862u);
  EXPECT_EQ(third, 2075758394u);
}

// Tests two seeds next to each other, as analogRead() gives them, whose
// first numbers lie far apart.
TEST(Xorshift32Test, MixesNeighbouringSeeds) {
  Xorshift32 random{500u};
  Xorshift32 neighbour{501u};

  uint32_t const first{random()};
  uint32_t const neighbours_first{neighbour()};

  EXPECT_EQ(first, 1301786893u);
  EXPECT_EQ(neighbours_first, 174748565u);
}

// Tests a generator of a seed of 1 that the compiler makes, which gives the
// first number of one made at run time.
TEST(Xorshift32Test, IsMadeWhenCompiling) {
  // Made when compiling, as a global generator of a sketch is (M-5).
  constexpr Xorshift32 kMadeWhenCompiling{1u};
  Xorshift32 random{kMadeWhenCompiling};

  EXPECT_EQ(random(), 1359758873u);
}

// Tests a bound of 10 on the paper's first number: 723471715 % 10 is 5.
TEST(Xorshift32Test, DrawsANumberBelowTheBound) {
  Xorshift32 random{kSeedOfThePaper};

  EXPECT_EQ(random.Below(10u), 5u);
}

// Tests a bound of 1, the least that leaves a number to draw, 0.
TEST(Xorshift32Test, DrawsZeroBelowABoundOfOne) {
  Xorshift32 random{kSeedOfThePaper};

  EXPECT_EQ(random.Below(1u), 0u);
}

// Tests a bound of 0, below which no number lies: it gives 0, as documented,
// instead of dividing by 0.
TEST(Xorshift32Test, DrawsZeroForABoundOfZero) {
  Xorshift32 random{kSeedOfThePaper};

  EXPECT_EQ(random.Below(0u), 0u);
}

// Tests the largest bound, above every number but 2^32 - 1, so that the
// paper's first number comes as it is.
TEST(Xorshift32Test, DrawsTheNumberItselfBelowTheLargestBound) {
  Xorshift32 random{kSeedOfThePaper};

  EXPECT_EQ(random.Below(0xFFFFFFFFu), 723471715u);
}

}  // namespace
}  // namespace ledcube
