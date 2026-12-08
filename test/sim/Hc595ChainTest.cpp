// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "sim/Hc595Chain.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include <vector>

#include "Arduino.h"

namespace ledcube::sim {
namespace {

constexpr uint8_t kDataPin{11};
constexpr uint8_t kClockPin{13};
constexpr uint8_t kStoragePin{10};

using Chain = Hc595Chain<kDataPin, kClockPin, kStoragePin>;

// A rising and a falling edge of the clock: one bit shifted in.
void ClockPulse(Chain& chain) {
  chain.Apply(PinWrite{kClockPin, HIGH, OUTPUT});
  chain.Apply(PinWrite{kClockPin, LOW, OUTPUT});
}

void ClockPulses(Chain& chain, uint8_t count) {
  for (uint8_t i{0}; i < count; ++i) {
    ClockPulse(chain);
  }
}

TEST(Hc595ChainTest, ShiftsInTheDataLevelOnARisingEdgeOfTheClock) {
  Chain chain;

  chain.Apply(PinWrite{kDataPin, HIGH, OUTPUT});
  chain.Apply(PinWrite{kClockPin, HIGH, OUTPUT});
  chain.Apply(PinWrite{kClockPin, LOW, OUTPUT});
  chain.Apply(PinWrite{kDataPin, LOW, OUTPUT});
  chain.Apply(PinWrite{kClockPin, HIGH, OUTPUT});
  chain.Apply(PinWrite{kStoragePin, HIGH, OUTPUT});

  EXPECT_EQ(chain.latched(), (std::vector<Bytes>{{0x00, 0x00, 0x00, 0x00, 0x00,
                                                  0x00, 0x00, 0x00, 0x02}}));
}

TEST(Hc595ChainTest, LatchesOnARisingEdgeOfTheStoragePinOnly) {
  Chain chain;

  chain.Apply(PinWrite{kStoragePin, HIGH, OUTPUT});
  chain.Apply(PinWrite{kStoragePin, HIGH, OUTPUT});
  chain.Apply(PinWrite{kStoragePin, LOW, OUTPUT});

  EXPECT_EQ(chain.latched(), (std::vector<Bytes>{{0x00, 0x00, 0x00, 0x00, 0x00,
                                                  0x00, 0x00, 0x00, 0x00}}));
}

TEST(Hc595ChainTest, IgnoresAWriteToAPinThatIsNoOutput) {
  Chain chain;

  chain.Apply(PinWrite{kDataPin, HIGH, OUTPUT});
  chain.Apply(PinWrite{kClockPin, HIGH, INPUT});
  chain.Apply(PinWrite{kStoragePin, HIGH, OUTPUT});

  EXPECT_EQ(chain.latched(), (std::vector<Bytes>{{0x00, 0x00, 0x00, 0x00, 0x00,
                                                  0x00, 0x00, 0x00, 0x00}}));
}

TEST(Hc595ChainTest, HandsTheTopBitOnToTheNextRegister) {
  Chain const chain{
      {PinWrite{kDataPin, HIGH, OUTPUT}, PinWrite{kClockPin, HIGH, OUTPUT},
       PinWrite{kClockPin, LOW, OUTPUT}, PinWrite{kClockPin, HIGH, OUTPUT},
       PinWrite{kClockPin, LOW, OUTPUT}, PinWrite{kClockPin, HIGH, OUTPUT},
       PinWrite{kClockPin, LOW, OUTPUT}, PinWrite{kClockPin, HIGH, OUTPUT},
       PinWrite{kClockPin, LOW, OUTPUT}, PinWrite{kClockPin, HIGH, OUTPUT},
       PinWrite{kClockPin, LOW, OUTPUT}, PinWrite{kClockPin, HIGH, OUTPUT},
       PinWrite{kClockPin, LOW, OUTPUT}, PinWrite{kClockPin, HIGH, OUTPUT},
       PinWrite{kClockPin, LOW, OUTPUT}, PinWrite{kClockPin, HIGH, OUTPUT},
       PinWrite{kClockPin, LOW, OUTPUT}, PinWrite{kClockPin, HIGH, OUTPUT},
       PinWrite{kStoragePin, HIGH, OUTPUT}}};

  EXPECT_EQ(chain.latched(), (std::vector<Bytes>{{0x00, 0x00, 0x00, 0x00, 0x00,
                                                  0x00, 0x00, 0x01, 0xFF}}));
}

TEST(Hc595ChainTest, KeepsWhatItShiftedInAcrossALatch) {
  Chain const chain{
      {PinWrite{kDataPin, HIGH, OUTPUT}, PinWrite{kClockPin, HIGH, OUTPUT},
       PinWrite{kClockPin, LOW, OUTPUT}, PinWrite{kClockPin, HIGH, OUTPUT},
       PinWrite{kClockPin, LOW, OUTPUT}, PinWrite{kClockPin, HIGH, OUTPUT},
       PinWrite{kClockPin, LOW, OUTPUT}, PinWrite{kStoragePin, HIGH, OUTPUT},
       PinWrite{kStoragePin, LOW, OUTPUT}, PinWrite{kClockPin, HIGH, OUTPUT},
       PinWrite{kStoragePin, HIGH, OUTPUT}}};

  EXPECT_EQ(chain.latched(),
            (std::vector<Bytes>{
                {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x07},
                {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0F}}));
}

TEST(Hc595ChainTest, HandsOverWhatItLatchedOnce) {
  Chain chain{{PinWrite{kStoragePin, HIGH, OUTPUT}}};

  std::vector<Bytes> const first{chain.TakeLatched()};
  std::vector<Bytes> const second{chain.TakeLatched()};

  EXPECT_EQ(first, (std::vector<Bytes>{{0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                                        0x00, 0x00, 0x00}}));
  EXPECT_EQ(second, (std::vector<Bytes>{}));
}

// Seventy-three bits: the first, a 1, is handed on out of the farthest
// register, which QH' leaves open on the board, and gone.
TEST(Hc595ChainTest, DropsTheTopBitOfTheFarthestRegister) {
  Chain chain;
  chain.Apply(PinWrite{kDataPin, HIGH, OUTPUT});
  ClockPulse(chain);
  chain.Apply(PinWrite{kDataPin, LOW, OUTPUT});
  ClockPulses(chain, 72u);

  chain.Apply(PinWrite{kStoragePin, HIGH, OUTPUT});

  EXPECT_EQ(chain.latched(), (std::vector<Bytes>{{0x00, 0x00, 0x00, 0x00, 0x00,
                                                  0x00, 0x00, 0x00, 0x00}}));
}

}  // namespace
}  // namespace ledcube::sim
