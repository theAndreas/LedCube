// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/SloshingWaterTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_SLOSHINGWATERFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_SLOSHINGWATERFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/SloshingWater.h"
#include "ledcube/effect/random.h"
#include "test/support/frames.h"

namespace ledcube {

// Each test seeds the effects with 1, so that it knows their chance.
class SloshingWaterTest : public ::testing::Test {
 protected:
  void SetUp() override { SeedEffects(1u); }
};

// The voxels lit in `frame` above one that is dark.
inline uint16_t CountHanging(Frame const& frame) {
  uint16_t hanging{0u};
  for (uint8_t z{0u}; z < kLastCoordinate; z++) {
    auto const above{static_cast<uint8_t>(z + 1u)};
    for (uint8_t y{0u}; y < kLedsPerSide; y++) {
      for (uint8_t x{0u}; x < kLedsPerSide; x++) {
        bool const hangs{(frame.GetVoxel(x, y, above) != 0u) &&
                         (frame.GetVoxel(x, y, z) == 0u)};
        hanging = static_cast<uint16_t>(hanging + (hangs ? 1u : 0u));
      }
    }
  }
  return hanging;
}

// The least and the most a frame of an effect lit.
struct LitRange {
  uint16_t least;
  uint16_t most;
};

inline LitRange LitOver(SloshingWater& effect, uint16_t steps) {
  LitRange range{512u, 0u};
  for (uint16_t i{0u}; i < steps; i++) {
    effect.Step();
    Frame frame;
    effect.Draw(frame);
    uint16_t const lit{CountLit(frame)};
    range.least = (lit < range.least) ? lit : range.least;
    range.most = (lit > range.most) ? lit : range.most;
  }
  return range;
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_SLOSHINGWATERFIXTURE_H_
