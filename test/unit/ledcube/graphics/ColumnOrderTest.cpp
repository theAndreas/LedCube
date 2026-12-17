// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/graphics/ColumnOrder.h"

#include <gtest/gtest.h>

#include "ledcube/Frame.h"
#include "test/support/fixtures/unit/ledcube/graphics/ColumnOrderFixture.h"

namespace ledcube::internal {
namespace {

/*!
 * Test that the key 0x619 gives four columns, among them those at the first and
 * the last place, the places expected, so that a change of a round or of the
 * shuffle shows.
 */
TEST(ColumnOrderTest, PlacesTheColumnsByTheKey) {
  ColumnOrder const order{0x619u};

  EXPECT_EQ(order.PlaceOf(Voxel{7u, 0u, 0u}), 0u);
  EXPECT_EQ(order.PlaceOf(Voxel{5u, 5u, 0u}), 1u);
  EXPECT_EQ(order.PlaceOf(Voxel{0u, 0u, 0u}), 23u);
  EXPECT_EQ(order.PlaceOf(Voxel{4u, 4u, 0u}), 63u);
}

/*!
 * Test that the key 0 places the two columns that 0x619 places first and last
 * elsewhere, so that the key is read at all.
 */
TEST(ColumnOrderTest, PlacesThemOtherwiseByAnotherKey) {
  ColumnOrder const order{0x000u};

  EXPECT_EQ(order.PlaceOf(Voxel{7u, 0u, 0u}), 38u);
  EXPECT_EQ(order.PlaceOf(Voxel{4u, 4u, 0u}), 15u);
}

/*!
 * Test that 0xF619, which differs from 0x619 in its highest 4 bits alone,
 * places first the column that 0x619 places first.
 */
TEST(ColumnOrderTest, ReadsOnlyTheLowest12BitsOfTheKey) {
  ColumnOrder const order{0xF619u};

  EXPECT_EQ(order.PlaceOf(Voxel{7u, 0u, 0u}), 0u);
}

/*!
 * Test that a voxel at z 5 of the column that the key 0x619 places first takes
 * the place of that column.
 */
TEST(ColumnOrderTest, ReadsNotTheZOfAColumn) {
  ColumnOrder const order{0x619u};

  EXPECT_EQ(order.PlaceOf(Voxel{7u, 0u, 5u}), 0u);
}

/*!
 * Test that the 64 columns take all 64 places, for the lowest and the highest
 * key and two between them.
 */
TEST_P(ColumnOrderKeyTest, GivesEachColumnAPlaceOfItsOwn) {
  ColumnOrder const order{GetParam()};

  EXPECT_EQ(PlacesTakenBy(order), Places::Invert(0u));
}

INSTANTIATE_TEST_SUITE_P(Keys, ColumnOrderKeyTest,
                         ::testing::Values(0x000u, 0x619u, 0xA5Cu, 0xFFFu));

}  // namespace
}  // namespace ledcube::internal
