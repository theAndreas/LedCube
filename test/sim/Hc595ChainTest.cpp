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

TEST(Hc595ChainTest, ShiftsInTheDataLevelOnARisingEdgeOfTheClock) {
  Chain chain;

  chain.Apply(PinWrite{kDataPin, HIGH, OUTPUT});
  chain.Apply(PinWrite{kClockPin, HIGH, OUTPUT});
  chain.Apply(PinWrite{kClockPin, LOW, OUTPUT});
  chain.Apply(PinWrite{kDataPin, LOW, OUTPUT});
  chain.Apply(PinWrite{kClockPin, HIGH, OUTPUT});
  chain.Apply(PinWrite{kStoragePin, HIGH, OUTPUT});

  EXPECT_EQ(chain.latched(), (std::vector<Bytes>{{0x02}}));
}

TEST(Hc595ChainTest, LatchesOnARisingEdgeOfTheStoragePinOnly) {
  Chain chain;

  chain.Apply(PinWrite{kStoragePin, HIGH, OUTPUT});
  chain.Apply(PinWrite{kStoragePin, HIGH, OUTPUT});
  chain.Apply(PinWrite{kStoragePin, LOW, OUTPUT});

  EXPECT_EQ(chain.latched(), (std::vector<Bytes>{{}}));
}

TEST(Hc595ChainTest, IgnoresAWriteToAPinThatIsNoOutput) {
  Chain chain;

  chain.Apply(PinWrite{kDataPin, HIGH, OUTPUT});
  chain.Apply(PinWrite{kClockPin, HIGH, INPUT});
  chain.Apply(PinWrite{kStoragePin, HIGH, OUTPUT});

  EXPECT_EQ(chain.latched(), (std::vector<Bytes>{{}}));
}

TEST(Hc595ChainTest, StartsAByteAfterEightBits) {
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

  EXPECT_EQ(chain.latched(), (std::vector<Bytes>{{0xFF, 0x01}}));
}

TEST(Hc595ChainTest, StartsAByteAfterALatch) {
  Chain const chain{
      {PinWrite{kDataPin, HIGH, OUTPUT}, PinWrite{kClockPin, HIGH, OUTPUT},
       PinWrite{kClockPin, LOW, OUTPUT}, PinWrite{kClockPin, HIGH, OUTPUT},
       PinWrite{kClockPin, LOW, OUTPUT}, PinWrite{kClockPin, HIGH, OUTPUT},
       PinWrite{kClockPin, LOW, OUTPUT}, PinWrite{kStoragePin, HIGH, OUTPUT},
       PinWrite{kStoragePin, LOW, OUTPUT}, PinWrite{kClockPin, HIGH, OUTPUT},
       PinWrite{kStoragePin, HIGH, OUTPUT}}};

  EXPECT_EQ(chain.latched(), (std::vector<Bytes>{{0x07}, {0x01}}));
}

TEST(Hc595ChainTest, HandsOverWhatItLatchedOnce) {
  Chain chain{{PinWrite{kStoragePin, HIGH, OUTPUT}}};

  std::vector<Bytes> const first{chain.TakeLatched()};
  std::vector<Bytes> const second{chain.TakeLatched()};

  EXPECT_EQ(first, (std::vector<Bytes>{{}}));
  EXPECT_EQ(second, (std::vector<Bytes>{}));
}

}  // namespace
}  // namespace ledcube::sim
