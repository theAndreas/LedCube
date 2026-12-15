// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/text/ring.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include <ostream>
#include <string>

#include "ledcube/text/glyph.h"

namespace ledcube::internal {
namespace {

// An index of the ring's track and the column it lies at.
struct RingCase {
  char const* name;
  uint8_t index;
  uint8_t x;
  uint8_t y;
};

void PrintTo(RingCase const& sample, std::ostream* out) { *out << sample.name; }

std::string NameOfRing(::testing::TestParamInfo<RingCase> const& info) {
  return info.param.name;
}

class ColumnOnRingTest : public ::testing::TestWithParam<RingCase> {};

TEST_P(ColumnOnRingTest, PlacesTheIndexOnTheRing) {
  RingCase const& sample{GetParam()};

  ColumnAt const at{ColumnOnRing(sample.index)};

  EXPECT_EQ(at.x, sample.x);
  EXPECT_EQ(at.y, sample.y);
}

INSTANTIATE_TEST_SUITE_P(
    Sides, ColumnOnRingTest,
    ::testing::Values(RingCase{"TheFrontsRight", 0u, 0u, 7u},
                      RingCase{"TheFrontsLeft", 7u, 0u, 0u},
                      RingCase{"TheLeftAfterItsCorner", 8u, 1u, 0u},
                      RingCase{"TheLeftsBack", 14u, 7u, 0u},
                      RingCase{"TheBackAfterItsCorner", 15u, 7u, 1u},
                      RingCase{"TheBacksRight", 21u, 7u, 7u},
                      RingCase{"TheRightAfterItsCorner", 22u, 6u, 7u},
                      RingCase{"TheLastBesideTheStart", 27u, 1u, 7u}),
    NameOfRing);

TEST(RingTest, TakesTheTwentyEightColumnsOfTheCubesEdge) {
  EXPECT_EQ(kRing.length, 28u);
}

}  // namespace
}  // namespace ledcube::internal
