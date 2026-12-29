// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/SaturnTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_SATURNFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_SATURNFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/math/distance.h"

namespace ledcube {

class SaturnTest : public ::testing::Test {};

// A shell about the center: the squared distances, in half voxels, it begins
// and ends at.
struct Shell {
  uint8_t from;
  uint8_t to;
};

// The voxels of `shell` that `frame` lights.
inline uint16_t CountLitInShell(Frame const& frame, Shell shell) {
  uint16_t lit{0u};
  for (uint8_t z{0u}; z < kLedsPerSide; z++) {
    for (uint8_t y{0u}; y < kLedsPerSide; y++) {
      for (uint8_t x{0u}; x < kLedsPerSide; x++) {
        uint8_t const distance{SquaredDistanceToCenter(x, y, z)};
        bool const is_within{(distance >= shell.from) &&
                             (distance <= shell.to)};
        bool const is_lit{is_within && (frame.GetVoxel(x, y, z) != 0u)};
        lit = static_cast<uint16_t>(lit + (is_lit ? 1u : 0u));
      }
    }
  }
  return lit;
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_SATURNFIXTURE_H_
