// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/DrawbridgeTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_DRAWBRIDGEFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_DRAWBRIDGEFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include <string>

#include "ledcube/Frame.h"

namespace ledcube {

class DrawbridgeTest : public ::testing::Test {};

// The place of the end of the bridge in `frame`, as "7 2" for x 7 and z 2: the
// farthest from its hinge at x 2, z 2 of what is lit at y 2, where no rider is.
inline std::string EndOfTheBridge(Frame const& frame) {
  uint8_t farthest{0u};
  std::string end;
  for (uint8_t z{2u}; z < kLedsPerSide; z++) {
    for (uint8_t x{2u}; x < kLedsPerSide; x++) {
      auto const along{static_cast<uint8_t>(x - 2u)};
      auto const up{static_cast<uint8_t>(z - 2u)};
      auto const squared{static_cast<uint8_t>((along * along) + (up * up))};
      if ((frame.GetVoxel(x, 2u, z) != 0u) && (squared > farthest)) {
        farthest = squared;
        end = std::to_string(x) + " " + std::to_string(z);
      }
    }
  }
  return end;
}

// The rows along x at `y` from layer 7 down to layer 3, as "02 04 08 30 40".
inline std::string PictureOfTheSide(Frame const& frame, uint8_t y) {
  std::string const digits{"0123456789ABCDEF"};
  std::string picture;
  for (uint8_t z{7u}; z > 2u; z--) {
    uint8_t const row{frame.GetVoxelsX(y, z)};
    picture += (z == 7u) ? "" : " ";
    picture += digits[row / 16u];
    picture += digits[row % 16u];
  }
  return picture;
}

// The row along x that `frame` lights of the rider's body, in layer 4, where
// the bridge is down.
inline uint8_t PlaceOfTheRider(Frame const& frame) {
  return frame.GetVoxelsX(3u, 4u);
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_DRAWBRIDGEFIXTURE_H_
