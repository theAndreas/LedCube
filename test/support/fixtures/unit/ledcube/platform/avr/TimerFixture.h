// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/platform/avr/TimerTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_PLATFORM_AVR_TIMERFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_PLATFORM_AVR_TIMERFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/hardware/brightness.h"
#include "ledcube/hardware/layer_callbacks.h"
#include "ledcube/platform/avr/Timer.h"
#include "test/support/timer1.h"

namespace ledcube {

class TimerTest : public ::testing::Test {
 protected:
  void SetUp() override { lights() = 0u; }

  void TearDown() override {
    ResetTimer1();
    Timer<1>::SetBrightness(kMaxBrightness);
    Timer<1>::SetLayerWaiting(false);
  }

  // Callbacks whose light counts its calls.
  static internal::LayerCallbacks CountingLights() {
    return internal::LayerCallbacks{&DoNothing, &CountLight};
  }

  static uint8_t& lights() {
    static uint8_t count{0u};
    return count;
  }

 private:
  static void CountLight() { lights()++; }
};

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_PLATFORM_AVR_TIMERFIXTURE_H_
