// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/hardware/Atmega328pTimer1.h"

#include <avr/io.h>
#include <gtest/gtest.h>
#include <stdint.h>

namespace ledcube {
namespace {

class Atmega328pTimer1Test : public ::testing::Test {
 protected:
  void TearDown() override {
    TCCR1A = 0u;
    TCCR1B = 0u;
    TIMSK1 = 0u;
    OCR1A = 0u;
    TCNT1 = 0u;
  }
};

TEST_F(Atmega328pTimer1Test, CountsTo2499For800InterruptsASecond) {
  Atmega328pTimer1::Begin();

  EXPECT_EQ(OCR1A, 2499u);
}

TEST_F(Atmega328pTimer1Test, ClearsOnCompareMatchWithTheClockByEight) {
  Atmega328pTimer1::Begin();

  EXPECT_EQ(TCCR1B, 0x0Au);
}

TEST_F(Atmega328pTimer1Test, TakesTheTimerFromThePwmTheCoreSetsUp) {
  TCCR1A = 0x01u;

  Atmega328pTimer1::Begin();

  EXPECT_EQ(TCCR1A, 0x00u);
}

TEST_F(Atmega328pTimer1Test, StartsTheCountAtZero) {
  TCNT1 = 1234u;

  Atmega328pTimer1::Begin();

  EXPECT_EQ(TCNT1, 0u);
}

TEST_F(Atmega328pTimer1Test, EnablesTheInterruptOfCompareMatchA) {
  Atmega328pTimer1::Begin();

  EXPECT_EQ(TIMSK1, 0x02u);
}

TEST_F(Atmega328pTimer1Test, LeavesTheOtherInterruptsOfTheTimer) {
  TIMSK1 = 0x01u;

  Atmega328pTimer1::Begin();

  EXPECT_EQ(TIMSK1, 0x03u);
}

}  // namespace
}  // namespace ledcube
