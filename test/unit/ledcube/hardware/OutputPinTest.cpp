// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/hardware/OutputPin.h"

#include <gtest/gtest.h>
#include <stddef.h>

#include "Arduino.h"
#include "test/support/fixtures/unit/ledcube/hardware/OutputPinFixture.h"

namespace ledcube::internal {
namespace {

/*!
 * Test that on the host, with no ATmega328P, Begin() hands the pin to the core,
 * which makes it an output.
 */
TEST_F(OutputPinTest, MakesThePinAnOutput) {
  OutputPin<7>::Begin();

  EXPECT_EQ(mock_pins.modes[7], OUTPUT);
}

/*!
 * Test that on the host Write() hands the pin and the level to the core's
 * digitalWrite(), once.
 */
TEST_F(OutputPinTest, WritesHigh) {
  OutputPin<7>::Write(HIGH);

  ASSERT_EQ(mock_pins.writes.size(), size_t{1});
  EXPECT_EQ(mock_pins.writes[0].pin, 7);
  EXPECT_EQ(mock_pins.writes[0].level, HIGH);
}

/*!
 * Test that LOW is handed on as well, so that the level is passed on rather
 * than fixed.
 */
TEST_F(OutputPinTest, WritesLow) {
  OutputPin<7>::Write(LOW);

  ASSERT_EQ(mock_pins.writes.size(), size_t{1});
  EXPECT_EQ(mock_pins.writes[0].pin, 7);
  EXPECT_EQ(mock_pins.writes[0].level, LOW);
}

}  // namespace
}  // namespace ledcube::internal
