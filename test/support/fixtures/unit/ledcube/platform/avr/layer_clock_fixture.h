// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/platform/avr/layer_clock_test.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_PLATFORM_AVR_LAYER_CLOCK_FIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_PLATFORM_AVR_LAYER_CLOCK_FIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/hardware/layer_callbacks.h"
#include "ledcube/platform/avr/layer_clock.h"
#include "test/support/timer1.h"

namespace ledcube::internal {

class LayerClockTest : public ::testing::Test {
 protected:
  using Clock = LayerClock<1u>;

  void SetUp() override {
    updates() = 0u;
    lights() = 0u;
  }

  void TearDown() override { ResetTimer1(); }

  // The callbacks Begin() is given: they count their calls.
  static LayerCallbacks Counting() {
    return LayerCallbacks{&CountUpdate, &CountLight};
  }

  static uint8_t& updates() {
    static uint8_t count{0u};
    return count;
  }

  static uint8_t& lights() {
    static uint8_t count{0u};
    return count;
  }

  // A callback that does nothing, for the cube a test takes the timer from.
  static void Ignore() {}

 private:
  static void CountUpdate() { updates()++; }
  static void CountLight() { lights()++; }
};

}  // namespace ledcube::internal

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_PLATFORM_AVR_LAYER_CLOCK_FIXTURE_H_
