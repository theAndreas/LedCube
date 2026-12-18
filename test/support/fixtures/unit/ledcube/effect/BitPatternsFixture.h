// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/BitPatternsTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_BITPATTERNSFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_BITPATTERNSFIXTURE_H_

#include <stdint.h>

#include "ledcube/effect/BitPatterns.h"

namespace ledcube {

// The steps of a pattern, after which the next one starts.
constexpr uint16_t kStepsPerPattern{64u};

inline void StepBy(BitPatterns& patterns, uint16_t steps) {
  for (uint16_t i{0u}; i < steps; i++) {
    patterns.Step();
  }
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_BITPATTERNSFIXTURE_H_
