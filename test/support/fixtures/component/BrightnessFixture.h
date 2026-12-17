// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/component/BrightnessTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_COMPONENT_BRIGHTNESSFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_COMPONENT_BRIGHTNESSFIXTURE_H_

#include <avr/io.h>
#include <stddef.h>
#include <stdint.h>
#include <utl/bit.h>

#include <vector>

#include "Arduino.h"
#include "ledcube/Frame.h"
#include "ledcube/LedCube.h"
#include "ledcube/attributes.h"
#include "ledcube/hardware/Atmega328pTimer1.h"
#include "ledcube/hardware/Atmega328pTimer1Oe.h"
#include "sim/Hc595Chain.h"
#include "test/support/board.h"

namespace ledcube {

using DimmedCube = LedCube<11, 13, 10, Atmega328pTimer1>;
using OeTimer = Atmega328pTimer1Oe<kOutputEnablePin>;
using OeCube = LedCube<11, 13, 10, OeTimer>;
using Chain = sim::Hc595Chain<11, 13, 10>;
using sim::Bytes;

// The sketch of examples/Brightness: every voxel lit, its level stepped each
// 200 ms from 0 up to the full and down to 0 and up again.
class FadingSketch {
 public:
  // Its loop(), on `cube` at `now`.
  void Loop(DimmedCube& cube, uint32_t now) {
    if ((now - level_set_at_) >= kMillisecondsPerLevel) {
      level_set_at_ = now;
      StepTheLevel();
      Discard(cube.SetBrightness(level_));
    }
  }

  [[nodiscard]] uint8_t level() const { return level_; }

 private:
  static constexpr uint32_t kMillisecondsPerLevel{200u};

  void StepTheLevel() {
    if (level_ == kMaxBrightness) {
      rising_ = false;
    } else if (level_ == 0u) {
      rising_ = true;
    } else {
      // Between the two ends, the direction stays.
    }
    level_ = static_cast<uint8_t>(rising_ ? (level_ + 1u) : (level_ - 1u));
  }

  uint8_t level_{0u};
  bool rising_{true};
  uint32_t level_set_at_{0u};
};

// A latch of the chain, and the level of OE as it took it over.
struct OeLatch {
  Bytes shown;
  uint8_t output_enable;
};

class BrightnessTest : public CleanBoard {
 protected:
  /*
   * Calls the two interrupts of Timer1 for `layers` layers, as the board
   * does: compare match A, Update(), each time, and compare match B, Light(),
   * only where the timer has it switched on.
   */
  template <typename Cube>
  static void RunLayers(Cube& cube, uint8_t layers) {
    for (uint8_t layer{0u}; layer < layers; layer++) {
      cube.Update();
      if (utl::Bit<uint8_t>::ReadBit(TIMSK1, OCIE1B)) {
        cube.Light();
      }
    }
  }

  // Begins and starts `cube` with every voxel lit, as examples/Brightness
  // does, starts its timer, and runs it until it shows the frame.
  template <typename Cube, typename Timer>
  static void StartAllLit(Cube& cube) {
    cube.Begin();
    Discard(cube.Start());
    Discard(cube.Draw([](Frame& frame) { frame.SetVoxels(); }));
    Discard(cube.SetNextFrameReady());
    Timer::Begin();
    for (uint8_t layer{0u}; cube.next_frame_ready() && (layer < (kLayers * 2u));
         layer++) {
      RunLayers(cube, 1u);
    }
  }

  /*
   * Runs `sketch` on `cube` on from where it ran to before, the time 0 at
   * first, up to the millisecond `until`: its loop() each millisecond and
   * the interrupts of Timer1 800 times a second, as the board does.
   */
  void RunTheSketchUntil(DimmedCube& cube, FadingSketch& sketch,
                         uint32_t until) {
    for (; sketch_time_ <= until; sketch_time_++) {
      sketch.Loop(cube, sketch_time_);
      bool const layer_due{(sketch_time_ % 5u) != 0u};
      if (layer_due) {
        RunLayers(cube, 1u);
      }
    }
  }

