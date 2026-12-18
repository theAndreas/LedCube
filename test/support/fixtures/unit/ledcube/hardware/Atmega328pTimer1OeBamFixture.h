// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/hardware/Atmega328pTimer1OeBamTest.cpp
// share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_HARDWARE_ATMEGA328PTIMER1OEBAMFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_HARDWARE_ATMEGA328PTIMER1OEBAMFIXTURE_H_

#include <avr/io.h>
#include <gtest/gtest.h>
#include <stddef.h>
#include <stdint.h>

#include <algorithm>
#include <cstddef>
#include <vector>

#include "Arduino.h"
// For LEDCUBE_USE_SPI.
#include "ledcube/config.h"  // IWYU pragma: keep
#include "ledcube/hardware/Atmega328pTimer1Bam.h"
#include "ledcube/hardware/Atmega328pTimer1OeBam.h"
#include "ledcube/hardware/ShiftRegisterChain.h"
#include "ledcube/hardware/brightness.h"
#include "ledcube/hardware/layer_clock.h"
#include "ledcube/picture/Pen.h"
#include "ledcube/picture/Picture.h"
#include "sim/Hc595Chain.h"

namespace ledcube {

namespace oe_bam_test {

/*
 * A level at which planes 0 and 1 are pulses, and planes 3 and 2 lit from one
 * interrupt to the next: the zeros after a plane and the shift of the next take
 * longer bit-banged than by the SPI.
 */
constexpr uint8_t kTwoPulsesLevel{LEDCUBE_USE_SPI ? 100u : 140u};

// A level of the fine ones and the same of Atmega328pTimer1Bam's.
struct SameLevel {
  uint8_t fine;
  uint8_t coarse;
};

// The table of the levels it takes, every one from 1 to the full.
inline std::vector<uint8_t> EveryLevel() {
  std::vector<uint8_t> levels{};
  for (uint16_t level{1u}; level <= kMaxFineBrightness; level++) {
    levels.push_back(static_cast<uint8_t>(level));
  }
  return levels;
}

}  // namespace oe_bam_test

class Atmega328pTimer1OeBamTest : public ::testing::Test {
 protected:
  using Timer = Atmega328pTimer1OeBam<9>;
  using Chain = internal::ShiftRegisterChain<11, 13, 10>;

  // The layer the tests show, and its byte in the chain.
  static constexpr uint8_t kLayer{2u};
  static constexpr uint8_t kLayerByte{0x04u};

  // One interrupt of compare match B, as LightPlane() ran it.
  struct Interrupt {
    uint16_t at;           // The count of its match
    uint32_t pulse;        // The cycles of the pulse it waited for; 0 for none
    bool holds_copy;       // What LightPlane() returned
    bool shifted_a_plane;  // Whether a plane waits after it
  };

  void SetUp() override { Chain::Begin(); }

  void TearDown() override {
    mock_pins = MockPins{};
    ResetMockSpi();
    TCCR1A = 0u;
    TCCR1B = 0u;
    OCR1A = 0u;
    OCR1B = 0u;
    TCNT1 = 0u;
    TIFR1 = 0u;
    SREG = 0u;
    Timer::SetBrightness(Timer::kMaxBrightness);
    Timer::SetLayerWaiting(false);
    Atmega328pTimer1Bam::SetBrightness(Atmega328pTimer1Bam::kMaxBrightness);
    Atmega328pTimer1Bam::SetLayerWaiting(false);
    TIMSK1 = 0u;
  }

  // What the chain latched so far, in order.
  static std::vector<sim::Bytes> Latched() {
    return sim::Hc595Chain<11, 13, 10>{mock_pins.writes}.latched();
  }

  // What the chain latched from the latch `before` on, in order.
  static std::vector<sim::Bytes> LatchedFrom(size_t before) {
    std::vector<sim::Bytes> const latched{Latched()};
    return std::vector<sim::Bytes>(
        latched.begin() + static_cast<std::ptrdiff_t>(before), latched.end());
  }

  // What the chain latches of layer kLayer with `row` at y 0 and the rest
  // dark.
  static sim::Bytes LayerWithRow0(uint8_t row) {
    sim::Bytes bytes(kShiftRegisters, 0u);
    bytes[0] = kLayerByte;
    bytes[1] = row;
    return bytes;
  }

  // What the chain latches to darken the cube.
  static sim::Bytes Dark() { return sim::Bytes(kShiftRegisters, 0u); }

  // A picture whose row at y 0 of layer kLayer holds `levels`, from x 0 on,
  // and the rest dark.
  static Picture RowAt(std::vector<uint8_t> const& levels) {
    Picture picture{};
    uint8_t x{0u};
    for (uint8_t const level : levels) {
      picture.SetVoxel(x, 0u, kLayer, Pen{level});
      x++;
    }
    return picture;
  }

