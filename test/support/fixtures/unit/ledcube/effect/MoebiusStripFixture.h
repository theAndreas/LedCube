// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/MoebiusStripTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_MOEBIUSSTRIPFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_MOEBIUSSTRIPFIXTURE_H_

#include <Utl.h>
#include <gtest/gtest.h>
#include <stddef.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/min_max.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/MoebiusStrip.h"
#include "test/support/frames.h"

namespace ledcube {

class MoebiusStripTest : public ::testing::Test {};

// What the ribbon lights over a whole round, 128 steps.
inline Frame SeenOverARound() {
  MoebiusStrip effect;
  Frame seen;
  for (uint8_t step{0u}; step < 128u; step++) {
    Frame frame;
    effect.Draw(frame);
    AddLit(seen, frame);
    effect.Step();
  }
  return seen;
}

// The times the voxel goes out over a round, of the one that does most often.
inline uint8_t MostTimesAVoxelGoesOut() {
  utl::array<uint8_t, 512u> times{};
  MoebiusStrip effect;
  Frame before;
  effect.Draw(before);
  for (uint8_t step{0u}; step < 128u; step++) {
    effect.Step();
    Frame after;
    effect.Draw(after);
    for (size_t i{0u}; i < times.size(); i++) {
      auto const x{static_cast<uint8_t>(i % 8u)};
      auto const y{static_cast<uint8_t>((i / 8u) % 8u)};
      auto const z{static_cast<uint8_t>(i / 64u)};
      bool const goes_out{(before.GetVoxel(x, y, z) != 0u) &&
                          (after.GetVoxel(x, y, z) == 0u)};
      times[i] = static_cast<uint8_t>(times[i] + (goes_out ? 1u : 0u));
    }
    before = after;
  }
  uint8_t most{0u};
  for (uint8_t const each : times) {
    most = utl::Max(most, each);
  }
  return most;
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_MOEBIUSSTRIPFIXTURE_H_
