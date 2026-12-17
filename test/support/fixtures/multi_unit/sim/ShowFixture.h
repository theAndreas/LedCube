// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/multi_unit/sim/ShowTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_MULTI_UNIT_SIM_SHOWFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_MULTI_UNIT_SIM_SHOWFIXTURE_H_

#include <gtest/gtest.h>

#include "Arduino.h"
#include "avr/io.h"
#include "sim/ShowRunner.h"

namespace ledcube::sim {

using CubeSimulation = ShowRunner::CubeSimulation;

// Puts the mock's pins and SPI back as they were, after the show played on
// the cube.
class ShowTest : public ::testing::Test {
 protected:
  void TearDown() override {
    mock_pins = MockPins{};
    ResetMockSpi();
  }
};

}  // namespace ledcube::sim

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_MULTI_UNIT_SIM_SHOWFIXTURE_H_
