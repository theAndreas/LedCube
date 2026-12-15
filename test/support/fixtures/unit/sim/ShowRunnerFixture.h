// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/sim/ShowRunnerTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_SIM_SHOWRUNNERFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_SIM_SHOWRUNNERFIXTURE_H_

#include <gtest/gtest.h>

#include "Arduino.h"
#include "avr/io.h"

namespace ledcube::sim {

class ShowRunnerTest : public ::testing::Test {
 protected:
  void TearDown() override {
    mock_pins = MockPins{};
    ResetMockSpi();
  }
};

}  // namespace ledcube::sim

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_SIM_SHOWRUNNERFIXTURE_H_
