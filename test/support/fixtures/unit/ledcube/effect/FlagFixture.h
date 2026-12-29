// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/FlagTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_FLAGFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_FLAGFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "test/support/frames.h"

namespace ledcube {

class FlagTest : public ::testing::Test {};

// The columns at `x` that `frame` lights through the 4 upper layers and in none
// below.
inline uint8_t ColumnsLitWhole(Frame const& frame, uint8_t x) {
  uint8_t columns{0u};
  for (uint8_t y{0u}; y < kLedsPerSide; y++) {
    bool const is_whole{GlyphColumnAt(frame, x, y) == 0x0Fu};
    columns = static_cast<uint8_t>(columns + (is_whole ? 1u : 0u));
  }
  return columns;
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_FLAGFIXTURE_H_
