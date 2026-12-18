// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/hardware/Atmega328pTimer1BamTest.cpp
// share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_HARDWARE_ATMEGA328PTIMER1BAMFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_HARDWARE_ATMEGA328PTIMER1BAMFIXTURE_H_

#include <avr/io.h>
#include <gtest/gtest.h>
#include <stddef.h>
#include <stdint.h>

#include <cstddef>
#include <vector>

#include "Arduino.h"
// For LEDCUBE_USE_SPI.
#include "ledcube/config.h"  // IWYU pragma: keep
#include "ledcube/hardware/Atmega328pTimer1Bam.h"
#include "ledcube/hardware/ShiftRegisterChain.h"
#include "ledcube/hardware/layer_clock.h"
#include "ledcube/picture/Pen.h"
#include "ledcube/picture/Picture.h"
#include "sim/Hc595Chain.h"

namespace ledcube {

namespace bam_test {

// The least level it takes above 0: bit-banged the zeros after plane 0 take
// longer than by the SPI.
constexpr uint8_t kLeastLevel{LEDCUBE_USE_SPI ? 10u : 13u};

}  // namespace bam_test

class Atmega328pTimer1BamTest : public ::testing::Test {
 protected:
  using Timer = Atmega328pTimer1Bam;
  using Chain = internal::ShiftRegisterChain<11, 13, 10>;

  // The layer the tests show, and its byte in the chain.
  static constexpr uint8_t kLayer{2u};
  static constexpr uint8_t kLayerByte{0x04u};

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

  /*
   * Shows the planes of layer kLayer of `picture` that wait, as the interrupts
   * of compare match B do; returns, for each in order, whether its slice holds
   * the copy of a picture.
   */
  static std::vector<bool> LightPlanes(Picture const& picture) {
    std::vector<bool> copies{};
    while (Timer::LayerWaiting()) {
      copies.push_back(Timer::LightPlane<Chain>(picture, kLayer));
    }
    return copies;
  }

  // The counts of Timer1 from each match of compare match B to the next, and
  // of the last to compare match A: the slices of planes 3 to 0 of a layer.
  static std::vector<uint16_t> Slices(Picture const& picture) {
    std::vector<uint16_t> matches{};
    Timer::ShowPlanes<Chain>(picture, kLayer);
    while (Timer::LayerWaiting()) {
      uint16_t const match{OCR1B};
      matches.push_back(match);
      Timer::LightPlane<Chain>(picture, kLayer);
    }
    matches.push_back(internal::kTop);
    std::vector<uint16_t> slices{};
    for (size_t i{1u}; i < matches.size(); i++) {
      slices.push_back(static_cast<uint16_t>(matches[i] - matches[i - 1u]));
    }
    return slices;
  }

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
};

// The levels Atmega328pTimer1Bam takes above 0.
class Atmega328pTimer1BamLevelTest
    : public Atmega328pTimer1BamTest,
      public ::testing::WithParamInterface<uint8_t> {};

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_HARDWARE_ATMEGA328PTIMER1BAMFIXTURE_H_
