// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/MushroomTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_MUSHROOMFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_MUSHROOMFIXTURE_H_

#include <Utl.h>
#include <gtest/gtest.h>
#include <stdint.h>
#include <utl/bit.h>

#include "ledcube/Frame.h"
#include "test/support/frames.h"

namespace ledcube {

class MushroomTest : public ::testing::Test {};

// Whether the voxel at `x`, `y` lies besides the stalk, 2 voxels wide.
inline bool IsBesidesTheStalk(uint8_t x, uint8_t y) {
  return (x < 3u) || (x > 4u) || (y < 3u) || (y > 4u);
}

// Whether `frame` lights a voxel of layer `z` besides the stalk.
inline bool HasSporesInLayer(Frame const& frame, uint8_t z) {
  bool has_spores{false};
  for (uint8_t y{0u}; y < kLedsPerSide; y++) {
    for (uint8_t x{0u}; x < kLedsPerSide; x++) {
      bool const is_lit{frame.GetVoxel(x, y, z) != 0u};
      has_spores = has_spores || (is_lit && IsBesidesTheStalk(x, y));
    }
  }
  return has_spores;
}

// The layers below the cap of the open mushroom in `frame`, 0 to 4, in which
// spores are, a bit each.
inline uint8_t LayersWithSpores(Frame const& frame) {
  uint8_t layers{0u};
  for (uint8_t z{0u}; z < 5u; z++) {
    layers = utl::Bit<uint8_t>::WriteBit(layers, z, HasSporesInLayer(frame, z));
  }
  return layers;
}

// How many spores are below the cap of the open mushroom in `frame`.
inline uint16_t CountSpores(Frame const& frame) {
  uint16_t spores{0u};
  for (uint8_t z{0u}; z < 5u; z++) {
    spores = static_cast<uint16_t>(spores + CountLitInLayer(frame, z) - 4u);
  }
  return spores;
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_MUSHROOMFIXTURE_H_
