// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/BouncingPlaneTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_BOUNCINGPLANEFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_BOUNCINGPLANEFIXTURE_H_

#include <stdint.h>

#include "ledcube/effect/BouncingPlane.h"

namespace ledcube {

// Makes `steps` steps of `plane`.
inline void StepBy(BouncingPlane& plane, uint8_t steps) {
  for (uint8_t i{0u}; i < steps; i++) {
    plane.Step();
  }
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_BOUNCINGPLANEFIXTURE_H_
