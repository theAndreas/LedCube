// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of
// test/unit/ledcube/platform/stm32/Stm32LayerClockTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_PLATFORM_STM32_STM32LAYERCLOCKFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_PLATFORM_STM32_STM32LAYERCLOCKFIXTURE_H_

#include <HardwareTimer.h>
#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/hardware/layer_callbacks.h"
#include "ledcube/platform/stm32/Stm32LayerClock.h"
#include "test/support/stm32_timer.h"

namespace ledcube::internal {

// Whether `Number` sets the core's object up on `timer`: a count written
// through the object lands there. The count is put back.
template <uint8_t Number>
bool Takes(TIM_TypeDef const& timer) {
  HardwareTimer core_timer;
  Stm32TimerOf<Number>::SetUp(core_timer);
  core_timer.setCount(7u);
  bool const taken{timer.CNT == 7u};
  core_timer.setCount(0u);
  return taken;
}

class Stm32LayerClockTest : public ::testing::Test {
 protected:
  using Clock = Stm32LayerClock<3u>;
  using ClockOfTim4 = Stm32LayerClock<4u>;

  void SetUp() override {
    updates() = 0u;
    lights() = 0u;
    // TearDown() resets it, whichever timer the test takes.
    Clock::Begin(Ignoring());
  }

  void TearDown() override {
    ResetStm32Timer<Clock>(*TIM3);
    mock_primask = 0u;
  }

  // The callbacks Begin() is given: they count their calls.
  static LayerCallbacks Counting() {
    return LayerCallbacks{&CountUpdate, &CountLight};
  }

  // Those of a cube a test takes the timer from: they do nothing.
  static LayerCallbacks Ignoring() { return LayerCallbacks{&Ignore, &Ignore}; }

  static uint8_t& updates() {
    static uint8_t count{0u};
    return count;
  }

  static uint8_t& lights() {
    static uint8_t count{0u};
    return count;
  }

 private:
  static void Ignore() {}
  static void CountUpdate() { updates()++; }
  static void CountLight() { lights()++; }
};

}  // namespace ledcube::internal

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_PLATFORM_STM32_STM32LAYERCLOCKFIXTURE_H_
