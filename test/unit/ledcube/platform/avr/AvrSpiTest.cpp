// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/platform/avr/AvrSpi.h"

#include <avr/io.h>
#include <gtest/gtest.h>
#include <stdint.h>

#include <vector>

#include "Arduino.h"
#include "test/support/fixtures/unit/ledcube/platform/avr/AvrSpiFixture.h"

namespace ledcube::internal {
namespace {

/*!
 * Test that Begin() makes SS an output beside MOSI and SCK: as an input at low,
 * it would make the SPI a slave.
 */
TEST_F(AvrSpiTest, MakesMosiSckAndSsOutputsOnBegin) {
  AvrSpi::Begin();

  EXPECT_EQ(mock_pins.modes[11], OUTPUT);
  EXPECT_EQ(mock_pins.modes[13], OUTPUT);
  EXPECT_EQ(mock_pins.modes[10], OUTPUT);
}

/*!
 * Test that Begin() sets SPCR to 0x50, SPE and MSTR, with DORD, CPOL, CPHA and
 * the clock at 0.
 */
TEST_F(AvrSpiTest, MakesTheSpiTheMasterInModeZeroMostSignificantBitFirst) {
  AvrSpi::Begin();

  EXPECT_EQ(SPCR, 0x50u);
}

/*!
 * Test that Begin() sets SPI2X in SPSR, which doubles the quarter of the clock
 * SPCR selects.
 */
TEST_F(AvrSpiTest, DoublesTheClockToHalfTheCpus) {
  AvrSpi::Begin();
  uint8_t const status{SPSR};

  EXPECT_EQ(status, 0x01u);
}

/*!
 * Test that a byte sent after Begin() is the one the mock of SPDR records as
 * sent.
 */
TEST_F(AvrSpiTest, SendsAByte) {
  AvrSpi::Begin();

  AvrSpi::Send(0xA5u);

  EXPECT_EQ(mock_spi.sent, (std::vector<uint8_t>{0xA5u}));
}

}  // namespace
}  // namespace ledcube::internal
