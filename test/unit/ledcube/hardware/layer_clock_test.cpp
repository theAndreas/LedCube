// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/hardware/layer_clock.h"

#include <avr/io.h>
#include <gtest/gtest.h>
#include <stdint.h>

#include "test/support/fixtures/unit/ledcube/hardware/layer_clock_fixture.h"

namespace ledcube::internal {
namespace {

// Tests the three that make the rate: the top of 2499, the clock by 8 with a
// clear on the match, and OCIE1A, 2500 counts a layer at 2 MHz.
TEST_F(LayerClockTest, Interrupts800TimesASecondFromBeginOn) {
  BeginLayerClock();

  EXPECT_EQ(OCR1A, 2499u);
  EXPECT_EQ(TCCR1B, 0x0Au);
  EXPECT_EQ(TIMSK1, 0x02u);
}

// Tests a share of 0, lit at the top, where compare match A darkens it.
TEST_F(LayerClockTest, LightsALayerOfNoTimeAtTheEndOfTheCount) {
  EXPECT_EQ(ToLightAt(0u), 2499u);
}

// Tests a share of 32768 of 65536, lit 1250 of the 2500 counts before the top.
TEST_F(LayerClockTest, LightsALayerOfHalfTheTimeInTheMiddleOfTheCount) {
  EXPECT_EQ(ToLightAt(32768u), 1249u);
}

// Tests the greatest share, 65535, lit 2499 counts before the top: from 0 on.
TEST_F(LayerClockTest, LightsALayerOfTheLongestTimeAtTheStartOfTheCount) {
  EXPECT_EQ(ToLightAt(65535u), 0u);
}

/*
 * Tests the count of a layer lit half its time, with OCIE1A on before.
 * - OCR1B takes the count.
 * - OCF1B is written 1, which clears a match flagged before.
 * - OCIE1B is set beside OCIE1A, which stays.
 */
TEST_F(LayerClockTest, LightsLayersLateAtTheCountItIsGiven) {
  TIMSK1 = 0x02u;

  LightLayersLate(1249u);

  EXPECT_EQ(OCR1B, 1249u);
  EXPECT_EQ(TIFR1, 0x04u);
  EXPECT_EQ(TIMSK1, 0x06u);
}

// Tests both interrupts on, of which B goes off: A still clocks the layers.
TEST_F(LayerClockTest, StopsTheInterruptOfCompareMatchBAlone) {
  TIMSK1 = 0x06u;

  StopLightingLayersLate();

  EXPECT_EQ(TIMSK1, 0x02u);
}

}  // namespace
}  // namespace ledcube::internal
