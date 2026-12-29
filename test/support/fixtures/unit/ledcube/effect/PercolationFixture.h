// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/PercolationTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_PERCOLATIONFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_PERCOLATIONFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/Percolation.h"
#include "ledcube/effect/random.h"
#include "ledcube/effect/way.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {

class PercolationTest : public ::testing::Test {
 protected:
  // The effect draws from seed 1, whichever test ran before.
  void SetUp() override { SeedEffects(1u); }

  // What it shows `steps` steps after its start from seed 1.
  static Frame SeenFromTheSeed(uint16_t steps) {
    SeedEffects(1u);
    return SeenAfter<Percolation>(steps);
  }
};

// Marks the voxels of `water` beside those of `reached`, and returns whether
// there were any it had not marked before.
inline bool MarkBeside(Frame const& water, Frame& reached) {
  bool has_marked{false};
  for (uint16_t i{0u}; i < 512u; i++) {
    Voxel const voxel{static_cast<uint8_t>(i % 8u),
                      static_cast<uint8_t>((i / 8u) % 8u),
                      static_cast<uint8_t>(i / 64u)};
    bool const is_new{(water.GetVoxel(voxel.x, voxel.y, voxel.z) != 0u) &&
                      (reached.GetVoxel(voxel.x, voxel.y, voxel.z) == 0u)};
    bool const is_beside{(voxel.z == kLastCoordinate) ||
                         (internal::LitBeside(reached, voxel) > 0u)};
    if (is_new && is_beside) {
      reached.SetVoxel(voxel.x, voxel.y, voxel.z);
      has_marked = true;
    }
  }
  return has_marked;
}

// How many voxels of `water` hang together with one of its top layer.
inline uint16_t CountReachedFromTheTop(Frame const& water) {
  Frame reached;
  bool goes_on{true};
  while (goes_on) {
    goes_on = MarkBeside(water, reached);
  }
  return CountLit(reached);
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_PERCOLATIONFIXTURE_H_
