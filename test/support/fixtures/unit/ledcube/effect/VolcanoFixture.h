// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/VolcanoTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_VOLCANOFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_VOLCANOFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/Volcano.h"
#include "ledcube/effect/random.h"
#include "test/support/stepping.h"

namespace ledcube {

// Each test seeds the effects with 1, so that it knows their chance.
class VolcanoTest : public ::testing::Test {
 protected:
  void SetUp() override { SeedEffects(1u); }
};

// What a volcano that starts now shows after `steps`.
inline Frame ShownAfter(uint16_t steps) {
  Volcano volcano;
  StepBy(volcano, steps);
  Frame frame;
  volcano.Draw(frame);
  return frame;
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_VOLCANOFIXTURE_H_
