// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/hardware/layer_clock_test.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_HARDWARE_LAYER_CLOCK_FIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_HARDWARE_LAYER_CLOCK_FIXTURE_H_

#include <avr/io.h>
#include <gtest/gtest.h>

namespace ledcube::internal {

class LayerClockTest : public ::testing::Test {
 protected:
  void TearDown() override {
    TCCR1A = 0u;
    TCCR1B = 0u;
    TIMSK1 = 0u;
    TIFR1 = 0u;
    OCR1A = 0u;
    OCR1B = 0u;
    TCNT1 = 0u;
    SREG = 0u;
  }
};

}  // namespace ledcube::internal

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_HARDWARE_LAYER_CLOCK_FIXTURE_H_
