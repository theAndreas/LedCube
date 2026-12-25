// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/hardware/BamTimerTest.cpp
// share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_HARDWARE_BAMTIMERFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_HARDWARE_BAMTIMERFIXTURE_H_

#include <HardwareTimer.h>
#include <avr/io.h>
#include <gtest/gtest.h>
#include <stddef.h>
#include <stdint.h>
#include <utl/status.h>

#include <cstddef>
#include <vector>

#include "Arduino.h"
// For LEDCUBE_USE_SPI.
#include "ledcube/config.h"  // IWYU pragma: keep
#include "ledcube/hardware/BamTimer.h"
#include "ledcube/hardware/ShiftRegisterChain.h"
#include "ledcube/hardware/layer_callbacks.h"
#include "ledcube/picture/Pen.h"
#include "ledcube/picture/Picture.h"
#include "ledcube/platform/avr/layer_clock.h"
#include "ledcube/platform/stm32/Stm32BamCycles.h"
#include "ledcube/platform/stm32/Stm32LayerClock.h"
#include "sim/Hc595Chain.h"
#include "test/support/stm32_timer.h"
#include "test/support/timer1.h"

namespace ledcube {

namespace bam_test {

// The least level it takes above 0: bit-banged the zeros after plane 0 take
// longer than by the SPI.
constexpr uint8_t kLeastLevel{LEDCUBE_USE_SPI ? 10u : 13u};

}  // namespace bam_test

class BamTimerTest : public ::testing::Test {
 protected:
  using Timer = BamTimer<1>;
  using Chain = internal::ShiftRegisterChain<11, 13, 10>;

  // The layer the tests show, and its byte in the chain.
  static constexpr uint8_t kLayer{2u};
  static constexpr uint8_t kLayerByte{0x04u};

  void SetUp() override { Chain::Begin(); }

  void TearDown() override {
    mock_pins = MockPins{};
    ResetMockSpi();
    ResetTimer1();
    Timer::SetBrightness(Timer::kMaxBrightness);
    Timer::SetLayerWaiting(false);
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
  // of the last to the top: the slices of planes 3 to 0 of a layer.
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

// The levels BamTimer<1> takes above 0.
class BamTimerLevelTest : public BamTimerTest,
                          public ::testing::WithParamInterface<uint8_t> {};

#if LEDCUBE_USE_SPI

/*
 * BamTimer on TIM3 of an STM32, which it needs the SPI for. The chain goes over
 * the bus of the mock's AVR, as the timer shows a plane through any chain.
 */
class BamTimerOnAnStm32Test : public ::testing::Test {
 protected:
  using Clock = internal::Stm32LayerClock<3>;
  using Timer = BamTimer<3, Clock, internal::Stm32BamCycles>;
  using Chain = internal::ShiftRegisterChain<11, 13, 10>;

  // The least level it takes above 0.
  static constexpr uint8_t kLeastLevel{11u};
  // The cycles of a count: the prescaler of TIM3.
  static constexpr uint32_t kCyclesPerCount{2u};

  void SetUp() override {
    Chain::Begin();
    Timer::Begin(internal::LayerCallbacks{&Ignore, &Ignore});
    ASSERT_EQ(Timer::Start(), utl::Status::Ok());
  }

  void TearDown() override {
    Timer::SetBrightness(Timer::kMaxBrightness);
    Timer::SetLayerWaiting(false);
    ResetStm32Timer<Clock>(*TIM3);
    mock_pins = MockPins{};
    ResetMockSpi();
  }

  // The cycles of the CPU from each match of the compare to the next, and of
  // the last to the overflow: the slices of planes 3 to 0 of a layer.
  static std::vector<uint32_t> SliceCycles() {
    Picture const picture{};
    std::vector<uint32_t> cycles{};
    Timer::ShowPlanes<Chain>(picture, 0u);
    while (Timer::LayerWaiting()) {
      uint32_t const match{TIM3->CCR1};
      Timer::LightPlane<Chain>(picture, 0u);
      uint32_t const end{Timer::LayerWaiting() ? TIM3->CCR1 : TIM3->ARR};
      cycles.push_back((end - match) * kCyclesPerCount);
    }
    return cycles;
  }

 private:
  static void Ignore() {}
};

// The levels BamTimer takes above 0 on an STM32.
class BamTimerOnAnStm32LevelTest
    : public BamTimerOnAnStm32Test,
      public ::testing::WithParamInterface<uint8_t> {};

#endif

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_HARDWARE_BAMTIMERFIXTURE_H_
