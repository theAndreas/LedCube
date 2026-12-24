// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of
// test/unit/ledcube/platform/avr/Atmega328pOutputPinTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_PLATFORM_AVR_ATMEGA328POUTPUTPINFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_PLATFORM_AVR_ATMEGA328POUTPUTPINFIXTURE_H_

#include <avr/io.h>
#include <gtest/gtest.h>

namespace ledcube::internal {

class Atmega328pOutputPinTest : public ::testing::Test {
 protected:
  void TearDown() override {
    DDRB = 0u;
    DDRC = 0u;
    DDRD = 0u;
    PORTB = 0u;
    PORTC = 0u;
    PORTD = 0u;
  }
};

}  // namespace ledcube::internal

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_PLATFORM_AVR_ATMEGA328POUTPUTPINFIXTURE_H_
