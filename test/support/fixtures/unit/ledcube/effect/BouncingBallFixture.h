// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/BouncingBallTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_BOUNCINGBALLFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_BOUNCINGBALLFIXTURE_H_

#include <stdint.h>

#include "ledcube/effect/BouncingBall.h"

namespace ledcube {

inline void StepBy(BouncingBall& ball, uint8_t steps) {
  for (uint8_t i{0u}; i < steps; i++) {
    ball.Step();
  }
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_BOUNCINGBALLFIXTURE_H_
