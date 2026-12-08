// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/hardware/Atmega328pTimer1.h"

#include <avr/io.h>
#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/hardware/brightness.h"

namespace ledcube {
namespace {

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

TEST_F(Atmega328pTimer1Test,
       LightsALayerAtTheMiddleLevel533TicksBeforeTheNext) {
  Atmega328pTimer1::SetBrightness(8u);

  EXPECT_EQ(OCR1B, 1966u);
}

TEST_F(Atmega328pTimer1Test,
       LightsALayerAtTheDarkestLevel18TicksBeforeTheNext) {
  Atmega328pTimer1::SetBrightness(1u);

  EXPECT_EQ(OCR1B, 2481u);
}

TEST_F(Atmega328pTimer1Test,
       LightsALayerAtTheLevelBelowTheFull2093TicksBeforeTheNext) {
  Atmega328pTimer1::SetBrightness(14u);

  EXPECT_EQ(OCR1B, 406u);
}

TEST_F(Atmega328pTimer1Test,
       TurnsTheInterruptOfCompareMatchBOnBelowTheFullLevel) {
  Atmega328pTimer1::SetBrightness(8u);

  EXPECT_EQ(TIMSK1, 0x04u);
}

TEST_F(Atmega328pTimer1Test, ClearsAMatchOfCompareBFlaggedBefore) {
  Atmega328pTimer1::SetBrightness(8u);

  EXPECT_EQ(TIFR1, 0x04u);
}

TEST_F(Atmega328pTimer1Test, LeavesTheInterruptOfCompareMatchAOn) {
  Atmega328pTimer1::Begin();

  Atmega328pTimer1::SetBrightness(8u);

  EXPECT_EQ(TIMSK1, 0x06u);
}

TEST_F(Atmega328pTimer1Test,
       TurnsTheInterruptOfCompareMatchBOffAtTheFullLevel) {
  Atmega328pTimer1::SetBrightness(8u);

  Atmega328pTimer1::SetBrightness(kMaxBrightness);

  EXPECT_EQ(TIMSK1, 0x00u);
}

TEST_F(Atmega328pTimer1Test, TurnsTheInterruptOfCompareMatchBOffAtZero) {
  Atmega328pTimer1::SetBrightness(8u);

  Atmega328pTimer1::SetBrightness(0u);

  EXPECT_EQ(TIMSK1, 0x00u);
}

TEST_F(Atmega328pTimer1Test, IsAtTheFullBrightnessAtStart) {
  EXPECT_EQ(Atmega328pTimer1::Brightness(), kMaxBrightness);
}

TEST_F(Atmega328pTimer1Test, KeepsTheBrightnessItWasSet) {
  Atmega328pTimer1::SetBrightness(8u);

  EXPECT_EQ(Atmega328pTimer1::Brightness(), 8u);
}

TEST_F(Atmega328pTimer1Test, HasNoLayerWaitingAtStart) {
  EXPECT_FALSE(Atmega328pTimer1::LayerWaiting());
}

TEST_F(Atmega328pTimer1Test, KeepsWhetherALayerWaits) {
  Atmega328pTimer1::SetLayerWaiting(true);

  EXPECT_TRUE(Atmega328pTimer1::LayerWaiting());
}

TEST_F(Atmega328pTimer1Test, TurnsTheInterruptsBackOnAfterItSetsTheCount) {
  SREG = 0x80u;

  Atmega328pTimer1::SetBrightness(8u);

  EXPECT_EQ(SREG, 0x80u);
}

TEST_F(Atmega328pTimer1Test, LeavesTheInterruptsOffWhereTheyWereOff) {
  SREG = 0x00u;

  Atmega328pTimer1::SetBrightness(8u);

  EXPECT_EQ(SREG, 0x00u);
}

}  // namespace
}  // namespace ledcube
