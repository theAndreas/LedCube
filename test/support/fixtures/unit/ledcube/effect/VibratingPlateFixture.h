// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/VibratingPlateTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_VIBRATINGPLATEFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_VIBRATINGPLATEFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/VibratingPlate.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {

class VibratingPlateTest : public ::testing::Test {};

// The columns that show the same at each step of the first `steps` from
// `first` on: the lines that stay still.
inline uint8_t CountStillColumns(uint16_t first, uint8_t steps) {
  VibratingPlate effect;
  StepBy(effect, first);
  Frame seen;
  for (uint8_t step{0u}; step < steps; step++) {
    Frame frame;
    effect.Draw(frame);
    AddLit(seen, frame);
    effect.Step();
  }
  return CountColumnsLighting(seen, 1u, 1u);
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_VIBRATINGPLATEFIXTURE_H_
