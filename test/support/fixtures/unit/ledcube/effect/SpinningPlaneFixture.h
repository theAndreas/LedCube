// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/SpinningPlaneTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_SPINNINGPLANEFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_SPINNINGPLANEFIXTURE_H_

#include <stdint.h>

#include "ledcube/effect/SpinningPlane.h"

namespace ledcube {

inline void StepBy(SpinningPlane& plane, uint8_t steps) {
  for (uint8_t i{0u}; i < steps; i++) {
    plane.Step();
  }
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_SPINNINGPLANEFIXTURE_H_
