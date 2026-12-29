// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/CandleTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_CANDLEFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_CANDLEFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>
#include <utl/bit.h>

#include "ledcube/Frame.h"
#include "test/support/frames.h"

namespace ledcube {

class CandleTest : public ::testing::Test {};

// The layers of the candle in `frame`: those of 12 voxels from the floor on.
inline uint8_t LayersOfTheCandle(Frame const& frame) {
  uint8_t layers{0u};
  while ((layers < kLedsPerSide) && (CountLitInLayer(frame, layers) == 12u)) {
    layers++;
  }
  return layers;
}

// The rows along y that `frame` lights in the layer `z`, on one another: bit x
// where a voxel at x is lit.
inline uint8_t LitAlongX(Frame const& frame, uint8_t z) {
  uint8_t lit{0u};
  for (uint8_t y{0u}; y < kLedsPerSide; y++) {
    lit = utl::Bit<uint8_t>::Combine(lit, frame.GetVoxelsX(y, z));
  }
  return lit;
}

// The rows of the layer `z` in which `frame` lights a voxel: bit y for that at
// y.
inline uint8_t LitAlongY(Frame const& frame, uint8_t z) {
  uint8_t lit{0u};
  for (uint8_t y{0u}; y < kLedsPerSide; y++) {
    if (frame.GetVoxelsX(y, z) != 0u) {
      lit = utl::Bit<uint8_t>::SetBit(lit, y);
    }
  }
  return lit;
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_CANDLEFIXTURE_H_
