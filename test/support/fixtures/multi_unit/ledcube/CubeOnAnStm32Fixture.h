// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/multi_unit/ledcube/CubeOnAnStm32Test.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_MULTI_UNIT_LEDCUBE_CUBEONANSTM32FIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_MULTI_UNIT_LEDCUBE_CUBEONANSTM32FIXTURE_H_

#include <HardwareTimer.h>
#include <gtest/gtest.h>
#include <stdint.h>

#include <vector>

#include "Arduino.h"
#include "avr/io.h"
#include "ledcube/LedCube.h"
// For LEDCUBE_USE_SPI.
#include "ledcube/config.h"  // IWYU pragma: keep
#include "ledcube/hardware/BamTimer.h"
#include "ledcube/hardware/Timer.h"
#include "ledcube/hardware/brightness.h"
#include "ledcube/picture/level.h"
#include "ledcube/platform/stm32/Stm32BamCycles.h"
#include "ledcube/platform/stm32/Stm32LayerClock.h"
#include "test/support/stm32_timer.h"

namespace ledcube {

class CubeOnAnStm32Test : public ::testing::Test {
 protected:
  using Clock = internal::Stm32LayerClock<1u>;
  // What Timer<1> is on an STM32.
  using Stm32Timer1 = Timer<1u, Clock>;
  using Cube = LedCube<11, 13, 10, Stm32Timer1>;

#if LEDCUBE_USE_SPI
  // What BamTimer<1> is on an STM32, where it needs the SPI.
  using Stm32BamTimer1 = BamTimer<1u, Clock, internal::Stm32BamCycles>;
  using LevelsCube = LedCube<11, 13, 10, Stm32BamTimer1>;
#endif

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

#if LEDCUBE_USE_SPI
  /*
   * Runs the interrupts of a layer of a LevelsCube, the overflow and the four
   * matches of the compare, and returns the row at y 0 that each sent: of
   * planes 3 to 0, then that of the zeros.
   */
  static std::vector<uint8_t> ShowALayer() {
    std::vector<uint8_t> rows{};
    mock_spi.sent.clear();
    FireUpdate(*TIM1);
    TakeRow(rows);
    for (uint8_t match{0u}; match < kBitPlanes; match++) {
      FireCompare(*TIM1);
      TakeRow(rows);
    }
    return rows;
  }

 private:
  // Adds the row at y 0, behind the byte of the layers, to `rows`.
  static void TakeRow(std::vector<uint8_t>& rows) {
    rows.push_back(mock_spi.sent.at(1u));
    mock_spi.sent.clear();
  }
#endif
};

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_MULTI_UNIT_LEDCUBE_CUBEONANSTM32FIXTURE_H_
