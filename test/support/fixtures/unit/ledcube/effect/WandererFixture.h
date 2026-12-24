// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/WandererTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_WANDERERFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_WANDERERFIXTURE_H_

#include <stdint.h>
#include <utl/bit.h>

#include <array>

#include "ledcube/Frame.h"
#include "ledcube/effect/Wanderer.h"
#include "test/support/voxels.h"

namespace ledcube::internal {

// What a wanderer did over its steps: whether each moved it a single voxel
// within the cube, and the planes along each axis it came to, a bit each.
struct Walk {
  bool single_voxels{true};
  std::array<uint8_t, 3> planes{};
};

inline Walk WalkOf(Wanderer& wanderer, uint8_t last, uint16_t steps) {
  Walk walk;
  for (uint16_t i{0u}; i < steps; i++) {
    Voxel const before{wanderer.place()};
    wanderer.Step(last);
    Voxel const now{wanderer.place()};
    walk.single_voxels = walk.single_voxels && IsInside(now) &&
                         (DistanceBetween(before, now) == 1);
    walk.planes[0] = utl::Bit<uint8_t>::SetBit(walk.planes[0], now.x);
    walk.planes[1] = utl::Bit<uint8_t>::SetBit(walk.planes[1], now.y);
    walk.planes[2] = utl::Bit<uint8_t>::SetBit(walk.planes[2], now.z);
  }
  return walk;
}

}  // namespace ledcube::internal

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_WANDERERFIXTURE_H_
