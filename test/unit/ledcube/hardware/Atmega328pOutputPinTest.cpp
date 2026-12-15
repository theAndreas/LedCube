// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/hardware/Atmega328pOutputPin.h"

#include <avr/io.h>
#include <gtest/gtest.h>
#include <stdint.h>

#include "Arduino.h"

namespace ledcube::internal {
namespace {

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

TEST_F(Atmega328pOutputPinTest, MakesThePinAnOutput) {
  Atmega328pOutputPin<13>::Begin();

  EXPECT_EQ(DDRB, 0x20u);
}

TEST_F(Atmega328pOutputPinTest, LeavesTheDirectionOfTheOtherPins) {
  DDRB = 0x01u;

  Atmega328pOutputPin<13>::Begin();

  EXPECT_EQ(DDRB, 0x21u);
}

TEST_F(Atmega328pOutputPinTest, MakesTheLastPinOfPortDAnOutput) {
  Atmega328pOutputPin<7>::Begin();

  EXPECT_EQ(DDRD, 0x80u);
  EXPECT_EQ(DDRB, 0x00u);
}

TEST_F(Atmega328pOutputPinTest, MakesTheFirstPinOfPortCAnOutput) {
  Atmega328pOutputPin<14>::Begin();

  EXPECT_EQ(DDRC, 0x01u);
  EXPECT_EQ(DDRB, 0x00u);
}

TEST_F(Atmega328pOutputPinTest, WritesHigh) {
  Atmega328pOutputPin<13>::Write(HIGH);

  EXPECT_EQ(PORTB, 0x20u);
}

TEST_F(Atmega328pOutputPinTest, WritesLow) {
  PORTB = 0xFFu;

  Atmega328pOutputPin<13>::Write(LOW);

  EXPECT_EQ(PORTB, 0xDFu);
}

TEST_F(Atmega328pOutputPinTest, LeavesTheLevelOfTheOtherPins) {
  PORTB = 0x01u;

  Atmega328pOutputPin<13>::Write(HIGH);

  EXPECT_EQ(PORTB, 0x21u);
}

TEST_F(Atmega328pOutputPinTest, WritesALevelOtherThanLowAsHigh) {
  Atmega328pOutputPin<13>::Write(2u);

  EXPECT_EQ(PORTB, 0x20u);
}

TEST_F(Atmega328pOutputPinTest, WritesTheFirstPinToBitZeroOfPortD) {
  Atmega328pOutputPin<0>::Write(HIGH);

  EXPECT_EQ(PORTD, 0x01u);
}

TEST_F(Atmega328pOutputPinTest, WritesPinSevenToBitSevenOfPortD) {
  Atmega328pOutputPin<7>::Write(HIGH);

  EXPECT_EQ(PORTD, 0x80u);
  EXPECT_EQ(PORTB, 0x00u);
}

TEST_F(Atmega328pOutputPinTest, WritesPinEightToBitZeroOfPortB) {
  Atmega328pOutputPin<8>::Write(HIGH);

  EXPECT_EQ(PORTB, 0x01u);
  EXPECT_EQ(PORTD, 0x00u);
}

TEST_F(Atmega328pOutputPinTest, WritesPinFourteenToBitZeroOfPortC) {
  Atmega328pOutputPin<14>::Write(HIGH);

  EXPECT_EQ(PORTC, 0x01u);
  EXPECT_EQ(PORTB, 0x00u);
}

TEST_F(Atmega328pOutputPinTest, WritesTheLastPinToBitFiveOfPortC) {
  Atmega328pOutputPin<19>::Write(HIGH);

  EXPECT_EQ(PORTC, 0x20u);
}

}  // namespace
}  // namespace ledcube::internal
