// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/SineWaveTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_SINEWAVEFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_SINEWAVEFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include <ostream>
#include <string>

#include "ledcube/effect/SineWave.h"

namespace ledcube {

// Steps `wave` as a Player does in `milliseconds`, a step each time of its own.
inline void StepFor(SineWave& wave, uint32_t milliseconds) {
  uint32_t const steps{milliseconds / wave.GetMillisecondsPerStep()};
  for (uint32_t step{0u}; step < steps; step++) {
    wave.Step();
  }
}

/*
 * Each column of a quarter, and so each entry of the table of distances: the
 * column rises from layer 3 to layer 4 where the wave's angle there turns
 * from 0 to 1, at the step of the phase that equals its distance and the step
 * after, 4 ms later. A distance one step off moves both.
 */
struct StepCase {
  char const* name;
  uint8_t x;
  uint8_t y;
  uint32_t last_below;
  uint32_t first_above;
};

inline void PrintTo(StepCase const& sample, std::ostream* out) {
  *out << sample.name;
}

inline std::string NameOf(::testing::TestParamInfo<StepCase> const& info) {
  return info.param.name;
}

class SineWaveStepTest : public ::testing::TestWithParam<StepCase> {};

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_SINEWAVEFIXTURE_H_
