// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include <gtest/gtest.h>
#include <stddef.h>
#include <stdint.h>

#include <vector>

#include "Arduino.h"
#include "avr/io.h"
#include "ledcube/Frame.h"
#include "ledcube/config.h"
#include "test/support/chain.h"
#include "test/support/fixtures/unit/ledcube/hardware/ShiftRegisterChainFixture.h"

namespace ledcube::internal {
namespace {

/*!
 * Test that Begin() makes the three pins of the chain outputs: as inputs, a
 * write would only switch their pull-ups.
 */
TEST_F(ShiftRegisterChainTest, MakesItsPinsOutputsOnBegin) {
  Chain::Begin();

  EXPECT_EQ(mock_pins.modes[kDataPin], OUTPUT);
  EXPECT_EQ(mock_pins.modes[kClockPin], OUTPUT);
  EXPECT_EQ(mock_pins.modes[kStoragePin], OUTPUT);
}

/*!
 * Test that the chain takes its three pins, which no other part, as OE, may
 * take.
 */
TEST_F(ShiftRegisterChainTest, TakesThePinsItIsGiven) {
  EXPECT_TRUE(Chain::TakesPin(kDataPin));
  EXPECT_TRUE(Chain::TakesPin(kClockPin));
  EXPECT_TRUE(Chain::TakesPin(kStoragePin));
}

/*!
 * Test that the chain leaves pin 9, which the example of OeTimer
 * takes for OE.
 */
TEST_F(ShiftRegisterChainTest, LeavesAnyOtherPin) {
  EXPECT_FALSE(Chain::TakesPin(9u));
}

/*!
 * Test that MISO is taken in the build with the SPI and left in the one
 * without: the SPI makes it an input, so that a write to it would only switch
 * its pull-up.
 */
TEST_F(ShiftRegisterChainTest, TakesMisoOnlyWithTheSpi) {
  EXPECT_EQ(Chain::TakesPin(MISO), LEDCUBE_USE_SPI == 1);
}

/*!
 * Test that Begin() latches zeros in all nine registers, once, so that the cube
 * is dark whatever they held at power-on.
 */
TEST_F(ShiftRegisterChainTest, ClearsEveryRegisterOnBegin) {
  Chain::Begin();

  EXPECT_EQ(Latched(), (std::vector<Bytes>{{0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                                            0x00, 0x00, 0x00}}));
}

/*!
 * Test that Clear() darkens a layer with every voxel lit that was shown.
 *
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

/*!
 * Test that a lit layer shifted in without Show() is not latched: the outputs
 * keep what they latched before.
 */
TEST_F(ShiftRegisterChainTest, ShowsNothingWhileItShiftsALayer) {
  Chain::Begin();
  Frame frame;
  frame.SetVoxels();
  ForgetWrites();

  Chain::ShiftLayer(frame, 0);

  EXPECT_TRUE(Latched().empty());
}

/*!
 * Test that layer 5, with voxels at both ends of its rows, beside a lit row of
 * layer 4, is shown by its bit, then its rows.
 *
 * - Sets rows 0 and 7 of layer 5, and row 3 of layer 4, which must not show.
 * - Shifts layer 5 in and shows it.
 * - One latch: the byte of the layers with bit 5, then the rows 0 to 7.
 */
TEST_F(ShiftRegisterChainTest, ShowsTheBitOfTheLayerThenItsRows) {
  Chain::Begin();
  Frame frame;
  frame.SetVoxelsX(0, 5, 0x03);
  frame.SetVoxelsX(7, 5, 0x80);
  frame.SetVoxelsX(3, 4, 0xFF);
  ForgetWrites();
  Chain::ShiftLayer(frame, 5);

  Chain::Show();

  EXPECT_EQ(Latched(), (std::vector<Bytes>{{0x20, 0x03, 0x00, 0x00, 0x00, 0x00,
                                            0x00, 0x00, 0x80}}));
}

/*!
 * Test that Darken() after a lit layer was shown latches zeros. The layer shown
 * before would light the next layer's rows for as long as its transistor takes
 * to switch off, as both latch on the same edge; and a brightness below the
 * full darkens the layer before its time is over.
 *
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

/*!
 * Test that Darken() after a shown layer only pulses RCLK, at once: a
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

/*!
 * Test that in the build with LEDCUBE_USE_SPI, Begin() starts the SPI as well.
 */
TEST_F(ShiftRegisterChainTest, MakesTheSpiTheMasterOfItsBusOnBegin) {
  Chain::Begin();

  EXPECT_EQ(SPCR, 0x50u);
}

/*!
 * Test that the SPI sends the bytes of a layer shown, then the zeros for
 * Darken().
 *
 * - Sets rows 0 and 7 of layer 5, and forgets what Begin() sent.
 * - Shifts layer 5 in and shows it.
 * - Sent: the byte of the layers with bit 5, the 8 rows, then 9 zeros, which
 *   Show() shifts in for Darken().
 */
TEST_F(ShiftRegisterChainTest, SendsTheLayerThenTheZerosToDarkenOverTheBus) {
  Chain::Begin();
  Frame frame;
  frame.SetVoxelsX(0, 5, 0x03);
  frame.SetVoxelsX(7, 5, 0x80);
  mock_spi.sent.clear();

  Chain::ShiftLayer(frame, 5);
  Chain::Show();

  EXPECT_EQ(mock_spi.sent,
            (std::vector<uint8_t>{0x20, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00,
                                  0x00, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00,
                                  0x00, 0x00, 0x00, 0x00}));
}

#else

/*!
 * Test that the build without LEDCUBE_USE_SPI, which bit-bangs the pins, leaves
 * the SPI off and sends nothing over it.
 */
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
