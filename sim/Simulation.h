// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// A cube on the host, run as on the board: in a time of its own, with what
// its pins show read back through a model of the 74HC595.

#ifndef LEDCUBE_SIM_SIMULATION_H_
#define LEDCUBE_SIM_SIMULATION_H_

#include <stdint.h>

#include "Arduino.h"
#include "ledcube/Frame.h"
#include "ledcube/LedCube.h"
#include "sim/Hc595Chain.h"
#include "sim/LitVoxels.h"

namespace ledcube::sim {

// A second, in the milliseconds a Simulation counts.
constexpr uint32_t kMillisecondsPerSecond{1000u};

// Runs a LedCube on the pins given as a sketch on the board does, in a time
// of its own that passes as fast as the host computes it. Each millisecond it
// calls the sketch's loop once, with the time as `millis()` gives it, and
// Update() of the cube as often as Atmega328pTimer1 calls it by then, 800 times
// a second. What the cube writes to its pins goes, through the mock of the
// core, into a model of the chain of 74HC595, and from there into what Look()
// shows: the simulator sees what the cube shows, not what it holds.
//
// It reads the writes of the mock, mock_pins, and empties them: one
// Simulation at a time.
template <uint8_t DataPin, uint8_t ClockPin, uint8_t StoragePin>
class Simulation {
 public:
  using Cube = LedCube<DataPin, ClockPin, StoragePin>;

  // As Atmega328pTimer1 calls Update(), whose rate it keeps to itself: 100
  // refreshes of 8 layers. Changed with it, or the simulation runs off.
  static constexpr uint32_t kUpdatesPerSecond{800u};
  // A refresh: the calls of Update() that show each layer once.
  static constexpr uint32_t kMillisecondsPerRefresh{
      (kLayers * kMillisecondsPerSecond) / kUpdatesPerSecond};

  // The cube, which the sketch begins, starts and draws on.
  Cube& cube() & { return cube_; }

  // Runs `milliseconds` of the cube's time. `loop` is called as a sketch's
  // loop(), with the time, `uint32_t now`, from 0 at the first call: a
  // millisecond after the call before, and on from where the run before ended.
  template <typename Loop>
  void Run(uint32_t milliseconds, Loop const& loop) {
    for (uint32_t i{0u}; i < milliseconds; i++) {
      // As millis(), which overflows after 49 days.
      loop(static_cast<uint32_t>(elapsed_));
      ++elapsed_;
      UpdateAsDue();
    }
  }

  // Returns what the cube lit since the last look, and starts over.
  Frame Look() { return lit_.Look(); }

  // Returns the time run, as millis() would give it now.
  [[nodiscard]] uint32_t now() const { return static_cast<uint32_t>(elapsed_); }

 private:
  // Calls Update() as often as the timer would have by now, and reads what
  // it latched.
  void UpdateAsDue() {
    uint64_t const due{(elapsed_ * kUpdatesPerSecond) / kMillisecondsPerSecond};
    while (updates_ < due) {
      cube_.Update();
      ++updates_;
    }
    ReadPins();
  }

  void ReadPins() {
    for (PinWrite const& write : mock_pins.writes) {
      chain_.Apply(write);
    }
    mock_pins.writes.clear();
    for (Bytes const& outputs : chain_.TakeLatched()) {
      lit_.Latch(outputs);
    }
  }

  Cube cube_;
  Hc595Chain<DataPin, ClockPin, StoragePin> chain_;
  LitVoxels lit_;
  // The milliseconds run, and the calls of Update() made in them.
  uint64_t elapsed_{0u};
  uint64_t updates_{0u};
};

}  // namespace ledcube::sim

#endif  // LEDCUBE_SIM_SIMULATION_H_
