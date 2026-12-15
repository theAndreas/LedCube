// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/hardware/Atmega328pTimer1Test.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_HARDWARE_ATMEGA328PTIMER1FIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_HARDWARE_ATMEGA328PTIMER1FIXTURE_H_

#include <avr/io.h>
#include <gtest/gtest.h>

#include "ledcube/hardware/Atmega328pTimer1.h"
#include "ledcube/hardware/brightness.h"

namespace ledcube {

class Atmega328pTimer1Test : public ::testing::Test {
 protected:
  void TearDown() override {
    TCCR1A = 0u;
    TCCR1B = 0u;
    TIMSK1 = 0u;
    OCR1A = 0u;
    OCR1B = 0u;
    TCNT1 = 0u;
    TIFR1 = 0u;
    SREG = 0u;
    Atmega328pTimer1::SetBrightness(kMaxBrightness);
    Atmega328pTimer1::SetLayerWaiting(false);
    TIMSK1 = 0u;
  }
};

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_HARDWARE_ATMEGA328PTIMER1FIXTURE_H_
