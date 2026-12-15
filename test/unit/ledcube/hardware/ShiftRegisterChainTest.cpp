// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/hardware/ShiftRegisterChain.h"

#include <gtest/gtest.h>
#include <stddef.h>
#include <stdint.h>

#include <vector>

#include "Arduino.h"
#include "avr/io.h"
#include "ledcube/Frame.h"
#include "ledcube/config.h"
#include "test/support/fixtures/unit/ledcube/hardware/ShiftRegisterChainFixture.h"

namespace ledcube::internal {
namespace {

using Chain = ShiftRegisterChain<kDataPin, kClockPin, kStoragePin>;

// Tests the three pins of the chain: as inputs, a write would only switch
// their pull-ups.
TEST_F(ShiftRegisterChainTest, MakesItsPinsOutputsOnBegin) {
  Chain::Begin();

  EXPECT_EQ(mock_pins.modes[kDataPin], OUTPUT);
  EXPECT_EQ(mock_pins.modes[kClockPin], OUTPUT);
  EXPECT_EQ(mock_pins.modes[kStoragePin], OUTPUT);
}

// Tests the three pins of the chain, which no other part, as OE, may take.
TEST_F(ShiftRegisterChainTest, TakesThePinsItIsGiven) {
  EXPECT_TRUE(Chain::TakesPin(kDataPin));
  EXPECT_TRUE(Chain::TakesPin(kClockPin));
  EXPECT_TRUE(Chain::TakesPin(kStoragePin));
}

// Tests pin 9, which the example of Atmega328pTimer1Oe takes for OE.
TEST_F(ShiftRegisterChainTest, LeavesAnyOtherPin) {
  EXPECT_FALSE(Chain::TakesPin(9u));
}

// Tests MISO in either build: the SPI makes it an input, so that a write to
// it would only switch its pull-up.
TEST_F(ShiftRegisterChainTest, TakesMisoOnlyWithTheSpi) {
  EXPECT_EQ(Chain::TakesPin(MISO), LEDCUBE_USE_SPI == 1);
}

// Tests one latch of zeros in all nine registers, so that the cube is dark
// whatever they held at power-on.
TEST_F(ShiftRegisterChainTest, ClearsEveryRegisterOnBegin) {
  Chain::Begin();

  EXPECT_EQ(Latched(), (std::vector<Bytes>{{0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                                            0x00, 0x00, 0x00}}));
}

/*
 * Tests Clear() after a layer with every voxel lit was shown.
 * - Shows layer 0 of a frame with every voxel set, then forgets the writes.
 * - Clear() latches zeros into all nine registers, once.
 */
TEST_F(ShiftRegisterChainTest, ClearsEveryRegister) {
  Chain::Begin();
  Frame frame;
  frame.SetVoxels();
  Chain::ShiftLayer(frame, 0);
  Chain::Show();
  ForgetWrites();

  Chain::Clear();

  EXPECT_EQ(Latched(), (std::vector<Bytes>{{0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                                            0x00, 0x00, 0x00}}));
}

// Tests a lit layer shifted in without Show(): the outputs keep what they
// latched before, so no latch comes.
TEST_F(ShiftRegisterChainTest, ShowsNothingWhileItShiftsALayer) {
  Chain::Begin();
  Frame frame;
  frame.SetVoxels();
  ForgetWrites();

  Chain::ShiftLayer(frame, 0);

  EXPECT_TRUE(Latched().empty());
}

/*
 * Tests layer 5 with voxels at both ends of its rows, beside a lit row of
 * layer 4.
 * - Sets rows 0 and 7 of layer 5, and row 3 of layer 4, which must not show.
 * - Shifts layer 5 in and shows it.
 * - One latch: the byte of the layers with bit 5, then the rows 0 to 7.
 */
TEST_F(ShiftRegisterChainTest, ShowsTheBitOfTheLayerThenItsRows) {
  Chain::Begin();
  Frame frame;
  frame.SetVoxelsXFast(0, 5, 0x03);
  frame.SetVoxelsXFast(7, 5, 0x80);
  frame.SetVoxelsXFast(3, 4, 0xFF);
  ForgetWrites();
  Chain::ShiftLayer(frame, 5);

  Chain::Show();

  EXPECT_EQ(Latched(), (std::vector<Bytes>{{0x20, 0x03, 0x00, 0x00, 0x00, 0x00,
                                            0x00, 0x00, 0x80}}));
}

/*
 * Tests Darken() after a lit layer was shown. The layer shown before would
 * light the next layer's rows for as long as its transistor takes to switch
 * off, as both latch on the same edge; and a brightness below the full darkens
 * the layer before its time is over.
 * - Shows layer 0 of a frame with every voxel set, then forgets the writes.
 * - Darken() latches zeros into all nine registers.
 */
TEST_F(ShiftRegisterChainTest, DarkensTheCubeAfterItShowedALayer) {
  Chain::Begin();
  Frame frame;
  frame.SetVoxels();
  Chain::ShiftLayer(frame, 0);
  Chain::Show();
  ForgetWrites();

  Chain::Darken();

  EXPECT_EQ(Latched(), (std::vector<Bytes>{{0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                                            0x00, 0x00, 0x00}}));
}

/*
 * Tests that Darken() after a shown layer only pulses RCLK, at once: a
 * brightness of a few microseconds is the time between two latches, which a
 * shift between them would lengthen.
 */
TEST_F(ShiftRegisterChainTest, DarkensByALatchAlone) {
  Chain::Begin();
  Frame frame;
  frame.SetVoxels();
  Chain::ShiftLayer(frame, 0);
  Chain::Show();
  ForgetWrites();

  Chain::Darken();

  EXPECT_EQ(mock_pins.writes.size(), size_t{2});
  EXPECT_EQ(mock_pins.writes.front().pin, kStoragePin);
  EXPECT_EQ(mock_pins.writes.back().pin, kStoragePin);
}

#if LEDCUBE_USE_SPI

// Tests the build with LEDCUBE_USE_SPI, whose Begin() starts the SPI as well.
TEST_F(ShiftRegisterChainTest, MakesTheSpiTheMasterOfItsBusOnBegin) {
  Chain::Begin();

  EXPECT_EQ(SPCR, 0x50u);
}

/*
 * Tests the bytes the SPI sends for a layer shown.
 * - Sets rows 0 and 7 of layer 5, and forgets what Begin() sent.
 * - Shifts layer 5 in and shows it.
 * - Sent: the byte of the layers with bit 5, the 8 rows, then 9 zeros, which
 *   Show() shifts in for Darken().
 */
TEST_F(ShiftRegisterChainTest, SendsTheLayerThenTheZerosToDarkenOverTheBus) {
  Chain::Begin();
  Frame frame;
  frame.SetVoxelsXFast(0, 5, 0x03);
  frame.SetVoxelsXFast(7, 5, 0x80);
  mock_spi.sent.clear();

  Chain::ShiftLayer(frame, 5);
  Chain::Show();

  EXPECT_EQ(mock_spi.sent,
            (std::vector<uint8_t>{0x20, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00,
                                  0x00, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00,
                                  0x00, 0x00, 0x00, 0x00}));
}

#else

// Tests the build without LEDCUBE_USE_SPI, which bit-bangs the pins: the SPI
// stays off and sends nothing.
TEST_F(ShiftRegisterChainTest, LeavesTheBusAlone) {
  Chain::Begin();
  Frame const frame{};

  Chain::ShiftLayer(frame, 0);
  Chain::Show();

  EXPECT_EQ(SPCR, 0x00u);
  EXPECT_TRUE(mock_spi.sent.empty());
}

#endif

}  // namespace
}  // namespace ledcube::internal
