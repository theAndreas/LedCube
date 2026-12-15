// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/sim/exports_test.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_SIM_EXPORTS_FIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_SIM_EXPORTS_FIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include <algorithm>

#include "Arduino.h"
#include "avr/io.h"
#include "ledcube/effect/random.h"
#include "sim/exports.h"
#include "sim/rows.h"

namespace ledcube::sim {

class ExportsTest : public ::testing::Test {
 protected:
  void TearDown() override {
    mock_pins = MockPins{};
    ResetMockSpi();
    SeedEffects(1u);
  }

  // The rows the last SimulatorLook() pointed to.
  static Rows Looked() {
    uint8_t const* const looked{SimulatorLook()};
    Rows rows{};
    std::copy_n(looked, rows.size(), rows.begin());
    return rows;
  }
};

// The first number of a Xorshift32 of seed 7, as the effects draw it.
constexpr uint32_t kFirstOfSeed7{4190030125u};

}  // namespace ledcube::sim

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_SIM_EXPORTS_FIXTURE_H_
