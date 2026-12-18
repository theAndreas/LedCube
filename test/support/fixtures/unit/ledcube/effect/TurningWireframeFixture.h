// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/TurningWireframeTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_TURNINGWIREFRAMEFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_TURNINGWIREFRAMEFIXTURE_H_

#include <stdint.h>

#include "ledcube/effect/TurningWireframe.h"

namespace ledcube {

// The steps of a round, after which the next body turns.
constexpr uint16_t kStepsPerRound{256u};

inline void StepBy(TurningWireframe& wireframe, uint16_t steps) {
  for (uint16_t i{0u}; i < steps; i++) {
    wireframe.Step();
  }
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_TURNINGWIREFRAMEFIXTURE_H_
