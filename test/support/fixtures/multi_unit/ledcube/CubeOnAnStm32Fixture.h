// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/multi_unit/ledcube/CubeOnAnStm32Test.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_MULTI_UNIT_LEDCUBE_CUBEONANSTM32FIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_MULTI_UNIT_LEDCUBE_CUBEONANSTM32FIXTURE_H_

#include <HardwareTimer.h>
#include <gtest/gtest.h>
#include <stdint.h>

#include "Arduino.h"
#include "avr/io.h"
#include "ledcube/LedCube.h"
#include "ledcube/hardware/Timer.h"
#include "ledcube/hardware/brightness.h"
#include "ledcube/platform/stm32/Stm32LayerClock.h"
#include "test/support/stm32_timer.h"

namespace ledcube {

class CubeOnAnStm32Test : public ::testing::Test {
 protected:
  using Clock = internal::Stm32LayerClock<1u>;
  // What Timer<1> is on an STM32.
  using Stm32Timer1 = Timer<1u, Clock>;
  using Cube = LedCube<11, 13, 10, Stm32Timer1>;

  void TearDown() override {
    Stm32Timer1::SetBrightness(kMaxBrightness);
    Stm32Timer1::SetLayerWaiting(false);
    ResetStm32Timer<Clock>(*TIM1);
    mock_pins = MockPins{};
    ResetMockSpi();
  }

  // The latches since the last call: how often RCLK, D10, rose.
  static uint8_t TakeLatches() {
    uint8_t latches{0u};
    for (PinWrite const& write : mock_pins.writes) {
      bool const rises{(write.pin == 10u) && (write.level == HIGH)};
      latches = static_cast<uint8_t>(latches + (rises ? 1u : 0u));
    }
    mock_pins.writes.clear();
    return latches;
  }
};

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_MULTI_UNIT_LEDCUBE_CUBEONANSTM32FIXTURE_H_
