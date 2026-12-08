// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/hardware/AvrSpi.h"

#include <avr/io.h>
#include <gtest/gtest.h>
#include <stdint.h>

#include <vector>

#include "Arduino.h"

namespace ledcube::internal {
namespace {

class AvrSpiTest : public ::testing::Test {
 protected:
  void TearDown() override {
    mock_pins = MockPins{};
    ResetMockSpi();
  }
};

TEST_F(AvrSpiTest, MakesMosiSckAndSsOutputsOnBegin) {
  AvrSpi::Begin();

  EXPECT_EQ(mock_pins.modes[11], OUTPUT);
  EXPECT_EQ(mock_pins.modes[13], OUTPUT);
  EXPECT_EQ(mock_pins.modes[10], OUTPUT);
}

TEST_F(AvrSpiTest, MakesTheSpiTheMasterInModeZeroMostSignificantBitFirst) {
  AvrSpi::Begin();

  EXPECT_EQ(SPCR, 0x50u);
}

TEST_F(AvrSpiTest, DoublesTheClockToHalfTheCpus) {
  AvrSpi::Begin();
  uint8_t const status{SPSR};

  EXPECT_EQ(status, 0x01u);
}

TEST_F(AvrSpiTest, SendsAByte) {
  AvrSpi::Begin();

  AvrSpi::Send(0xA5u);

  EXPECT_EQ(mock_spi.sent, (std::vector<uint8_t>{0xA5u}));
}

}  // namespace
}  // namespace ledcube::internal
