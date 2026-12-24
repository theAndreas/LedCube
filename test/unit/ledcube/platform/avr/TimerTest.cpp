// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/platform/avr/Timer.h"

#include <avr/interrupt.h>
#include <avr/io.h>
#include <gtest/gtest.h>
#include <stdint.h>
#include <utl/status.h>

#include "ledcube/Error.h"
#include "ledcube/hardware/brightness.h"
#include "test/support/fixtures/unit/ledcube/platform/avr/TimerFixture.h"
#include "test/support/timer1.h"

namespace ledcube {
namespace {

/*!
 * Test that Begin() sets Timer1 up for 800 layers a second, 20000 cycles of
 * 16 MHz each, and leaves it stopped until Start(); a timer stopped before
 * takes its top at Start().
 */
TEST_F(TimerTest, CountsTo19999For800InterruptsASecond) {
  Timer<1>::Begin(DoingNothing());
  uint8_t const clock_after_begin{ClockSelect()};

  EXPECT_EQ(Timer<1>::Start(), utl::Status::Ok());
  EXPECT_EQ(clock_after_begin, 0u);
  EXPECT_EQ(ICR1, 19999u);
}

/*!
 * Test that Start() runs Timer1 with its interrupt at the top, ICIE1, and
 * Stop() stops it.
 */
TEST_F(TimerTest, RunsFromStartToStop) {
  Timer<1>::Begin(DoingNothing());

  EXPECT_EQ(Timer<1>::Start(), utl::Status::Ok());
  EXPECT_TRUE(InterruptsAtTheTop());
  Timer<1>::Stop();

  EXPECT_EQ(ClockSelect(), 0u);
}

/*!
 * Test that Start() of a timer that runs already fails.
 */
TEST_F(TimerTest, RefusesToStartTwice) {
  Timer<1>::Begin(DoingNothing());
  EXPECT_EQ(Timer<1>::Start(), utl::Status::Ok());

  EXPECT_EQ(Timer<1>::Start(), Error::kWrongState);
}

/*!
 * Test that level 8, lit 13994 of 65536 of the 20000 counts, lights a layer
 * 4270 counts before the top.
 */
TEST_F(TimerTest, LightsALayerAtTheMiddleLevel4270CyclesBeforeTheNext) {
  Timer<1>::Begin(DoingNothing());

  Timer<1>::SetBrightness(8u);

  EXPECT_EQ(OCR1B, 15729u);
}

/*!
 * Test that level 1, lit 484 of 65536 of the 20000 counts, lights a layer the
 * shortest time but none.
 */
TEST_F(TimerTest, LightsALayerAtTheDarkestLevel147CyclesBeforeTheNext) {
  Timer<1>::Begin(DoingNothing());

  Timer<1>::SetBrightness(1u);

  EXPECT_EQ(OCR1B, 19852u);
}

/*!
 * Test that level 14, the brightest that still takes the interrupt, lights a
 * layer the longest time.
 */
TEST_F(TimerTest, LightsALayerAtTheLevelBelowTheFullTheLongest) {
  Timer<1>::Begin(DoingNothing());

  Timer<1>::SetBrightness(14u);

  EXPECT_EQ(OCR1B, 3253u);
}

/*!
 * Test that a level below the full sets OCIE1B in TIMSK1, the interrupt that
 * calls Light().
 */
TEST_F(TimerTest, TurnsTheInterruptOfCompareMatchBOnBelowTheFullLevel) {
  Timer<1>::Begin(DoingNothing());

  Timer<1>::SetBrightness(8u);

  EXPECT_TRUE(InterruptsAtCompareB());
}

/*!
 * Test that the interrupt of compare match B calls the light Begin() was given.
 */
TEST_F(TimerTest, CallsTheLightOfTheCubeAtCompareMatchB) {
  Timer<1>::Begin(CountingLights());
  Timer<1>::SetBrightness(8u);

  TIMER1_COMPB_vect();

  EXPECT_EQ(lights(), 1u);
}

/*!
 * Test that the full level after a dim one turns OCIE1B off: Update() then
 * shows the layer at once, with no interrupt.
 */
TEST_F(TimerTest, TurnsTheInterruptOfCompareMatchBOffAtTheFullLevel) {
  Timer<1>::Begin(DoingNothing());
  Timer<1>::SetBrightness(8u);

  Timer<1>::SetBrightness(kMaxBrightness);

  EXPECT_FALSE(InterruptsAtCompareB());
}

/*!
 * Test that 0 after a dim level turns OCIE1B off: Update() then shows no layer
 * at all.
 */
TEST_F(TimerTest, TurnsTheInterruptOfCompareMatchBOffAtZero) {
  Timer<1>::Begin(DoingNothing());
  Timer<1>::SetBrightness(8u);

  Timer<1>::SetBrightness(0u);

  EXPECT_FALSE(InterruptsAtCompareB());
}

/*!
 * Test that the level before any SetBrightness() is the full, so that a cube
 * that never dims lights.
 */
TEST_F(TimerTest, IsAtTheFullBrightnessAtStart) {
  EXPECT_EQ(Timer<1>::Brightness(), kMaxBrightness);
}

/*!
 * Test that a level between the dark and the full is kept as set.
 */
TEST_F(TimerTest, KeepsTheBrightnessItWasSet) {
  Timer<1>::SetBrightness(8u);

  EXPECT_EQ(Timer<1>::Brightness(), 8u);
}

/*!
 * Test that no layer waits before any Update(), so that a first Light() lights
 * nothing.
 */
TEST_F(TimerTest, HasNoLayerWaitingAtStart) {
  EXPECT_FALSE(Timer<1>::LayerWaiting());
}

/*!
 * Test that the flag that a layer waits is kept once set, as Update() sets it
 * below the full level.
 */
TEST_F(TimerTest, KeepsWhetherALayerWaits) {
  Timer<1>::SetLayerWaiting(true);

  EXPECT_TRUE(Timer<1>::LayerWaiting());
}

}  // namespace
}  // namespace ledcube
