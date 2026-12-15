// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/PendulumWaveTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_PENDULUMWAVEFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_PENDULUMWAVEFIXTURE_H_

#include <stdint.h>

#include "ledcube/effect/PendulumWave.h"

namespace ledcube {

inline void StepBy(PendulumWave& wave, uint16_t steps) {
  for (uint16_t i{0u}; i < steps; i++) {
    wave.Step();
  }
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_PENDULUMWAVEFIXTURE_H_
