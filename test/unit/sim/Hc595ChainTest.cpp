// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "sim/Hc595Chain.h"

#include <gtest/gtest.h>

#include <vector>

#include "Arduino.h"
#include "test/support/fixtures/unit/sim/Hc595ChainFixture.h"

namespace ledcube::sim {
namespace {

/*!
 * Test that two bits shifted in, a 1 and then a 0, are taken at the rising
 * edge of the clock alone, so that the data level counts only there.
 *
 * - Data high, a pulse of the clock: a 1 shifted in.
 * - Data low, a rising edge: a 0 shifted in, the 1 moved up to bit 1.
 * - The latch shows 0x02 in the register nearest SER, the last byte.
 */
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

/*!
 * Test that the storage pin written high twice and then low, which is one
 * rising edge, latches once.
 */
TEST(Hc595ChainTest, LatchesOnARisingEdgeOfTheStoragePinOnly) {
  Chain chain;

  chain.Apply(PinWrite{kStoragePin, HIGH, OUTPUT});
  chain.Apply(PinWrite{kStoragePin, HIGH, OUTPUT});
  chain.Apply(PinWrite{kStoragePin, LOW, OUTPUT});

  EXPECT_EQ(chain.latched(), (std::vector<Bytes>{{0x00, 0x00, 0x00, 0x00, 0x00,
                                                  0x00, 0x00, 0x00, 0x00}}));
}

/*!
 * Test that a rising edge of the clock on a pin that is an input, which
 * switches a pull-up on the AVR, shifts in nothing.
 */
TEST(Hc595ChainTest, IgnoresAWriteToAPinThatIsNoOutput) {
  Chain chain;

  chain.Apply(PinWrite{kDataPin, HIGH, OUTPUT});
  chain.Apply(PinWrite{kClockPin, HIGH, INPUT});
  chain.Apply(PinWrite{kStoragePin, HIGH, OUTPUT});

  EXPECT_EQ(chain.latched(), (std::vector<Bytes>{{0x00, 0x00, 0x00, 0x00, 0x00,
                                                  0x00, 0x00, 0x00, 0x00}}));
}

/*!
 * Test that nine bits of 1, one more than a register holds, push the first
 * into bit 0 of the register beyond.
 */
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

/*!
 * Test that three bits of 1 latched, then one more shifted in and latched
 * again, show four in the second latch, as a latch empties no shift register.
 */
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

/*!
 * Test that TakeLatched() twice after one latch hands the latch over to the
 * first alone: the second finds none.
 */
TEST(Hc595ChainTest, HandsOverWhatItLatchedOnce) {
  Chain chain{{PinWrite{kStoragePin, HIGH, OUTPUT}}};

  std::vector<Bytes> const first{chain.TakeLatched()};
  std::vector<Bytes> const second{chain.TakeLatched()};

  EXPECT_EQ(first, (std::vector<Bytes>{{0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                                        0x00, 0x00, 0x00}}));
  EXPECT_EQ(second, (std::vector<Bytes>{}));
}

/*!
 * Test that of 73 bits, a 1 and then 72 zeros, the 1 is handed on out of the
 * farthest register, which QH' leaves open on the board, and gone.
 */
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
