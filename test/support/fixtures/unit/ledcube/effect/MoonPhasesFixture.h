// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/MoonPhasesTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_MOONPHASESFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_MOONPHASESFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include <string>

#include "ledcube/Frame.h"
#include "test/support/frames.h"

namespace ledcube {

class MoonPhasesTest : public ::testing::Test {};

// The coordinates of the corner `star` of the cube, along x first.
struct Star {
  explicit Star(uint8_t star)
      : x{((star % 2u) == 0u) ? uint8_t{0u} : kLastCoordinate},
        y{(((star / 2u) % 2u) == 0u) ? uint8_t{0u} : kLastCoordinate},
        z{(star < 4u) ? uint8_t{0u} : kLastCoordinate} {}
  uint8_t x;
  uint8_t y;
  uint8_t z;
};

// The voxels `frame` lights at x `from` and the three after it, but the stars.
inline uint16_t CountOfTheMoon(Frame const& frame, uint8_t from) {
  uint16_t lit{0u};
  for (uint8_t aside{0u}; aside < 4u; aside++) {
    auto const x{static_cast<uint8_t>(from + aside)};
    lit = static_cast<uint16_t>(lit + CountLitAtX(frame, x));
  }
  for (uint8_t i{0u}; i < 8u; i++) {
    Star const star{i};
    bool const is_there{(star.x >= from) && (star.x < (from + 4u))};
    uint8_t const counted{is_there ? frame.GetVoxel(star.x, star.y, star.z)
                                   : uint8_t{0u}};
    lit = static_cast<uint16_t>(lit - counted);
  }
  return lit;
}

// The corners of the cube that `frame` leaves dark, one after the other, as
// "x7 y0 z0".
inline std::string StarOutIn(Frame const& frame) {
  std::string out;
  for (uint8_t i{0u}; i < 8u; i++) {
    Star const star{i};
    if (frame.GetVoxel(star.x, star.y, star.z) == 0u) {
      out += "x" + std::to_string(star.x) + " y" + std::to_string(star.y) +
             " z" + std::to_string(star.z);
    }
  }
  return out;
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_MOONPHASESFIXTURE_H_
