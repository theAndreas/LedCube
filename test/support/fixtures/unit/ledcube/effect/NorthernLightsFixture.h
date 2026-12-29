// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/NorthernLightsTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_NORTHERNLIGHTSFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_NORTHERNLIGHTSFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include <string>

#include "ledcube/Frame.h"
#include "test/support/frames.h"

namespace ledcube {

class NorthernLightsTest : public ::testing::Test {};

// A curtain of the lights: the first of the three rows it folds in, and the
// layer its rays begin at.
struct Hanging {
  uint8_t y;
  uint8_t bottom;
};

/*
 * The heights of the rays that `frame` lights of `curtain`, one after the other
 * along x, as "4 5 3 2 5 4 2 3"; "?" for one that folds in no column or in more
 * than one.
 */
inline std::string HeightsOfTheRays(Frame const& frame, Hanging curtain) {
  std::string heights;
  for (uint8_t x{0u}; x < kLedsPerSide; x++) {
    uint8_t rays{0u};
    uint8_t lit{0u};
    for (uint8_t fold{0u}; fold < 3u; fold++) {
      auto const y{static_cast<uint8_t>(curtain.y + fold)};
      bool const hangs{frame.GetVoxel(x, y, curtain.bottom) != 0u};
      rays = static_cast<uint8_t>(rays + (hangs ? 1u : 0u));
      for (uint8_t z{0u}; z < kLedsPerSide; z++) {
        lit = static_cast<uint8_t>(lit + frame.GetVoxel(x, y, z));
      }
    }
    heights +=
        ((x == 0u) ? "" : " ") + ((rays == 1u) ? std::to_string(lit) : "?");
  }
  return heights;
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_NORTHERNLIGHTSFIXTURE_H_
