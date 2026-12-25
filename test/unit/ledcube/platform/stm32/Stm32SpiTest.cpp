// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/platform/stm32/Stm32Spi.h"

#include <SPI.h>
#include <gtest/gtest.h>
#include <stdint.h>

#include <vector>

#include "test/support/fixtures/unit/ledcube/platform/stm32/Stm32SpiFixture.h"

namespace ledcube::internal {
namespace {

/*!
 * Test that Begin() turns the bus on, whose pins the core then takes, and sends
 * nothing yet.
 */
TEST_F(Stm32SpiTest, TurnsTheBusOnOnBegin) {
  Stm32Spi::Begin();

  EXPECT_TRUE(mock_spi_bus.begun);
  EXPECT_TRUE(mock_spi_bus.sent.empty());
}

/*!
 * Test that Begin() leaves the bus in mode 0, the most significant bit first,
 * as the 74HC595 take a bit at the rising edge and the chain its first bit
 * farthest.
 */
TEST_F(Stm32SpiTest, ShiftsInModeZeroMostSignificantBitFirst) {
  Stm32Spi::Begin();

  EXPECT_EQ(mock_spi_bus.settings.data_mode, SPI_MODE0);
  EXPECT_EQ(mock_spi_bus.settings.bit_order, MSBFIRST);
}

/*!
 * Test that Begin() asks for 12 MHz, not the 4 MHz the core's begin() sets.
 */
TEST_F(Stm32SpiTest, RunsAtTwelveMegahertzAtMost) {
  Stm32Spi::Begin();

  EXPECT_EQ(mock_spi_bus.settings.clock, 12000000u);
}

/*!
 * Test that bytes sent after Begin() go out unchanged and in their order.
 */
TEST_F(Stm32SpiTest, SendsBytesInTheirOrder) {
  Stm32Spi::Begin();

  Stm32Spi::Send(0xA5u);
  Stm32Spi::Send(0x01u);

  EXPECT_EQ(mock_spi_bus.sent, (std::vector<uint8_t>{0xA5u, 0x01u}));
}

/*!
 * Test that a second Begin(), as of a second LedCube::Begin(), leaves the bus
 * at its clock and sending.
 */
TEST_F(Stm32SpiTest, SendsAfterASecondBegin) {
  Stm32Spi::Begin();
  Stm32Spi::Begin();

  Stm32Spi::Send(0x80u);

  EXPECT_EQ(mock_spi_bus.settings.clock, 12000000u);
  EXPECT_EQ(mock_spi_bus.sent, (std::vector<uint8_t>{0x80u}));
}

}  // namespace
}  // namespace ledcube::internal
