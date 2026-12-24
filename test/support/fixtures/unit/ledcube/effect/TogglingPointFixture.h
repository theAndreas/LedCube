// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/TogglingPointTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_TOGGLINGPOINTFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_TOGGLINGPOINTFIXTURE_H_

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/TogglingPoint.h"
#include "test/support/frames.h"

namespace ledcube {

// Whether a new point lights fewer voxels after one of `steps` steps than
// before it.
inline bool LightsFewerAtSomeStep(uint16_t steps) {
  TogglingPoint point;
  uint16_t before{1u};
  bool fewer{false};
  for (uint16_t i{0u}; i < steps; i++) {
    point.Step();
    Frame frame;
    point.Draw(frame);
    uint16_t const lit{CountLit(frame)};
    fewer = fewer || (lit < before);
    before = lit;
  }
  return fewer;
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_TOGGLINGPOINTFIXTURE_H_
