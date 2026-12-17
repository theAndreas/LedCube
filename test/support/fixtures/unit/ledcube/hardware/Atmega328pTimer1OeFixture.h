// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/hardware/Atmega328pTimer1OeTest.cpp
// share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_HARDWARE_ATMEGA328PTIMER1OEFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_HARDWARE_ATMEGA328PTIMER1OEFIXTURE_H_

#include <Utl.h>
#include <avr/io.h>
#include <gtest/gtest.h>
#include <stddef.h>
#include <stdint.h>
#include <utl/status.h>

#include <vector>

#include "Arduino.h"
#include "ledcube/Frame.h"
#include "ledcube/LedCube.h"
#include "ledcube/hardware/Atmega328pTimer1Oe.h"
#include "sim/Hc595Chain.h"

namespace ledcube {

// Every member, not only those a test calls: gcov counts a member of a
// template only where it is instantiated (roadmap.md T-12).
template class Atmega328pTimer1Oe<9>;
template class LedCube<11, 13, 10, Atmega328pTimer1Oe<9>>;

constexpr uint8_t kDataPin{11};
constexpr uint8_t kClockPin{13};
constexpr uint8_t kStoragePin{10};
constexpr uint8_t kOutputEnablePin{9};

using OeCube = LedCube<kDataPin, kClockPin, kStoragePin,
                       Atmega328pTimer1Oe<kOutputEnablePin>>;
using Chain = sim::Hc595Chain<kDataPin, kClockPin, kStoragePin>;
using sim::Bytes;
using Timer = Atmega328pTimer1Oe<kOutputEnablePin>;

// What the chain shows dark.
inline Bytes Dark() {
  return {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
}

// Layer 1 of a frame with every voxel lit, which follows on StartLitAt().
inline Bytes SecondLayer() {
  return {0x02, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};
}

// A latch of the chain: what it took over, and the level of /OE then.
struct Latch {
  Bytes shown;
  uint8_t output_enable;

  friend bool operator==(Latch const& a, Latch const& b) {
    return (a.shown == b.shown) && (a.output_enable == b.output_enable);
  }
};

class Atmega328pTimer1OeTest : public ::testing::Test {
 protected:
  void TearDown() override {
    mock_pins = MockPins{};
    ResetMockSpi();
    Atmega328pTimer1Oe<kOutputEnablePin>::SetBrightness(
        Atmega328pTimer1Oe<kOutputEnablePin>::kMaxBrightness);
    Atmega328pTimer1Oe<kOutputEnablePin>::SetLayerWaiting(false);
    TCCR1A = 0u;
    TCCR1B = 0u;
    TIMSK1 = 0u;
    TIFR1 = 0u;
    OCR1A = 0u;
    OCR1B = 0u;
    TCNT1 = 0u;
    SREG = 0u;
  }

  // Starts the cube at `level`, which it does not refuse, with every voxel of
  // its frame lit, up to its first layer.
  static void StartLitAt(OeCube& cube, uint8_t level) {
    cube.Begin();
    Atmega328pTimer1Oe<kOutputEnablePin>::Begin();
    ASSERT_EQ(cube.Start(), utl::Status::Ok());
    ASSERT_EQ(cube.SetBrightness(level), utl::Status::Ok());
    ASSERT_EQ(cube.Draw([](Frame& frame) { frame.SetVoxels(); }),
              utl::Status::Ok());
    ASSERT_EQ(cube.SetNextFrameReady(), utl::Status::Ok());
    for (uint8_t i{0}; i < 9; ++i) {
      cube.Update();
      cube.Light();
    }
  }

  // Each latch since the start, in order.
  static std::vector<Latch> Latches() {
    std::vector<Latch> latches;
    Chain chain;
    uint8_t output_enable{HIGH};
    for (PinWrite const& write : mock_pins.writes) {
      if (write.pin == kOutputEnablePin) {
        output_enable = write.level;
      }
      chain.Apply(write);
      for (Bytes const& shown : chain.TakeLatched()) {
        latches.push_back(Latch{shown, output_enable});
      }
    }
    return latches;
  }

  // The latches from the one at `first` on.
  static std::vector<Latch> LatchesFrom(size_t first) {
    std::vector<Latch> const all{Latches()};
    // Parentheses: braces would take the two iterators as elements (T-3).
    return std::vector<Latch>(all.begin() + static_cast<ptrdiff_t>(first),
                              all.end());
  }

  // What the chain holds, and /OE, while the cube waits for the last time.
  static Latch AtTheLastDelay() {
    size_t const writes{mock_pins.delays.back().writes_before};
    Chain chain;
    uint8_t output_enable{HIGH};
    for (size_t i{0}; i < writes; ++i) {
      PinWrite const& write{mock_pins.writes[i]};
      if (write.pin == kOutputEnablePin) {
        output_enable = write.level;
      }
      chain.Apply(write);
    }
    return Latch{chain.latched().back(), output_enable};
  }
};

// The time of a pulse, 3 cycles of the CPU a loop, of the 20000 of a layer.
struct PulseCase {
  uint8_t level;
  uint8_t loops;
};

class Atmega328pTimer1OePulseTest
    : public Atmega328pTimer1OeTest,
      public ::testing::WithParamInterface<PulseCase> {};

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_HARDWARE_ATMEGA328PTIMER1OEFIXTURE_H_
