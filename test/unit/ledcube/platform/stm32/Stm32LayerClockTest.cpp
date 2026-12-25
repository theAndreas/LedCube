// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include <HardwareTimer.h>
#include <gtest/gtest.h>
#include <stdint.h>
#include <utl/status.h>

#include "ledcube/Error.h"
#include "test/support/fixtures/unit/ledcube/platform/stm32/Stm32LayerClockFixture.h"

namespace ledcube::internal {
namespace {

/*!
 * Test that the timer overflows 800 times a second, every 60000 counts at the
 * 96 MHz of the Black Pill, whose 120000 cycles a layer take a prescaler of 2.
 */
TEST_F(Stm32LayerClockTest, CountsTo59999For800LayersASecond) {
  Clock::Begin(Counting());

  EXPECT_EQ(TIM3->ARR, 59999u);
}

/*!
 * Test that each number takes the timer of the chip of that number.
 */
TEST(Stm32TimerOfTest, TakesTheTimerOfItsNumber) {
  EXPECT_TRUE(Takes<1u>(*TIM1));
  EXPECT_TRUE(Takes<2u>(*TIM2));
  EXPECT_TRUE(Takes<3u>(*TIM3));
  EXPECT_TRUE(Takes<4u>(*TIM4));
  EXPECT_TRUE(Takes<5u>(*TIM5));
}

/*!
 * Test that Begin() leaves the timer stopped until Start().
 */
TEST_F(Stm32LayerClockTest, LeavesTheTimerStoppedAfterBegin) {
  Clock::Begin(Counting());

  EXPECT_FALSE(TIM3->counts);
}

/*!
 * Test that the interrupt of the overflow calls the update Begin() was given,
 * from Start() on, and that of the compare is off, as nothing dims yet.
 */
TEST_F(Stm32LayerClockTest, CallsTheUpdateAtTheOverflow) {
  Clock::Begin(Counting());
  EXPECT_EQ(Clock::Start(), utl::Status::Ok());

  FireUpdate(*TIM3);
  FireCompare(*TIM3);

  EXPECT_EQ(updates(), 1u);
  EXPECT_EQ(lights(), 0u);
}

/*!
 * Test that Start() begins at the bottom of the count, so that the first layer
 * has its whole time.
 */
TEST_F(Stm32LayerClockTest, StartsAtTheBottomOfTheCount) {
  Clock::Begin(Counting());
  TIM3->CNT = 1234u;

  EXPECT_EQ(Clock::Start(), utl::Status::Ok());

  EXPECT_EQ(TIM3->CNT, 0u);
}

/*!
 * Test that Start() calls no update by itself, though the core left the flag of
 * one behind: a compare set while the timer stands makes it.
 */
TEST_F(Stm32LayerClockTest, ShowsTheFirstLayerOnlyAtTheFirstOverflow) {
  Clock::Begin(Counting());
  Clock::Stop();
  Clock::LightLate(29999u);

  EXPECT_EQ(Clock::Start(), utl::Status::Ok());

  EXPECT_EQ(updates(), 0u);
}

/*!
 * Test that the first Begin() of a timer calls no light, though the count and
 * the compare match at 0: the cube is not ready for it yet. TIM4, as a timer
 * is begun for the first time but once in a program.
 */
TEST_F(Stm32LayerClockTest, LightsNoLayerInTheFirstBegin) {
  ClockOfTim4::Begin(Counting());

  EXPECT_EQ(lights(), 0u);
}

/*!
 * Test that Start() on a timer that runs already fails.
 */
TEST_F(Stm32LayerClockTest, RefusesToStartATimerThatRuns) {
  Clock::Begin(Counting());
  EXPECT_EQ(Clock::Start(), utl::Status::Ok());

  EXPECT_EQ(Clock::Start(), Error::kWrongState);
}

/*!
 * Test that Stop() stops the count, so that no interrupt comes.
 */
TEST_F(Stm32LayerClockTest, StopsTheCount) {
  Clock::Begin(Counting());
  EXPECT_EQ(Clock::Start(), utl::Status::Ok());

  Clock::Stop();
  FireUpdate(*TIM3);

  EXPECT_FALSE(TIM3->counts);
  EXPECT_EQ(updates(), 0u);
}

/*!
 * Test that LightLate() has the compare call the light at the count it is
 * given.
 */
TEST_F(Stm32LayerClockTest, CallsTheLightAtTheCountItIsGiven) {
  Clock::Begin(Counting());
  EXPECT_EQ(Clock::Start(), utl::Status::Ok());

  Clock::LightLate(29999u);
  FireCompare(*TIM3);

  EXPECT_EQ(TIM3->CCR1, 29999u);
  EXPECT_EQ(lights(), 1u);
}

/*!
 * Test that LightLate() lights nothing by itself, though the count passed the
 * compare while its interrupt was off, which leaves its flag raised.
 */
TEST_F(Stm32LayerClockTest, LightsNothingForAMatchBeforeTheLightWasOn) {
  Clock::Begin(Counting());
  EXPECT_EQ(Clock::Start(), utl::Status::Ok());
  FireCompare(*TIM3);

  Clock::LightLate(29999u);

  EXPECT_EQ(lights(), 0u);
}

/*!
 * Test that a level set before Start() dims from Start() on, as the core turns
 * the interrupt of the compare off with the timer, and not on again.
 */
TEST_F(Stm32LayerClockTest, LightsLateWhereItWasSetBeforeTheStart) {
  Clock::Begin(Counting());
  Clock::LightLate(29999u);
  Clock::Stop();

  EXPECT_EQ(Clock::Start(), utl::Status::Ok());
  FireCompare(*TIM3);

  EXPECT_EQ(lights(), 1u);
}

/*!
 * Test that StopLightingLate() turns the interrupt of the compare off, also
 * for the next Start(), and that of the overflow stays.
 */
TEST_F(Stm32LayerClockTest, StopsTheInterruptOfTheCompareAlone) {
  Clock::Begin(Counting());
  Clock::LightLate(29999u);

  Clock::StopLightingLate();
  EXPECT_EQ(Clock::Start(), utl::Status::Ok());
  FireCompare(*TIM3);
  FireUpdate(*TIM3);

  EXPECT_EQ(lights(), 0u);
  EXPECT_EQ(updates(), 1u);
}

/*!
 * Test that Begin() on a timer that runs and dims, as for a cube that takes it
 * from another, stops it, hands both interrupts to the new cube, and keeps the
 * count it lights at.
 */
TEST_F(Stm32LayerClockTest, TakesATimerThatRunsFromTheCubeBefore) {
  Clock::Begin(Ignoring());
  Clock::LightLate(29999u);
  EXPECT_EQ(Clock::Start(), utl::Status::Ok());

  Clock::Begin(Counting());
  EXPECT_FALSE(TIM3->counts);
  EXPECT_EQ(Clock::Start(), utl::Status::Ok());
  FireUpdate(*TIM3);
  FireCompare(*TIM3);

  EXPECT_EQ(updates(), 1u);
  EXPECT_EQ(lights(), 1u);
  EXPECT_EQ(TIM3->CCR1, 29999u);
}

/*!
 * Test that the last light point is the count LightLate() was given last.
 */
TEST_F(Stm32LayerClockTest, KeepsTheCountItLightsAt) {
  Clock::Begin(Counting());

  Clock::LightLate(1234u);
  Clock::LightLate(29999u);

  EXPECT_EQ(Clock::LastLightPoint(), 29999u);
}

/*!
 * Test that a layer has 60000 counts, for its 120000 cycles at 96 MHz.
 */
TEST_F(Stm32LayerClockTest, HasTheCountsOfALayer) {
  Clock::Begin(Counting());

  EXPECT_EQ(Clock::CountsPerLayer(), 60000u);
}

/*!
 * Test that cycles take half as many counts, rounded up, at the prescaler of 2.
 */
TEST_F(Stm32LayerClockTest, CountsHalfTheCyclesRoundedUp) {
  Clock::Begin(Counting());

  EXPECT_EQ(Clock::ToCounts(0u), 0u);
  EXPECT_EQ(Clock::ToCounts(3600u), 1800u);
  EXPECT_EQ(Clock::ToCounts(3601u), 1801u);
}

/*!
 * Test that the greatest cycles it takes, 65535, stay within 32 bits.
 */
TEST_F(Stm32LayerClockTest, CountsTheMostCyclesItTakes) {
  Clock::Begin(Counting());

  EXPECT_EQ(Clock::ToCounts(65535u), 32768u);
}

/*!
 * Test that an action runs with the interrupts off, and they are on after it.
 */
TEST_F(Stm32LayerClockTest, HoldsTheInterruptsOffForAnAction) {
  uint32_t mask_within{0u};

  Clock::WithoutInterrupts([&mask_within] { mask_within = mock_primask; });

  EXPECT_EQ(mask_within, 1u);
  EXPECT_EQ(mock_primask, 0u);
}

/*!
 * Test that interrupts a sketch had turned off stay off after an action.
 */
TEST_F(Stm32LayerClockTest, LeavesInterruptsOffThatWereOff) {
  mock_primask = 1u;

  Clock::WithoutInterrupts([] {});

  EXPECT_EQ(mock_primask, 1u);
}

/*!
 * Test that a share of 0 is lit at the top, where the next layer darkens it.
 */
TEST_F(Stm32LayerClockTest, LightsALayerOfNoTimeAtTheEndOfTheCount) {
  Clock::Begin(Counting());

  EXPECT_EQ(Clock::ToLightAt(0u), 59999u);
}

/*!
 * Test that a share of 32768 of 65536 is lit 30000 of the 60000 counts before
 * the top.
 */
TEST_F(Stm32LayerClockTest, LightsALayerOfHalfTheTimeInTheMiddleOfTheCount) {
  Clock::Begin(Counting());

  EXPECT_EQ(Clock::ToLightAt(32768u), 29999u);
}

/*!
 * Test that the greatest share, 65535, is lit from the start of the count on,
 * its product with the counts within 32 bits.
 */
TEST_F(Stm32LayerClockTest, LightsALayerOfTheLongestTimeAtTheStartOfTheCount) {
  Clock::Begin(Counting());

  EXPECT_EQ(Clock::ToLightAt(65535u), 0u);
}

}  // namespace
}  // namespace ledcube::internal
