// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/multi_unit/ledcube/PlayerOnTheCubeTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_MULTI_UNIT_LEDCUBE_PLAYERONTHECUBEFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_MULTI_UNIT_LEDCUBE_PLAYERONTHECUBEFIXTURE_H_

#include <gtest/gtest.h>

#include "Arduino.h"
#include "avr/io.h"

namespace ledcube {

// Puts the mock's pins and SPI back as they were, after a test that played on
// the cube.
class PlayerOnTheCubeTest : public ::testing::Test {
 protected:
  void TearDown() override {
    mock_pins = MockPins{};
    ResetMockSpi();
  }
};

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_MULTI_UNIT_LEDCUBE_PLAYERONTHECUBEFIXTURE_H_