  // The latches of the chain from the one at `first` on that light a voxel.
  static size_t CountLatchesLightingFrom(size_t first) {
    std::vector<Bytes> const latched{Latched()};
    size_t lighting{0u};
    for (size_t i{first}; i < latched.size(); i++) {
      lighting += LightsAVoxel(latched[i]) ? 1u : 0u;
    }
    return lighting;
  }

  // The latches of the chain so far, in order.
  static std::vector<Bytes> Latched() {
    return Chain{mock_pins.writes}.latched();
  }

  // Whether `shown` lights any voxel: a layer's byte set, and a row's.
  static bool LightsAVoxel(Bytes const& shown) {
    bool rows{false};
    for (size_t row{1u}; row < shown.size(); row++) {
      rows = rows || (shown[row] != 0u);
    }
    return !shown.empty() && (shown[0] != 0u) && rows;
  }

  // How long a layer is lit, in counts of Timer1 from compare match B, which
  // lights it, to compare match A, which ends its time.
  static uint16_t LitCounts() { return static_cast<uint16_t>(OCR1A - OCR1B); }

  // The latches of the chain so far, each with the level of OE then.
  static std::vector<OeLatch> OeLatched() {
    std::vector<OeLatch> latches;
    Chain chain;
    uint8_t output_enable{HIGH};
    for (PinWrite const& write : mock_pins.writes) {
      if (write.pin == kOutputEnablePin) {
        output_enable = write.level;
      }
      chain.Apply(write);
      for (Bytes const& shown : chain.TakeLatched()) {
        latches.push_back(OeLatch{shown, output_enable});
      }
    }
    return latches;
  }

  /*
   * What the chain shows, and the level of OE, while the cube waits out the
   * last pulse it gave OE: the delay of util/delay_basic.h it waited in.
   * A test fails, and it returns no latch, where the cube waited in none or
   * latched nothing before.
   */
  static OeLatch ShownDuringTheLastPulse() {
    if (mock_pins.delays.empty()) {
      ADD_FAILURE() << "the cube waited out no pulse of OE";
      return OeLatch{Bytes{}, HIGH};
    }
    size_t const writes{mock_pins.delays.back().writes_before};
    Chain chain;
    uint8_t output_enable{HIGH};
    for (size_t i{0u}; i < writes; i++) {
      PinWrite const& write{mock_pins.writes[i]};
      if (write.pin == kOutputEnablePin) {
        output_enable = write.level;
      }
      chain.Apply(write);
    }
    std::vector<Bytes> const latched{chain.latched()};
    if (latched.empty()) {
      ADD_FAILURE() << "the cube latched nothing before its pulse of OE";
      return OeLatch{Bytes{}, output_enable};
    }
    return OeLatch{latched.back(), output_enable};
  }

  // The last latch of the chain so far; a test fails, and it returns none,
  // where the cube latched nothing.
  static Bytes LastLatch() {
    std::vector<Bytes> const latched{Latched()};
    if (latched.empty()) {
      ADD_FAILURE() << "the cube latched nothing";
      return Bytes{};
    }
    return latched.back();
  }

  // As LastLatch(), with the level of OE then.
  static OeLatch LastOeLatch() {
    std::vector<OeLatch> const latched{OeLatched()};
    if (latched.empty()) {
      ADD_FAILURE() << "the cube latched nothing";
      return OeLatch{Bytes{}, HIGH};
    }
    return latched.back();
  }

 private:
  // The millisecond RunTheSketchUntil() runs next.
  uint32_t sketch_time_{0u};
};

// A level of Timer1's below the full, and the one above it.
class BrightnessLevelTest : public BrightnessTest,
                            public ::testing::WithParamInterface<uint8_t> {};

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_COMPONENT_BRIGHTNESSFIXTURE_H_
