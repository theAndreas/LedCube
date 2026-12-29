// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/DripstoneCaveTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_DRIPSTONECAVEFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_DRIPSTONECAVEFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

class DripstoneCaveTest : public ::testing::Test {};

// How many columns along z `frame` lights from the floor to the ceiling.
inline uint8_t CountColumns(Frame const& frame) {
  uint8_t columns{0u};
  for (uint8_t y{0u}; y < kLedsPerSide; y++) {
    for (uint8_t x{0u}; x < kLedsPerSide; x++) {
      columns = static_cast<uint8_t>(
          columns + ((frame.GetVoxelsZ(x, y) == 0xFFu) ? 1u : 0u));
    }
  }
  return columns;
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_DRIPSTONECAVEFIXTURE_H_
