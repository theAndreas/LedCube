// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/hardware/layer_clock.h"

#include <avr/io.h>
#include <gtest/gtest.h>
#include <stdint.h>

namespace ledcube::internal {
namespace {

class LayerClockTest : public ::testing::Test {
 protected:
  void TearDown() override {
    TCCR1A = 0u;
    TCCR1B = 0u;
    TIMSK1 = 0u;
    TIFR1 = 0u;
    OCR1A = 0u;
    OCR1B = 0u;
    TCNT1 = 0u;
    SREG = 0u;
  }
};

TEST_F(LayerClockTest, Interrupts800TimesASecondFromBeginOn) {
  BeginLayerClock();

  EXPECT_EQ(OCR1A, 2499u);
  EXPECT_EQ(TCCR1B, 0x0Au);
  EXPECT_EQ(TIMSK1, 0x02u);
}

TEST_F(LayerClockTest, LightsALayerOfNoTimeAtTheEndOfTheCount) {
  EXPECT_EQ(ToLightAt(0u), 2499u);
}

TEST_F(LayerClockTest, LightsALayerOfHalfTheTimeInTheMiddleOfTheCount) {
  EXPECT_EQ(ToLightAt(32768u), 1249u);
}

TEST_F(LayerClockTest, LightsALayerOfTheLongestTimeAtTheStartOfTheCount) {
  EXPECT_EQ(ToLightAt(65535u), 0u);
}

TEST_F(LayerClockTest, LightsLayersLateAtTheCountItIsGiven) {
  TIMSK1 = 0x02u;

  LightLayersLate(1249u);

  EXPECT_EQ(OCR1B, 1249u);
  EXPECT_EQ(TIFR1, 0x04u);
  EXPECT_EQ(TIMSK1, 0x06u);
}

TEST_F(LayerClockTest, StopsTheInterruptOfCompareMatchBAlone) {
  TIMSK1 = 0x06u;

  StopLightingLayersLate();

  EXPECT_EQ(TIMSK1, 0x02u);
}

}  // namespace
}  // namespace ledcube::internal
