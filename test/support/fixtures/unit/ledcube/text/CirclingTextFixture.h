// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/text/CirclingTextTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_TEXT_CIRCLINGTEXTFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_TEXT_CIRCLINGTEXTFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include "Arduino.h"
#include "avr/io.h"
#include "ledcube/text/CirclingText.h"

namespace ledcube {

// The columns of 'A' turned over: 'A' is 4 columns and its dark one.
constexpr uint8_t kAOuter{0x7Eu};
constexpr uint8_t kAInner{0x88u};

constexpr uint16_t kStep{100u};

// Steps `text` `steps` times, as a Player does once each step's time.
inline void StepTimes(CirclingText& text, uint8_t steps) {
  for (uint8_t step{0u}; step < steps; step++) {
    text.Step();
  }
}

// Puts the mock's pins and SPI back as they were, after a test that played on
// the cube.
class CirclingTextOnTheCubeTest : public ::testing::Test {
 protected:
  void TearDown() override {
    mock_pins = MockPins{};
    ResetMockSpi();
  }
};

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_TEXT_CIRCLINGTEXTFIXTURE_H_
