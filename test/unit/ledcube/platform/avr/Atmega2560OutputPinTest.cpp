// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/platform/avr/Atmega2560OutputPin.h"

#include <avr/interrupt.h>
#include <avr/io.h>
#include <gtest/gtest.h>
#include <stdint.h>

#include "Arduino.h"
#include "test/support/fixtures/unit/ledcube/platform/avr/Atmega2560OutputPinFixture.h"

namespace ledcube::internal {
namespace {

/*!
 * Test that Begin() makes pin 53, SS, bit 0 of port B, an output, from a port
 * whose pins are all inputs.
 */
TEST_F(Atmega2560OutputPinTest, MakesThePinAnOutput) {
  Atmega2560OutputPin<53>::Begin();

  EXPECT_EQ(DDRB, 0x01u);
}

/*!
 * Test that Begin() does not clear another pin of the port that was an output
 * before.
 */
TEST_F(Atmega2560OutputPinTest, LeavesTheDirectionOfTheOtherPins) {
  DDRB = 0x80u;

  Atmega2560OutputPin<53>::Begin();

  EXPECT_EQ(DDRB, 0x81u);
}

/*!
 * Test that Begin() makes pin 9, bit 6 of port H, an output: a port beyond the
 * I/O space, which the class changes otherwise than the ports before it.
 */
TEST_F(Atmega2560OutputPinTest, MakesAPinOfPortHAnOutput) {
  DDRH = 0x01u;

  Atmega2560OutputPin<9>::Begin();

  EXPECT_EQ(DDRH, 0x41u);
}

/*!
 * Test that Begin() makes pin 22, bit 0 of port A, an output there.
 */
TEST_F(Atmega2560OutputPinTest, MakesAPinOfPortAAnOutput) {
  Atmega2560OutputPin<22>::Begin();

  EXPECT_EQ(DDRA, 0x01u);
}

/*!
 * Test that Begin() makes pin 37, bit 0 of port C, an output there.
 */
TEST_F(Atmega2560OutputPinTest, MakesAPinOfPortCAnOutput) {
  Atmega2560OutputPin<37>::Begin();

  EXPECT_EQ(DDRC, 0x01u);
}

/*!
 * Test that Begin() makes pin 38, bit 7 of port D, an output there.
 */
TEST_F(Atmega2560OutputPinTest, MakesAPinOfPortDAnOutput) {
  Atmega2560OutputPin<38>::Begin();

  EXPECT_EQ(DDRD, 0x80u);
}

/*!
 * Test that Begin() makes pin 5, bit 3 of port E, an output there.
 */
TEST_F(Atmega2560OutputPinTest, MakesAPinOfPortEAnOutput) {
  Atmega2560OutputPin<5>::Begin();

  EXPECT_EQ(DDRE, 0x08u);
}

/*!
 * Test that Begin() makes pin 61, A7, bit 7 of port F, an output there.
 */
TEST_F(Atmega2560OutputPinTest, MakesAPinOfPortFAnOutput) {
  Atmega2560OutputPin<61>::Begin();

  EXPECT_EQ(DDRF, 0x80u);
}

/*!
 * Test that Begin() makes pin 41, bit 0 of port G, an output there.
 */
TEST_F(Atmega2560OutputPinTest, MakesAPinOfPortGAnOutput) {
  Atmega2560OutputPin<41>::Begin();

  EXPECT_EQ(DDRG, 0x01u);
}

/*!
 * Test that Begin() makes pin 14, bit 1 of port J, an output there.
 */
TEST_F(Atmega2560OutputPinTest, MakesAPinOfPortJAnOutput) {
  Atmega2560OutputPin<14>::Begin();

  EXPECT_EQ(DDRJ, 0x02u);
}

/*!
 * Test that Begin() makes pin 62, A8, bit 0 of port K, an output there.
 */
TEST_F(Atmega2560OutputPinTest, MakesAPinOfPortKAnOutput) {
  Atmega2560OutputPin<62>::Begin();

  EXPECT_EQ(DDRK, 0x01u);
}

/*!
 * Test that Begin() makes pin 49, bit 0 of port L, an output there.
 */
TEST_F(Atmega2560OutputPinTest, MakesAPinOfPortLAnOutput) {
  Atmega2560OutputPin<49>::Begin();

  EXPECT_EQ(DDRL, 0x01u);
}

/*!
 * Test that HIGH on pin 51, MOSI, from a port at 0, sets bit 2 of port B alone.
 */
TEST_F(Atmega2560OutputPinTest, WritesHigh) {
  Atmega2560OutputPin<51>::Write(HIGH);

  EXPECT_EQ(PORTB, 0x04u);
}

/*!
 * Test that LOW on pin 51, from a port with every bit set, clears its bit
 * alone.
 */
TEST_F(Atmega2560OutputPinTest, WritesLow) {
  PORTB = 0xFFu;

  Atmega2560OutputPin<51>::Write(LOW);

  EXPECT_EQ(PORTB, 0xFBu);
}

/*!
 * Test that Write() does not clear another pin of the port that was high
 * before.
 */
TEST_F(Atmega2560OutputPinTest, LeavesTheLevelOfTheOtherPins) {
  PORTB = 0x01u;

  Atmega2560OutputPin<51>::Write(HIGH);

  EXPECT_EQ(PORTB, 0x05u);
}

/*!
 * Test that a level of 2 is written as HIGH, as the core's digitalWrite() takes
 * it.
 */
TEST_F(Atmega2560OutputPinTest, WritesALevelOtherThanLowAsHigh) {
  Atmega2560OutputPin<51>::Write(2u);

  EXPECT_EQ(PORTB, 0x04u);
}

/*!
 * Test that HIGH on pin 9, from a port H at 0, sets its bit 6 alone.
 */
TEST_F(Atmega2560OutputPinTest, WritesHighToPortH) {
  Atmega2560OutputPin<9>::Write(HIGH);

  EXPECT_EQ(PORTH, 0x40u);
}

/*!
 * Test that LOW on pin 9, from a port H with every bit set, clears its bit
 * alone.
 */
TEST_F(Atmega2560OutputPinTest, WritesLowToPortH) {
  PORTH = 0xFFu;

  Atmega2560OutputPin<9>::Write(LOW);

  EXPECT_EQ(PORTH, 0xBFu);
}

/*!
 * Test that a write to port H, which turns the interrupts off for its read,
 * change and write, turns them on again as it found them.
 */
TEST_F(Atmega2560OutputPinTest, LeavesTheInterruptsOnAfterAWriteToPortH) {
  SREG = kInterruptsOn;

  Atmega2560OutputPin<9>::Write(HIGH);

  EXPECT_EQ(SREG, kInterruptsOn);
}

/*!
 * Test that pin 0, the first of the board, is bit 0 of port E.
 */
TEST_F(Atmega2560OutputPinTest, WritesTheFirstPinToBitZeroOfPortE) {
  Atmega2560OutputPin<0>::Write(HIGH);

  EXPECT_EQ(PORTE, 0x01u);
}

/*!
 * Test that pin 2 is bit 4 of port E, where the pins skip bits 2 and 3.
 */
TEST_F(Atmega2560OutputPinTest, WritesPinTwoToBitFourOfPortE) {
  Atmega2560OutputPin<2>::Write(HIGH);

  EXPECT_EQ(PORTE, 0x10u);
}

/*!
 * Test that pin 4 is bit 5 of port G, between two pins of port E.
 */
TEST_F(Atmega2560OutputPinTest, WritesPinFourToBitFiveOfPortG) {
  Atmega2560OutputPin<4>::Write(HIGH);

  EXPECT_EQ(PORTG, 0x20u);
  EXPECT_EQ(PORTE, 0x00u);
}

/*!
 * Test that pin 13, the Mega's LED, is bit 7 of port B.
 */
TEST_F(Atmega2560OutputPinTest, WritesPinThirteenToBitSevenOfPortB) {
  Atmega2560OutputPin<13>::Write(HIGH);

  EXPECT_EQ(PORTB, 0x80u);
}

/*!
 * Test that pin 14 is bit 1 of port J.
 */
TEST_F(Atmega2560OutputPinTest, WritesPinFourteenToBitOneOfPortJ) {
  Atmega2560OutputPin<14>::Write(HIGH);

  EXPECT_EQ(PORTJ, 0x02u);
}

/*!
 * Test that pin 15 is bit 0 of port J, the bits counting down as the pins
 * count up.
 */
TEST_F(Atmega2560OutputPinTest, WritesPinFifteenToBitZeroOfPortJ) {
  Atmega2560OutputPin<15>::Write(HIGH);

  EXPECT_EQ(PORTJ, 0x01u);
}

/*!
 * Test that pin 21, SCL, is bit 0 of port D, the last of the pins 18 to 21
 * whose bits count down from 3.
 */
TEST_F(Atmega2560OutputPinTest, WritesPinTwentyOneToBitZeroOfPortD) {
  Atmega2560OutputPin<21>::Write(HIGH);

  EXPECT_EQ(PORTD, 0x01u);
}

/*!
 * Test that pin 22, the first of the double row, is bit 0 of port A.
 */
TEST_F(Atmega2560OutputPinTest, WritesPinTwentyTwoToBitZeroOfPortA) {
  Atmega2560OutputPin<22>::Write(HIGH);

  EXPECT_EQ(PORTA, 0x01u);
}

/*!
 * Test that pin 30 is bit 7 of port C, whose bits count down from there.
 */
TEST_F(Atmega2560OutputPinTest, WritesPinThirtyToBitSevenOfPortC) {
  Atmega2560OutputPin<30>::Write(HIGH);

  EXPECT_EQ(PORTC, 0x80u);
}

/*!
 * Test that pin 38 is bit 7 of port D, apart from the other pins of the port.
 */
TEST_F(Atmega2560OutputPinTest, WritesPinThirtyEightToBitSevenOfPortD) {
  Atmega2560OutputPin<38>::Write(HIGH);

  EXPECT_EQ(PORTD, 0x80u);
}

/*!
 * Test that pin 42 is bit 7 of port L, whose bits count down to pin 49.
 */
TEST_F(Atmega2560OutputPinTest, WritesPinFortyTwoToBitSevenOfPortL) {
  Atmega2560OutputPin<42>::Write(HIGH);

  EXPECT_EQ(PORTL, 0x80u);
}

/*!
 * Test that pin 54, A0, is bit 0 of port F.
 */
TEST_F(Atmega2560OutputPinTest, WritesPinFiftyFourToBitZeroOfPortF) {
  Atmega2560OutputPin<54>::Write(HIGH);

  EXPECT_EQ(PORTF, 0x01u);
}

/*!
 * Test that pin 69, A15, the last pin the class takes, is bit 7 of port K.
 */
TEST_F(Atmega2560OutputPinTest, WritesTheLastPinToBitSevenOfPortK) {
  Atmega2560OutputPin<69>::Write(HIGH);

  EXPECT_EQ(PORTK, 0x80u);
}

}  // namespace
}  // namespace ledcube::internal
