// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/text/ring.h"

#include <gtest/gtest.h>

#include "ledcube/text/glyph.h"
#include "test/support/fixtures/unit/ledcube/text/ring_fixture.h"

namespace ledcube::internal {
namespace {

/*!
 * Test that the first and the last index of each side land on that side, where
 * an index that is off by one at a corner lands on the wrong one.
 */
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

/*!
 * Test that the ring is 28 columns long: 8 on each of the 4 sides, less the 4
 * corners that two sides share.
 */
TEST(RingTest, TakesTheTwentyEightColumnsOfTheCubesEdge) {
  EXPECT_EQ(kRing.length, 28u);
}

}  // namespace
}  // namespace ledcube::internal
