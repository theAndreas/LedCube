// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/control/board/SimulatedBoardTest.cpp share: the
// mock as a board has it after power-on, and put back after each test.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_CONTROL_BOARD_SIMULATEDBOARDFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_CONTROL_BOARD_SIMULATEDBOARDFIXTURE_H_

#include <avr/eeprom.h>
#include <gtest/gtest.h>
#include <stdint.h>

#include <string>

#include "Arduino.h"
#include "avr/io.h"
#include "extras/control/board/SimulatedBoard.h"
#include "extras/firmware/src/Settings.h"
#include "extras/firmware/src/Version.h"
#include "ledcube/Frame.h"
#include "sim/DimmingTimer.h"

namespace control {

class SimulatedBoardTest : public ::testing::Test {
 protected:
  void SetUp() override { mock_eeprom.Erase(); }

  void TearDown() override {
    ledcube::sim::DimmingTimer::SetBrightness(
        ledcube::sim::DimmingTimer::kMaxBrightness);
    firmware::TheSettings() = firmware::kDefaultSettings;
    mock_eeprom.Erase();
    mock_pins = MockPins{};
    ResetMockSpi();
  }

  // The answer of message 8 at `seconds` since the start.
  static std::string StatusAt(char const* seconds) {
    std::string status{"8 V="};
    status += LEDCUBE_FIRMWARE_VERSION;
    status += " U=";
    status += seconds;
    status += " F=0\r\n";
    return status;
  }

  // Whether any voxel of `frame` is lit.
  static bool IsLit(ledcube::Frame const& frame) {
    bool lit{false};
    for (uint8_t z{0u}; z < 8u; z++) {
      for (uint8_t y{0u}; y < 8u; y++) {
        lit = lit || (frame.GetVoxelsX(y, z) != 0u);
      }
    }
    return lit;
  }
};

}  // namespace control

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_CONTROL_BOARD_SIMULATEDBOARDFIXTURE_H_
