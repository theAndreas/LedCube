// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/SlinkyTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_SLINKYFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_SLINKYFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include <string>

#include "ledcube/Frame.h"
#include "test/support/frames.h"

namespace ledcube {

class SlinkyTest : public ::testing::Test {};

// The quarter of the cube in which `frame` lights a pile of three rings in the
// layers 3 to 5, 12 voxels each, as "x4 y0"; "none" where there is none.
inline std::string QuarterOfTheSpring(Frame const& frame) {
  for (uint8_t quarter{0u}; quarter < 4u; quarter++) {
    uint8_t const x{((quarter % 2u) == 0u) ? uint8_t{0u} : uint8_t{4u}};
    uint8_t const y{(quarter < 2u) ? uint8_t{0u} : uint8_t{4u}};
    auto const far_x{static_cast<uint8_t>(x + 3u)};
    auto const far_y{static_cast<uint8_t>(y + 3u)};
    // The top layer is bit 0 of a column, so that these are 3 to 5.
    bool const is_near{GlyphColumnAt(frame, x, y) == 0x1Cu};
    bool const is_far{GlyphColumnAt(frame, far_x, far_y) == 0x1Cu};
    if (is_near && is_far) {
      return "x" + std::to_string(x) + " y" + std::to_string(y);
    }
  }
  return "none";
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_SLINKYFIXTURE_H_
