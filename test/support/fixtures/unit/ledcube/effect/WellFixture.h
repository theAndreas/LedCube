// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/WellTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_WELLFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_WELLFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

class WellTest : public ::testing::Test {};

/*
 * Whether the bucket of `frame` lights layer `z`, seen at x 4 and y 4, which
 * neither its rope nor the winch reaches. The water at the ground hides it in
 * layer 0.
 */
inline bool HasBucketIn(Frame const& frame, uint8_t z) {
  return (z != 0u) && (frame.GetVoxel(4u, 4u, z) != 0u);
}

// How many layers of the bucket `frame` lights above the water: 2 where it is
// full, 1 where it is empty, and one less at the ground.
inline uint8_t LayersOfTheBucket(Frame const& frame) {
  uint8_t layers{0u};
  for (uint8_t z{1u}; z < kLedsPerSide; z++) {
    layers = static_cast<uint8_t>(layers + (HasBucketIn(frame, z) ? 1u : 0u));
  }
  return layers;
}

// The highest layer of the bucket in `frame`, 0 where the water hides it.
inline uint8_t TopOfTheBucket(Frame const& frame) {
  uint8_t z{kLastCoordinate};
  while ((z > 0u) && !HasBucketIn(frame, z)) {
    z--;
  }
  return z;
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_WELLFIXTURE_H_
