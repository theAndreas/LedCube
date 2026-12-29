// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/SpiderTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_SPIDERFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_SPIDERFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include <array>
#include <bitset>

#include "ledcube/Frame.h"
#include "test/support/frames.h"

namespace ledcube {

class SpiderTest : public ::testing::Test {};

// The lowest layer of the spider's body in `frame`, at the column by x 4 and
// y 4, which the thread does not pass; 8 where there is none.
inline uint8_t LowestLayerOfTheBody(Frame const& frame) {
  uint8_t z{0u};
  while ((z < kLedsPerSide) && (frame.GetVoxel(4u, 4u, z) == 0u)) {
    z++;
  }
  return z;
}

// A column of the cube, along z.
struct LegColumn {
  uint8_t x;
  uint8_t y;
};

// The columns of the four knees and the eight feet that `frame` lights by one
// voxel each.
inline uint8_t CountLegs(Frame const& frame) {
  constexpr std::array<LegColumn, 12u> kColumns{{{2u, 2u},
                                                 {5u, 2u},
                                                 {2u, 5u},
                                                 {5u, 5u},
                                                 {1u, 2u},
                                                 {6u, 2u},
                                                 {1u, 5u},
                                                 {6u, 5u},
                                                 {2u, 1u},
                                                 {5u, 1u},
                                                 {2u, 6u},
                                                 {5u, 6u}}};
  uint8_t legs{0u};
  for (LegColumn const& place : kColumns) {
    uint8_t const column{GlyphColumnAt(frame, place.x, place.y)};
    bool const is_one{std::bitset<8>{column}.count() == 1u};
    legs = static_cast<uint8_t>(legs + (is_one ? 1u : 0u));
  }
  return legs;
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_SPIDERFIXTURE_H_
