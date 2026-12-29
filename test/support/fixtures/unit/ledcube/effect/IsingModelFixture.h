// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/IsingModelTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_ISINGMODELFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_ISINGMODELFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/random.h"
#include "ledcube/effect/way.h"

namespace ledcube {

class IsingModelTest : public ::testing::Test {};

// The pairs of lit voxels beside each other in `frame`, each counted twice.
inline uint16_t CountNeighbours(Frame const& frame) {
  uint16_t neighbours{0u};
  for (uint16_t i{0u}; i < 512u; i++) {
    Voxel const voxel{static_cast<uint8_t>(i % 8u),
                      static_cast<uint8_t>((i / 8u) % 8u),
                      static_cast<uint8_t>(i / 64u)};
    if (frame.GetVoxel(voxel.x, voxel.y, voxel.z) != 0u) {
      uint8_t const beside{internal::LitBeside(frame, voxel)};
      neighbours = static_cast<uint16_t>(neighbours + beside);
    }
  }
  return neighbours;
}

// By the seed of the effects' chance.
class IsingModelSeedTest : public ::testing::TestWithParam<uint32_t> {
 protected:
  void SetUp() override { SeedEffects(GetParam()); }
};

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_ISINGMODELFIXTURE_H_
