// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of
// test/unit/ledcube/platform/avr/Atmega2560OutputPinTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_PLATFORM_AVR_ATMEGA2560OUTPUTPINFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_PLATFORM_AVR_ATMEGA2560OUTPUTPINFIXTURE_H_

#include <avr/interrupt.h>
#include <avr/io.h>
#include <gtest/gtest.h>

namespace ledcube::internal {

class Atmega2560OutputPinTest : public ::testing::Test {
 protected:
  void TearDown() override {
    SREG = 0u;
    DDRA = 0u;
    DDRB = 0u;
    DDRC = 0u;
    DDRD = 0u;
    DDRE = 0u;
    DDRF = 0u;
    DDRG = 0u;
    DDRH = 0u;
    DDRJ = 0u;
    DDRK = 0u;
    DDRL = 0u;
    PORTA = 0u;
    PORTB = 0u;
    PORTC = 0u;
    PORTD = 0u;
    PORTE = 0u;
    PORTF = 0u;
    PORTG = 0u;
    PORTH = 0u;
    PORTJ = 0u;
    PORTK = 0u;
    PORTL = 0u;
  }
};

}  // namespace ledcube::internal

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_PLATFORM_AVR_ATMEGA2560OUTPUTPINFIXTURE_H_