  /*
   * Runs layer kLayer of `picture` through `Bam`'s ShowPlanes() and
   * LightPlane(), as LedCube's interrupts do; returns each interrupt of
   * compare match B.
   */
  template <typename Bam>
  static std::vector<Interrupt> RunLayer(Picture const& picture) {
    std::vector<Interrupt> interrupts{};
    Bam::template ShowPlanes<Chain>(picture, kLayer);
    while (Bam::LayerWaiting()) {
      uint16_t const at{OCR1B};
      size_t const delays{mock_pins.delays.size()};
      bool const holds_copy{Bam::template LightPlane<Chain>(picture, kLayer)};
      uint32_t pulse{0u};
      if (mock_pins.delays.size() > delays) {
        PinDelay const& delay{mock_pins.delays.back()};
        pulse = static_cast<uint32_t>(delay.loops) * delay.cycles_per_loop;
      }
      interrupts.push_back(
          Interrupt{at, pulse, holds_copy, Bam::LayerWaiting()});
    }
    return interrupts;
  }

  // The count of each interrupt's match in `interrupts`.
  static std::vector<uint16_t> Matches(
      std::vector<Interrupt> const& interrupts) {
    std::vector<uint16_t> matches{};
    matches.reserve(interrupts.size());
    for (Interrupt const& interrupt : interrupts) {
      matches.push_back(interrupt.at);
    }
    return matches;
  }

  // Whether each interrupt of `interrupts` waited for a pulse.
  static std::vector<bool> Pulses(std::vector<Interrupt> const& interrupts) {
    std::vector<bool> pulses{};
    pulses.reserve(interrupts.size());
    for (Interrupt const& interrupt : interrupts) {
      pulses.push_back(interrupt.pulse != 0u);
    }
    return pulses;
  }

  // The cycles of each pulse in `interrupts`, of those that waited for one.
  static std::vector<uint32_t> PulseCycles(
      std::vector<Interrupt> const& interrupts) {
    std::vector<uint32_t> cycles{};
    for (Interrupt const& interrupt : interrupts) {
      if (interrupt.pulse != 0u) {
        cycles.push_back(interrupt.pulse);
      }
    }
    return cycles;
  }

  // What each interrupt of `interrupts` returned.
  static std::vector<bool> Copies(std::vector<Interrupt> const& interrupts) {
    std::vector<bool> copies{};
    copies.reserve(interrupts.size());
    for (Interrupt const& interrupt : interrupts) {
      copies.push_back(interrupt.holds_copy);
    }
    return copies;
  }

  /*
   * The cycles each interrupt of `interrupts` has, of 8 a count, from its match
   * to the next, or to compare match A after the last, less what it takes:
   * its own cycles, as the timer's constants have them, with the entry of an
   * interrupt, 100, and Timer0's, 80. Below 0 where it runs into the next.
   */
  static std::vector<int32_t> Spare(std::vector<Interrupt> const& interrupts) {
    std::vector<int32_t> spare{};
    for (size_t i{0u}; i < interrupts.size(); i++) {
      Interrupt const& interrupt{interrupts[i]};
      bool const last{(i + 1u) == interrupts.size()};
      uint16_t const next{last ? internal::kTop : interrupts[i + 1u].at};
      int32_t const counts{static_cast<int32_t>(next) - interrupt.at};
      spare.push_back((counts * 8) - Takes(interrupt));
    }
    return spare;
  }

  // The least of Spare(`interrupts`).
  static int32_t LeastSpare(std::vector<Interrupt> const& interrupts) {
    std::vector<int32_t> const spare{Spare(interrupts)};
    return *std::min_element(spare.begin(), spare.end());
  }

 private:
  // The cycles `interrupt` takes, by the constants of the timers.
  static int32_t Takes(Interrupt const& interrupt) {
    int32_t own{0};
    if (interrupt.pulse != 0u) {
      own = static_cast<int32_t>(Timer::kPulseCycles + interrupt.pulse);
    } else if (interrupt.shifted_a_plane) {
      own = Atmega328pTimer1Bam::kPlaneCycles;
    } else {
      own = Atmega328pTimer1Bam::kZerosCycles;
    }
    if (interrupt.holds_copy) {
      own += Atmega328pTimer1Bam::kCopyCycles;
    }
    return own + 100 + 80;
  }
};

// The levels it takes, every one above 0.
class Atmega328pTimer1OeBamLevelTest
    : public Atmega328pTimer1OeBamTest,
      public ::testing::WithParamInterface<uint8_t> {};

// The levels at which it shows a layer as Atmega328pTimer1Bam does.
class Atmega328pTimer1OeBamSameLevelTest
    : public Atmega328pTimer1OeBamTest,
      public ::testing::WithParamInterface<oe_bam_test::SameLevel> {};

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_HARDWARE_ATMEGA328PTIMER1OEBAMFIXTURE_H_
