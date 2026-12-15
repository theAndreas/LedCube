// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/text/CirclingTimeTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_TEXT_CIRCLINGTIMEFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_TEXT_CIRCLINGTIMEFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include "Arduino.h"
#include "avr/io.h"
#include "ledcube/text/CirclingTime.h"
#include "test/support/ring_rows.h"

namespace ledcube {

// The glyphs' columns turned over, bit z for the voxel at z. "09:05" is
// '0', '9', ':' of 2 columns, '0' and '5', each with its dark column after
// it: 23 columns.
constexpr Row kZeroComesIn{{0u, 0u, 0u, 0u, 0x7Cu, 0x82u, 0x82u, 0x7Cu}};
constexpr Row kDashComesIn{{0u, 0u, 0u, 0u, 0x10u, 0x10u, 0x10u, 0x10u}};

constexpr uint16_t kStep{100u};

// Steps `time` `steps` times, as a Player does once each step's time.
inline void StepTimes(CirclingTime& time, uint8_t steps) {
  for (uint8_t step{0u}; step < steps; step++) {
    time.Step();
  }
}

// Puts the mock's pins and SPI back as they were, after a test that played on
// the cube.
class CirclingTimeOnTheCubeTest : public ::testing::Test {
 protected:
  void TearDown() override {
    mock_pins = MockPins{};
    ResetMockSpi();
  }
};

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_TEXT_CIRCLINGTIMEFIXTURE_H_
