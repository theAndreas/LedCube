// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/CraneTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_CRANEFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_CRANEFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "test/support/frames.h"

namespace ledcube {

class CraneTest : public ::testing::Test {};

// The voxels `frame` lights in the layer `z` beside the two columns of the
// mast.
inline uint8_t CountBesideTheMast(Frame const& frame, uint8_t z) {
  uint8_t const mast{static_cast<uint8_t>(frame.GetVoxel(3u, 3u, z) +
                                          frame.GetVoxel(4u, 4u, z))};
  return static_cast<uint8_t>(CountLitInLayer(frame, z) - mast);
}

// The lowest layer in which `frame` lights a voxel beside the mast.
inline uint8_t LowestLayerOfTheLoad(Frame const& frame) {
  uint8_t z{0u};
  while ((z < kLastCoordinate) && (CountBesideTheMast(frame, z) == 0u)) {
    z++;
  }
  return z;
}

// Whether `frame` lights, at one place beside the mast, every layer from
// `lowest` up to the jib in layer 6: what hangs there hangs on the jib.
inline bool HangsStraightFromTheJib(Frame const& frame, uint8_t lowest) {
  bool hangs{false};
  for (uint8_t place{0u}; place < (kLedsPerSide * kLedsPerSide); place++) {
    auto const x{static_cast<uint8_t>(place % kLedsPerSide)};
    auto const y{static_cast<uint8_t>(place / kLedsPerSide)};
    bool const is_mast{(x == y) && ((x == 3u) || (x == 4u))};
    bool is_lit{!is_mast};
    for (uint8_t z{lowest}; z <= 6u; z++) {
      is_lit = is_lit && (frame.GetVoxel(x, y, z) != 0u);
    }
    hangs = hangs || is_lit;
  }
  return hangs;
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_CRANEFIXTURE_H_
