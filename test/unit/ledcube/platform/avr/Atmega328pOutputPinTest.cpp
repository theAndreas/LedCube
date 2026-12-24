// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/platform/avr/Atmega328pOutputPin.h"

#include <avr/io.h>
#include <gtest/gtest.h>
#include <stdint.h>

#include "Arduino.h"
#include "test/support/fixtures/unit/ledcube/platform/avr/Atmega328pOutputPinFixture.h"

namespace ledcube::internal {
namespace {

/*!
 * Test that Begin() makes pin 13, bit 5 of port B, an output, from a port whose
 * pins are all inputs.
 */
TEST_F(Atmega328pOutputPinTest, MakesThePinAnOutput) {
  Atmega328pOutputPin<13>::Begin();

  EXPECT_EQ(DDRB, 0x20u);
}

/*!
 * Test that Begin() does not clear another pin of the port that was an output
 * before.
 */
TEST_F(Atmega328pOutputPinTest, LeavesTheDirectionOfTheOtherPins) {
  DDRB = 0x01u;

  Atmega328pOutputPin<13>::Begin();

  EXPECT_EQ(DDRB, 0x21u);
}

/*!
 * Test that Begin() makes pin 7, the last of port D, an output, and leaves port
 * B, which follows it.
 */
TEST_F(Atmega328pOutputPinTest, MakesTheLastPinOfPortDAnOutput) {
  Atmega328pOutputPin<7>::Begin();

  EXPECT_EQ(DDRD, 0x80u);
  EXPECT_EQ(DDRB, 0x00u);
}

/*!
 * Test that Begin() makes pin 14, A0, an output at bit 0 of port C, which
 * counts its bits from pin 14, not from 8, and leaves port B.
 */
TEST_F(Atmega328pOutputPinTest, MakesTheFirstPinOfPortCAnOutput) {
  Atmega328pOutputPin<14>::Begin();

  EXPECT_EQ(DDRC, 0x01u);
  EXPECT_EQ(DDRB, 0x00u);
}

/*!
 * Test that HIGH on pin 13, from a port at 0, sets its bit alone.
 */
TEST_F(Atmega328pOutputPinTest, WritesHigh) {
  Atmega328pOutputPin<13>::Write(HIGH);

  EXPECT_EQ(PORTB, 0x20u);
}

/*!
 * Test that LOW on pin 13, from a port with every bit set, clears its bit
 * alone.
 */
TEST_F(Atmega328pOutputPinTest, WritesLow) {
  PORTB = 0xFFu;

  Atmega328pOutputPin<13>::Write(LOW);

  EXPECT_EQ(PORTB, 0xDFu);
}

/*!
 * Test that Write() does not clear another pin of the port that was high
 * before.
 */
TEST_F(Atmega328pOutputPinTest, LeavesTheLevelOfTheOtherPins) {
  PORTB = 0x01u;

  Atmega328pOutputPin<13>::Write(HIGH);

  EXPECT_EQ(PORTB, 0x21u);
}

/*!
 * Test that a level of 2 is written as HIGH, as the core's digitalWrite() takes
 * it.
 */
TEST_F(Atmega328pOutputPinTest, WritesALevelOtherThanLowAsHigh) {
  Atmega328pOutputPin<13>::Write(2u);

  EXPECT_EQ(PORTB, 0x20u);
}

/*!
 * Test that pin 0, the first of the board, is the first of port D as well.
 */
TEST_F(Atmega328pOutputPinTest, WritesTheFirstPinToBitZeroOfPortD) {
  Atmega328pOutputPin<0>::Write(HIGH);

  EXPECT_EQ(PORTD, 0x01u);
}

/*!
 * Test that the last pin of port D is written there, and port B, which follows
 * it, is left.
 */
TEST_F(Atmega328pOutputPinTest, WritesPinSevenToBitSevenOfPortD) {
  Atmega328pOutputPin<7>::Write(HIGH);

  EXPECT_EQ(PORTD, 0x80u);
  EXPECT_EQ(PORTB, 0x00u);
}

/*!
 * Test that the first pin of port B, whose bits count from pin 8, is written
 * there, and port D, before it, is left.
 */
TEST_F(Atmega328pOutputPinTest, WritesPinEightToBitZeroOfPortB) {
  Atmega328pOutputPin<8>::Write(HIGH);

  EXPECT_EQ(PORTB, 0x01u);
  EXPECT_EQ(PORTD, 0x00u);
}

/*!
 * Test that A0, the first pin of port C, is written there, and port B, before
 * it, is left.
 */
TEST_F(Atmega328pOutputPinTest, WritesPinFourteenToBitZeroOfPortC) {
  Atmega328pOutputPin<14>::Write(HIGH);

  EXPECT_EQ(PORTC, 0x01u);
  EXPECT_EQ(PORTB, 0x00u);
}

/*!
 * Test that pin 19, A5, the last pin the class takes, is written to port C as
 * well.
 */
TEST_F(Atmega328pOutputPinTest, WritesTheLastPinToBitFiveOfPortC) {
  Atmega328pOutputPin<19>::Write(HIGH);

  EXPECT_EQ(PORTC, 0x20u);
}

}  // namespace
}  // namespace ledcube::internal
