// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/PopcornTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_POPCORNFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_POPCORNFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include <string>

#include "ledcube/Frame.h"
#include "ledcube/effect/Popcorn.h"

namespace ledcube {

class PopcornTest : public ::testing::Test {};

// How many voxels `frame` lights in layer `z` of the heap, within the edge.
inline uint8_t GrainsInLayer(Frame const& frame, uint8_t z) {
  uint8_t grains{0u};
  for (uint8_t y{2u}; y <= 5u; y++) {
    for (uint8_t x{1u}; x <= 4u; x++) {
      grains = static_cast<uint8_t>(grains + frame.GetVoxel(x, y, z));
    }
  }
  return grains;
}

// The steps at which the first grains pop, one after another, as "0 7 10 13": 2
// steps before one is seen at the middle of the pan in layer 2 on its way up.
inline std::string StepsThatPop() {
  Popcorn effect;
  std::string steps;
  bool was_there{false};
  for (uint8_t step{0u}; step < 16u; step++) {
    Frame frame;
    effect.Draw(frame);
    bool const is_there{frame.GetVoxel(3u, 3u, 2u) != 0u};
    if (is_there && !was_there) {
      steps += (steps.empty() ? "" : " ") + std::to_string(step - 2);
    }
    was_there = is_there;
    effect.Step();
  }
  return steps;
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_POPCORNFIXTURE_H_
