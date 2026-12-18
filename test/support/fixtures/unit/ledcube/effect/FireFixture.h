// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/FireTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_FIREFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_FIREFIXTURE_H_

#include <Utl.h>
#include <gtest/gtest.h>
#include <stdint.h>
#include <utl/bit.h>

#include <vector>

#include "ledcube/Frame.h"
#include "ledcube/effect/Fire.h"
#include "ledcube/effect/random.h"

namespace ledcube {

inline void StepBy(Fire& fire, uint16_t steps) {
  for (uint16_t i{0u}; i < steps; i++) {
    fire.Step();
  }
}

// The voxels of the column at `x` and `y` above the embers of the bottom
// layer, a bit each: the sparks in it.
inline uint8_t SparksAt(Frame const& frame, uint8_t x, uint8_t y) {
  constexpr uint8_t kAboveTheBottom{0xFEu};
  return utl::Bit<uint8_t>::ReadBitGroup(frame.GetVoxelsZFast(x, y),
                                         kAboveTheBottom);
}

// The voxels lit in layer `z` of `frame`.
inline uint8_t CountLitInLayer(Frame const& frame, uint8_t z) {
  uint8_t lit{0u};
  for (uint8_t y{0u}; y < kLedsPerSide; y++) {
    for (uint8_t x{0u}; x < kLedsPerSide; x++) {
      lit = static_cast<uint8_t>(lit + frame.GetVoxelFast(x, y, z));
    }
  }
  return lit;
}

// Steps `fire` `steps` times and returns how many voxels each layer above the
// bottom, 1 to 7, showed lit over them all.
inline std::vector<uint16_t> SparksPerLayer(Fire& fire, uint16_t steps) {
  std::vector<uint16_t> counts(kLastCoordinate, 0u);
  Frame frame;
  for (uint16_t step{0u}; step < steps; step++) {
    fire.Step();
    fire.Draw(frame);
    for (uint8_t z{1u}; z < kLedsPerSide; z++) {
      uint8_t const lit{CountLitInLayer(frame, z)};
      counts[z - 1u] = static_cast<uint16_t>(counts[z - 1u] + lit);
    }
  }
  return counts;
}

/*
 * Each test seeds the effects with 1: at the first step the embers are lit as
 * the rows 0x19, 0x3E, 0x3A, 0xB5, 0x1F, 0x37, 0xD0 and 0xBF of y 0 to 7, and
 * two sparks come in at layer 1, at x 6 and y 4, and at x 0 and y 7.
 */
class FireTest : public ::testing::Test {
 protected:
  void SetUp() override { SeedEffects(1u); }
};

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_FIREFIXTURE_H_
