// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/hardware/Atmega328pTimer1.h"

#include <avr/io.h>
#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/hardware/brightness.h"
#include "test/support/fixtures/unit/ledcube/hardware/Atmega328pTimer1Fixture.h"

namespace ledcube {
namespace {

/*!
 * Test that Begin() sets the top of the count on the Uno: 16 MHz by 8 is 2500
 * counts a layer.
 */
TEST_F(Atmega328pTimer1Test, CountsTo2499For800InterruptsASecond) {
  Atmega328pTimer1::Begin();

  EXPECT_EQ(OCR1A, 2499u);
}

/*!
 * Test that Begin() sets TCCR1B to 0x0A: WGM12 to clear on a match of OCR1A,
 * CS11 for the clock by 8.
 */
TEST_F(Atmega328pTimer1Test, ClearsOnCompareMatchWithTheClockByEight) {
  Atmega328pTimer1::Begin();

  EXPECT_EQ(TCCR1B, 0x0Au);
}

/*!
 * Test that Begin() clears WGM10 in TCCR1A, the PWM the core's start-up leaves.
 */
TEST_F(Atmega328pTimer1Test, TakesTheTimerFromThePwmTheCoreSetsUp) {
  TCCR1A = 0x01u;

  Atmega328pTimer1::Begin();

  EXPECT_EQ(TCCR1A, 0x00u);
}

/*!
 * Test that Begin() resets a count left anywhere before, so that the first
 * layer has its whole time.
 */
TEST_F(Atmega328pTimer1Test, StartsTheCountAtZero) {
  TCNT1 = 1234u;

  Atmega328pTimer1::Begin();

  EXPECT_EQ(TCNT1, 0u);
}

/*!
 * Test that Begin() sets OCIE1A in TIMSK1, the interrupt the sketch calls
 * Update() from.
 */
TEST_F(Atmega328pTimer1Test, EnablesTheInterruptOfCompareMatchA) {
  Atmega328pTimer1::Begin();

  EXPECT_EQ(TIMSK1, 0x02u);
}

/*!
 * Test that Begin() leaves TOIE1, the interrupt of the overflow, set as it was
 * before.
 */
TEST_F(Atmega328pTimer1Test, LeavesTheOtherInterruptsOfTheTimer) {
  TIMSK1 = 0x01u;

  Atmega328pTimer1::Begin();

  EXPECT_EQ(TIMSK1, 0x03u);
}

/*!
 * Test that level 8, lit 13994 of 65536 of the 2500 counts, lights a layer 533
 * counts before the top.
 */
TEST_F(Atmega328pTimer1Test,
       LightsALayerAtTheMiddleLevel533TicksBeforeTheNext) {
  Atmega328pTimer1::SetBrightness(8u);

  EXPECT_EQ(OCR1B, 1966u);
}

/*!
 * Test that level 1, lit 484 of 65536 of the 2500 counts, lights a layer the
 * shortest time but none.
 */
TEST_F(Atmega328pTimer1Test,
       LightsALayerAtTheDarkestLevel18TicksBeforeTheNext) {
  Atmega328pTimer1::SetBrightness(1u);

  EXPECT_EQ(OCR1B, 2481u);
}

/*!
 * Test that level 14, the brightest that still takes the interrupt, lights a
 * layer the longest time.
 */
TEST_F(Atmega328pTimer1Test,
       LightsALayerAtTheLevelBelowTheFull2093TicksBeforeTheNext) {
  Atmega328pTimer1::SetBrightness(14u);

  EXPECT_EQ(OCR1B, 406u);
}

/*!
 * Test that a level below the full sets OCIE1B in TIMSK1, the interrupt the
 * sketch calls Light() from.
 */
TEST_F(Atmega328pTimer1Test,
       TurnsTheInterruptOfCompareMatchBOnBelowTheFullLevel) {
  Atmega328pTimer1::SetBrightness(8u);

  EXPECT_EQ(TIMSK1, 0x04u);
}

/*!
 * Test that SetBrightness() writes a 1 to OCF1B, which clears it: a match
 * flagged before would light the next layer at once.
 */
TEST_F(Atmega328pTimer1Test, ClearsAMatchOfCompareBFlaggedBefore) {
  Atmega328pTimer1::SetBrightness(8u);

  EXPECT_EQ(TIFR1, 0x04u);
}

/*!
 * Test that SetBrightness() after Begin() leaves OCIE1A set.
 */
TEST_F(Atmega328pTimer1Test, LeavesTheInterruptOfCompareMatchAOn) {
  Atmega328pTimer1::Begin();

  Atmega328pTimer1::SetBrightness(8u);

  EXPECT_EQ(TIMSK1, 0x06u);
}

/*!
 * Test that the full level after a dim one turns OCIE1B off: Update() then
 * shows the layer at once, with no interrupt.
 */
TEST_F(Atmega328pTimer1Test,
       TurnsTheInterruptOfCompareMatchBOffAtTheFullLevel) {
  Atmega328pTimer1::SetBrightness(8u);

  Atmega328pTimer1::SetBrightness(kMaxBrightness);

  EXPECT_EQ(TIMSK1, 0x00u);
}

/*!
 * Test that 0 after a dim level turns OCIE1B off: Update() then shows no layer
 * at all.
 */
TEST_F(Atmega328pTimer1Test, TurnsTheInterruptOfCompareMatchBOffAtZero) {
  Atmega328pTimer1::SetBrightness(8u);

  Atmega328pTimer1::SetBrightness(0u);

  EXPECT_EQ(TIMSK1, 0x00u);
}

/*!
 * Test that the level before any SetBrightness() is the full, so that a cube
 * that never dims lights.
 */
TEST_F(Atmega328pTimer1Test, IsAtTheFullBrightnessAtStart) {
  EXPECT_EQ(Atmega328pTimer1::Brightness(), kMaxBrightness);
}

/*!
 * Test that a level between the dark and the full, which only a stored one
 * gives, is kept as set.
 */
TEST_F(Atmega328pTimer1Test, KeepsTheBrightnessItWasSet) {
  Atmega328pTimer1::SetBrightness(8u);

  EXPECT_EQ(Atmega328pTimer1::Brightness(), 8u);
}

/*!
 * Test that no layer waits before any Update(), so that a first Light() lights
 * nothing.
 */
TEST_F(Atmega328pTimer1Test, HasNoLayerWaitingAtStart) {
  EXPECT_FALSE(Atmega328pTimer1::LayerWaiting());
}

/*!
 * Test that the flag that a layer waits is kept once set, as Update() sets it
 * below the full level.
 */
TEST_F(Atmega328pTimer1Test, KeepsWhetherALayerWaits) {
  Atmega328pTimer1::SetLayerWaiting(true);

  EXPECT_TRUE(Atmega328pTimer1::LayerWaiting());
}

/*!
 * Test that interrupts on before are back on after OCR1B is written with them
 * off, as its two bytes share a place with the other registers.
 */
TEST_F(Atmega328pTimer1Test, TurnsTheInterruptsBackOnAfterItSetsTheCount) {
  SREG = 0x80u;

  Atmega328pTimer1::SetBrightness(8u);

  EXPECT_EQ(SREG, 0x80u);
}

/*!
 * Test that interrupts off before, as in an interrupt, are not turned on by the
 * write of the count.
 */
TEST_F(Atmega328pTimer1Test, LeavesTheInterruptsOffWhereTheyWereOff) {
  SREG = 0x00u;

  Atmega328pTimer1::SetBrightness(8u);

  EXPECT_EQ(SREG, 0x00u);
}

}  // namespace
}  // namespace ledcube
