// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/SolarEclipseTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_SOLARECLIPSEFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_SOLARECLIPSEFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include <string>

#include "ledcube/Frame.h"

namespace ledcube {

class SolarEclipseTest : public ::testing::Test {};

// The row along x through the middle of the sun that `frame` lights at y 2, a
// plane of the sun that the corona does not reach.
inline uint8_t WidthOfTheSun(Frame const& frame) {
  return frame.GetVoxelsX(2u, 3u);
}

// The rows along x at `y`, from the lowest layer to the highest, as
// "00 3C 42 42 42 42 3C 00".
inline std::string PictureOfTheCorona(Frame const& frame, uint8_t y) {
  std::string const digits{"0123456789ABCDEF"};
  std::string picture;
  for (uint8_t z{0u}; z < kLedsPerSide; z++) {
    uint8_t const row{frame.GetVoxelsX(y, z)};
    picture += (z == 0u) ? "" : " ";
    picture += digits[row / 16u];
    picture += digits[row % 16u];
  }
  return picture;
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_SOLARECLIPSEFIXTURE_H_
