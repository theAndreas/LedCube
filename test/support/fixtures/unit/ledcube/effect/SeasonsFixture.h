// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/SeasonsTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_SEASONSFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_SEASONSFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include <array>

#include "ledcube/Frame.h"

namespace ledcube {

class SeasonsTest : public ::testing::Test {};

// The layer `z` of `frame`, row by row along y.
inline std::array<uint8_t, kLedsPerSide> RowsOf(Frame const& frame, uint8_t z) {
  std::array<uint8_t, kLedsPerSide> rows{};
  for (uint8_t y{0u}; y < kLedsPerSide; y++) {
    rows.at(y) = frame.GetVoxelsX(y, z);
  }
  return rows;
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_SEASONSFIXTURE_H_
