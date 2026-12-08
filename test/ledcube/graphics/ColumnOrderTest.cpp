// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/graphics/ColumnOrder.h"

#include <Utl.h>
#include <gtest/gtest.h>
#include <stdint.h>
#include <utl/bit.h>

#include "ledcube/Frame.h"

namespace ledcube::internal {
namespace {

using Places = utl::Bit<uint64_t>;

// The places the order gives the 64 columns, a bit each.
uint64_t PlacesTakenBy(ColumnOrder const& order) {
  uint64_t taken{0u};
  for (uint8_t y{0u}; y < kLedsPerSide; y++) {
    for (uint8_t x{0u}; x < kLedsPerSide; x++) {
      uint8_t const place{order.PlaceOf(Voxel{x, y, 0u})};
      taken = Places::SetBit(taken, place);
    }
  }
  return taken;
}

TEST(ColumnOrderTest, PlacesTheColumnsByTheKey) {
  ColumnOrder const order{0x619u};

  EXPECT_EQ(order.PlaceOf(Voxel{7u, 0u, 0u}), 0u);
  EXPECT_EQ(order.PlaceOf(Voxel{5u, 5u, 0u}), 1u);
  EXPECT_EQ(order.PlaceOf(Voxel{0u, 0u, 0u}), 23u);
  EXPECT_EQ(order.PlaceOf(Voxel{4u, 4u, 0u}), 63u);
}

TEST(ColumnOrderTest, PlacesThemOtherwiseByAnotherKey) {
  ColumnOrder const order{0x000u};

  EXPECT_EQ(order.PlaceOf(Voxel{7u, 0u, 0u}), 38u);
  EXPECT_EQ(order.PlaceOf(Voxel{4u, 4u, 0u}), 15u);
}

TEST(ColumnOrderTest, ReadsOnlyTheLowest12BitsOfTheKey) {
  ColumnOrder const order{0xF619u};

  EXPECT_EQ(order.PlaceOf(Voxel{7u, 0u, 0u}), 0u);
}

TEST(ColumnOrderTest, ReadsNotTheZOfAColumn) {
  ColumnOrder const order{0x619u};

  EXPECT_EQ(order.PlaceOf(Voxel{7u, 0u, 5u}), 0u);
}

class ColumnOrderKeyTest : public ::testing::TestWithParam<uint16_t> {};

TEST_P(ColumnOrderKeyTest, GivesEachColumnAPlaceOfItsOwn) {
  ColumnOrder const order{GetParam()};

  EXPECT_EQ(PlacesTakenBy(order), Places::Invert(0u));
}

INSTANTIATE_TEST_SUITE_P(Keys, ColumnOrderKeyTest,
                         ::testing::Values(0x000u, 0x619u, 0xA5Cu, 0xFFFu));

}  // namespace
}  // namespace ledcube::internal
