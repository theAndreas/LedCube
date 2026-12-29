// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/SeesawTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_SEESAWFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_SEESAWFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/Seesaw.h"
#include "test/support/stepping.h"

namespace ledcube {

class SeesawTest : public ::testing::Test {};

// The columns of the weight at x 0 and of that at x 7, bit 0 the lowest voxel:
// the end of the plank, and the 2 voxels of the weight.
struct Weights {
  uint8_t left;
  uint8_t right;

  friend bool operator==(Weights const& a, Weights const& b) {
    return (a.left == b.left) && (a.right == b.right);
  }
};

// The columns of the weights after `steps` steps.
inline Weights WeightsAfter(uint16_t steps) {
  Frame const frame{SeenAfter<Seesaw>(steps)};
  return Weights{frame.GetVoxelsZ(0u, 3u), frame.GetVoxelsZ(7u, 3u)};
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_SEESAWFIXTURE_H_
