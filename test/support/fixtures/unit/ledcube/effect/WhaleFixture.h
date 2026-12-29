// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/WhaleTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_WHALEFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_WHALEFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>
#include <utl/bit.h>

#include "ledcube/Frame.h"

namespace ledcube {

class WhaleTest : public ::testing::Test {};

// The layers, a bit each, that `frame` lights between the waves at y 0 and 7.
inline uint8_t LayersOfTheWhale(Frame const& frame) {
  uint8_t layers{0u};
  for (uint8_t z{0u}; z < kLedsPerSide; z++) {
    for (uint8_t y{1u}; y < kLastCoordinate; y++) {
      bool const is_lit{frame.GetVoxelsX(y, z) != 0u};
      layers = is_lit ? utl::Bit<uint8_t>::SetBit(layers, z) : layers;
    }
  }
  return layers;
}

// The layers above the surface that `frame` lights at the blowhole, a bit each.
inline uint8_t SpoutOf(Frame const& frame) {
  uint8_t const column{frame.GetVoxelsZ(5u, 3u)};
  return static_cast<uint8_t>((column / 0x20u) * 0x20u);
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_WHALEFIXTURE_H_
