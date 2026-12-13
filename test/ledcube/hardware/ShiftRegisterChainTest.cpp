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
#include "sim/Hc595Chain.h"

namespace ledcube::internal {

// Every member, not only those a test calls: gcov counts a member of a
// template only where it is instantiated (roadmap.md T-12).
template class ShiftRegisterChain<11, 13, 10>;

namespace {

constexpr uint8_t kDataPin{11};
constexpr uint8_t kClockPin{13};
constexpr uint8_t kStoragePin{10};

using Chain = ShiftRegisterChain<kDataPin, kClockPin, kStoragePin>;
using sim::Bytes;

class ShiftRegisterChainTest : public ::testing::Test {
 protected:
  void TearDown() override {
    mock_pins = MockPins{};
    ResetMockSpi();
  }

  // What the shift registers took over since the last ForgetWrites().
  static std::vector<Bytes> Latched() {
    return sim::Hc595Chain<kDataPin, kClockPin, kStoragePin>{mock_pins.writes}
        .latched();
  }

  static void ForgetWrites() { mock_pins.writes.clear(); }
};

TEST_F(ShiftRegisterChainTest, MakesItsPinsOutputsOnBegin) {
  Chain::Begin();

  EXPECT_EQ(mock_pins.modes[kDataPin], OUTPUT);
  EXPECT_EQ(mock_pins.modes[kClockPin], OUTPUT);
  EXPECT_EQ(mock_pins.modes[kStoragePin], OUTPUT);
}

TEST_F(ShiftRegisterChainTest, TakesThePinsItIsGiven) {
  EXPECT_TRUE(Chain::TakesPin(kDataPin));
  EXPECT_TRUE(Chain::TakesPin(kClockPin));
  EXPECT_TRUE(Chain::TakesPin(kStoragePin));
}

TEST_F(ShiftRegisterChainTest, LeavesAnyOtherPin) {
  EXPECT_FALSE(Chain::TakesPin(9u));
}

TEST_F(ShiftRegisterChainTest, TakesMisoOnlyWithTheSpi) {
  EXPECT_EQ(Chain::TakesPin(MISO), LEDCUBE_USE_SPI == 1);
}

TEST_F(ShiftRegisterChainTest, ClearsEveryRegisterOnBegin) {
  Chain::Begin();

  EXPECT_EQ(Latched(), (std::vector<Bytes>{{0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                                            0x00, 0x00, 0x00}}));
}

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

TEST_F(ShiftRegisterChainTest, ShowsNothingWhileItShiftsALayer) {
  Chain::Begin();
  Frame frame;
  frame.SetVoxels();
  ForgetWrites();

  Chain::ShiftLayer(frame, 0);

  EXPECT_TRUE(Latched().empty());
}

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

// The layer shown before would light the next layer's rows for as long as its
// transistor takes to switch off, as both latch on the same edge; and a
// brightness below the full darkens the layer before its time is over.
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

// At once: a brightness of a few microseconds is the time between two
// latches, which a shift between them would lengthen.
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

TEST_F(ShiftRegisterChainTest, MakesTheSpiTheMasterOfItsBusOnBegin) {
  Chain::Begin();

  EXPECT_EQ(SPCR, 0x50u);
}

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
