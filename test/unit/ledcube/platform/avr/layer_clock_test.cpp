// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include <avr/interrupt.h>
#include <avr/io.h>
#include <gtest/gtest.h>
#include <stdint.h>
#include <utl/status.h>

#include "ledcube/Error.h"
#include "ledcube/hardware/layer_callbacks.h"
#include "test/support/fixtures/unit/ledcube/platform/avr/layer_clock_fixture.h"
#include "test/support/timer1.h"

namespace ledcube::internal {
namespace {

/*!
 * Test that the timer counts to the top for 800 layers a second from Start()
 * on, 20000 cycles of 16 MHz a layer; a timer stopped before takes its top at
 * Start().
 */
TEST_F(LayerClockTest, CountsTo19999For800LayersASecond) {
  Clock::Begin(Counting());

  EXPECT_EQ(Clock::Start(), utl::Status::Ok());
  EXPECT_EQ(ICR1, 19999u);
}

/*!
 * Test that Begin() leaves the timer stopped: no clock is selected until
 * Start().
 */
TEST_F(LayerClockTest, LeavesTheTimerStoppedAfterBegin) {
  Clock::Begin(Counting());

  EXPECT_EQ(ClockSelect(), 0u);
}

/*!
 * Test that the interrupt at the top of the count calls the update Begin() was
 * given, once Start() runs the timer.
 */
TEST_F(LayerClockTest, CallsTheUpdateAtTheTopOfTheCount) {
  Clock::Begin(Counting());
  EXPECT_EQ(Clock::Start(), utl::Status::Ok());

  TIMER1_CAPT_vect();

  EXPECT_EQ(updates(), 1u);
}

/*!
 * Test that Start() runs the clock at 16 MHz, undivided, as the counts of a
 * layer are cycles.
 */
TEST_F(LayerClockTest, RunsTheCountAtTheClockOfTheCpu) {
  Clock::Begin(Counting());

  EXPECT_EQ(Clock::Start(), utl::Status::Ok());

  EXPECT_EQ(ClockSelect(), 1u);
}

/*!
 * Test that Start() on a timer that runs already, started by another, fails.
 */
TEST_F(LayerClockTest, RefusesToStartATimerThatRuns) {
  Clock::Begin(Counting());
  EXPECT_EQ(Clock::Start(), utl::Status::Ok());

  EXPECT_EQ(Clock::Start(), Error::kWrongState);
}

/*!
 * Test that Stop() stops the count, so that no interrupt comes.
 */
TEST_F(LayerClockTest, StopsTheCount) {
  Clock::Begin(Counting());
  EXPECT_EQ(Clock::Start(), utl::Status::Ok());

  Clock::Stop();

  EXPECT_EQ(ClockSelect(), 0u);
}

/*!
 * Test that Begin() on a timer that runs, as for a cube that takes it from
 * another, stops it and hands its interrupt to the new update.
 */
TEST_F(LayerClockTest, TakesATimerThatRunsFromTheCubeBefore) {
  Clock::Begin(
      LayerCallbacks{&LayerClockTest::Ignore, &LayerClockTest::Ignore});
  EXPECT_EQ(Clock::Start(), utl::Status::Ok());

  Clock::Begin(Counting());
  EXPECT_EQ(Clock::Start(), utl::Status::Ok());
  TIMER1_CAPT_vect();

  EXPECT_EQ(updates(), 1u);
}

/*!
 * Test that Begin() of a timer whose compare match B is on, as for a cube that
 * takes it from one that dims, keeps the compare and hands it to the new light.
 */
TEST_F(LayerClockTest, KeepsTheCompareOfTheCubeBeforeForTheNewLight) {
  Clock::Begin(
      LayerCallbacks{&LayerClockTest::Ignore, &LayerClockTest::Ignore});
  Clock::LightLate(9999u);

  Clock::Begin(Counting());
  TIMER1_COMPB_vect();

  EXPECT_EQ(OCR1B, 9999u);
  EXPECT_EQ(lights(), 1u);
}

/*!
 * Test that LightLate() sets compare match B at the count it is given and
 * turns its interrupt on.
 *
 * - OCR1B takes the count.
 * - OCIE1B is set in TIMSK1.
 */
TEST_F(LayerClockTest, LightsLayersLateAtTheCountItIsGiven) {
  Clock::Begin(Counting());

  Clock::LightLate(9999u);

  EXPECT_EQ(OCR1B, 9999u);
  EXPECT_TRUE(InterruptsAtCompareB());
}

/*!
 * Test that the interrupt of compare match B calls the light Begin() was given.
 */
TEST_F(LayerClockTest, CallsTheLightAtTheCountItIsGiven) {
  Clock::Begin(Counting());
  Clock::LightLate(9999u);

  TIMER1_COMPB_vect();

  EXPECT_EQ(lights(), 1u);
}

/*!
 * Test that LastLightPoint() is the count LightLate() set last.
 */
TEST_F(LayerClockTest, KeepsTheCountItLightsAt) {
  Clock::Begin(Counting());

  Clock::LightLate(1234u);

  EXPECT_EQ(Clock::LastLightPoint(), 1234u);
}

/*!
 * Test that a count beyond the top is refused: the compare stays at the count
 * set before.
 */
TEST_F(LayerClockTest, KeepsTheCountBeforeForOneBeyondTheTop) {
  Clock::Begin(Counting());
  Clock::LightLate(1234u);

  Clock::LightLate(20000u);

  EXPECT_EQ(OCR1B, 1234u);
  EXPECT_EQ(Clock::LastLightPoint(), 1234u);
}

/*!
 * Test that StopLightingLate() turns the interrupt of compare match B off, and
 * that of the top stays.
 */
TEST_F(LayerClockTest, StopsTheInterruptOfCompareMatchBAlone) {
  Clock::Begin(Counting());
  EXPECT_EQ(Clock::Start(), utl::Status::Ok());
  Clock::LightLate(9999u);

  Clock::StopLightingLate();

  EXPECT_FALSE(InterruptsAtCompareB());
  EXPECT_TRUE(InterruptsAtTheTop());
}

/*!
 * Test that Count() is where the counter is.
 */
TEST_F(LayerClockTest, ReadsTheCount) {
  TCNT1 = 4321u;

  EXPECT_EQ(Clock::Count(), 4321u);
}

/*!
 * Test that a layer has 20000 counts at 16 MHz, one for each cycle.
 */
TEST_F(LayerClockTest, CountsACycleACount) {
  EXPECT_EQ(Clock::CountsPerLayer(), 20000u);
  EXPECT_EQ(Clock::ToCounts(1500u), 1500u);
}

/*!
 * Test that WithoutInterrupts() calls the action once.
 */
TEST_F(LayerClockTest, CallsAnActionWithoutInterruptsOnce) {
  uint8_t calls{0u};

  Clock::WithoutInterrupts([&calls] { calls++; });

  EXPECT_EQ(calls, 1u);
}

/*!
 * Test that a share of 0 is lit at the top, where the next layer darkens it.
 */
TEST_F(LayerClockTest, LightsALayerOfNoTimeAtTheEndOfTheCount) {
  EXPECT_EQ(Clock::ToLightAt(0u), 19999u);
}

/*!
 * Test that a share of 32768 of 65536 is lit 10000 of the 20000 counts before
 * the top.
 */
TEST_F(LayerClockTest, LightsALayerOfHalfTheTimeInTheMiddleOfTheCount) {
  EXPECT_EQ(Clock::ToLightAt(32768u), 9999u);
}

/*!
 * Test that the greatest share, 65535, is lit 19999 counts before the top:
 * from 0 on.
 */
TEST_F(LayerClockTest, LightsALayerOfTheLongestTimeAtTheStartOfTheCount) {
  EXPECT_EQ(Clock::ToLightAt(65535u), 0u);
}

}  // namespace
}  // namespace ledcube::internal
