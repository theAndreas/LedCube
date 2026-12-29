// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/LighthouseTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_LIGHTHOUSEFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_LIGHTHOUSEFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include <string>

#include "ledcube/Frame.h"

namespace ledcube {

class LighthouseTest : public ::testing::Test {};

// The voxels `frame` lights in the beam's layer 5 at `x`.
inline uint8_t CountInColumnOfTheBeam(Frame const& frame, uint8_t x) {
  uint8_t lit{0u};
  for (uint8_t y{0u}; y < kLedsPerSide; y++) {
    lit = static_cast<uint8_t>(lit + frame.GetVoxel(x, y, 5u));
  }
  return lit;
}

// The side faces that `frame` lights in layer 5, one after the other: "x0" for
// the one at x 0.
inline std::string FacesOfTheBeam(Frame const& frame) {
  std::string faces{};
  uint8_t const at_x0{CountInColumnOfTheBeam(frame, 0u)};
  uint8_t const at_x7{CountInColumnOfTheBeam(frame, 7u)};
  faces += (at_x0 != 0u) ? "x0" : "";
  faces += (at_x7 != 0u) ? "x7" : "";
  faces += (frame.GetVoxelsX(0u, 5u) != 0u) ? "y0" : "";
  faces += (frame.GetVoxelsX(7u, 5u) != 0u) ? "y7" : "";
  return faces;
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_LIGHTHOUSEFIXTURE_H_
