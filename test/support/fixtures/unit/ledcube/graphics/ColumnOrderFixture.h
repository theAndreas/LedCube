// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/graphics/ColumnOrderTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_GRAPHICS_COLUMNORDERFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_GRAPHICS_COLUMNORDERFIXTURE_H_

#include <Utl.h>
#include <gtest/gtest.h>
#include <stdint.h>
#include <utl/bit.h>

#include "ledcube/Frame.h"
#include "ledcube/graphics/ColumnOrder.h"

namespace ledcube::internal {

using Places = utl::Bit<uint64_t>;

// The places the order gives the 64 columns, a bit each.
inline uint64_t PlacesTakenBy(ColumnOrder const& order) {
  uint64_t taken{0u};
  for (uint8_t y{0u}; y < kLedsPerSide; y++) {
    for (uint8_t x{0u}; x < kLedsPerSide; x++) {
      uint8_t const place{order.PlaceOf(Voxel{x, y, 0u})};
      taken = Places::SetBit(taken, place);
    }
  }
  return taken;
}

class ColumnOrderKeyTest : public ::testing::TestWithParam<uint16_t> {};

}  // namespace ledcube::internal

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_GRAPHICS_COLUMNORDERFIXTURE_H_
