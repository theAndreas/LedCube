// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/hardware/Atmega328pOutputPin.h"

#include <avr/io.h>
#include <gtest/gtest.h>
#include <stdint.h>

#include "Arduino.h"
#include "test/support/fixtures/unit/ledcube/hardware/Atmega328pOutputPinFixture.h"

namespace ledcube::internal {
namespace {

// Tests pin 13, bit 5 of port B, from a port whose pins are all inputs.
TEST_F(Atmega328pOutputPinTest, MakesThePinAnOutput) {
  Atmega328pOutputPin<13>::Begin();

  EXPECT_EQ(DDRB, 0x20u);
}

// Tests a port with another pin an output before, which Begin() must not
// clear.
TEST_F(Atmega328pOutputPinTest, LeavesTheDirectionOfTheOtherPins) {
  DDRB = 0x01u;

  Atmega328pOutputPin<13>::Begin();

  EXPECT_EQ(DDRB, 0x21u);
}

// Tests pin 7, the last of port D, and that port B, which follows it, is left.
TEST_F(Atmega328pOutputPinTest, MakesTheLastPinOfPortDAnOutput) {
  Atmega328pOutputPin<7>::Begin();

  EXPECT_EQ(DDRD, 0x80u);
  EXPECT_EQ(DDRB, 0x00u);
}

// Tests pin 14, A0, whose port C counts its bits from pin 14, not from 8.
TEST_F(Atmega328pOutputPinTest, MakesTheFirstPinOfPortCAnOutput) {
  Atmega328pOutputPin<14>::Begin();

  EXPECT_EQ(DDRC, 0x01u);
  EXPECT_EQ(DDRB, 0x00u);
}

// Tests pin 13 from a port at 0, so that its bit alone is set.
TEST_F(Atmega328pOutputPinTest, WritesHigh) {
  Atmega328pOutputPin<13>::Write(HIGH);

  EXPECT_EQ(PORTB, 0x20u);
}

// Tests pin 13 from a port with every bit set, so that its bit alone clears.
TEST_F(Atmega328pOutputPinTest, WritesLow) {
  PORTB = 0xFFu;

  Atmega328pOutputPin<13>::Write(LOW);

  EXPECT_EQ(PORTB, 0xDFu);
}

// Tests a port with another pin high before, which Write() must not clear.
TEST_F(Atmega328pOutputPinTest, LeavesTheLevelOfTheOtherPins) {
  PORTB = 0x01u;

  Atmega328pOutputPin<13>::Write(HIGH);

  EXPECT_EQ(PORTB, 0x21u);
}

// Tests a level of 2, which the core's digitalWrite() takes as HIGH as well.
TEST_F(Atmega328pOutputPinTest, WritesALevelOtherThanLowAsHigh) {
  Atmega328pOutputPin<13>::Write(2u);

  EXPECT_EQ(PORTB, 0x20u);
}

// Tests pin 0, the first of the board and of port D.
TEST_F(Atmega328pOutputPinTest, WritesTheFirstPinToBitZeroOfPortD) {
  Atmega328pOutputPin<0>::Write(HIGH);

  EXPECT_EQ(PORTD, 0x01u);
}

// Tests the last pin of port D, and that port B, which follows it, is left.
TEST_F(Atmega328pOutputPinTest, WritesPinSevenToBitSevenOfPortD) {
  Atmega328pOutputPin<7>::Write(HIGH);

  EXPECT_EQ(PORTD, 0x80u);
  EXPECT_EQ(PORTB, 0x00u);
}

// Tests the first pin of port B, whose bits count from pin 8, and that port D,
// before it, is left.
TEST_F(Atmega328pOutputPinTest, WritesPinEightToBitZeroOfPortB) {
  Atmega328pOutputPin<8>::Write(HIGH);

  EXPECT_EQ(PORTB, 0x01u);
  EXPECT_EQ(PORTD, 0x00u);
}

// Tests A0, the first pin of port C, and that port B, before it, is left.
TEST_F(Atmega328pOutputPinTest, WritesPinFourteenToBitZeroOfPortC) {
  Atmega328pOutputPin<14>::Write(HIGH);

  EXPECT_EQ(PORTC, 0x01u);
  EXPECT_EQ(PORTB, 0x00u);
}

// Tests pin 19, A5, the last pin the class takes.
TEST_F(Atmega328pOutputPinTest, WritesTheLastPinToBitFiveOfPortC) {
  Atmega328pOutputPin<19>::Write(HIGH);

  EXPECT_EQ(PORTC, 0x20u);
}

}  // namespace
}  // namespace ledcube::internal
