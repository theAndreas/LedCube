// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// A cube on the host, run as on the board: in a time of its own, with what
// its pins show read back through a model of the 74HC595.

#ifndef LEDCUBE_SIM_SIMULATION_H_
#define LEDCUBE_SIM_SIMULATION_H_

#include <stdint.h>

#include <algorithm>

#include "Arduino.h"
#include "ledcube/Frame.h"
#include "ledcube/LedCube.h"
#include "sim/Hc595Chain.h"
#include "sim/LitVoxels.h"

namespace ledcube::sim {

// A second, in the milliseconds a Simulation counts.
constexpr uint32_t kMillisecondsPerSecond{1000u};

/*
 * Runs a LedCube on the pins given as a sketch on the board does, in a time
 * of its own that passes as fast as the host computes it. What the cube writes
 * to its pins goes, through the mock of the core, into a model of the chain of
 * 74HC595, and from there into what Look() shows: the simulator sees what the
 * cube shows, not what it holds.
 *
 * It reads the writes of the mock, mock_pins, and empties them: one
 * Simulation at a time. The cube takes `Timer` as its timer, one that does
 * not dim unless given, or DimmingTimer, which needs no clock of its own.
 */
template <uint8_t DataPin, uint8_t ClockPin, uint8_t StoragePin,
          typename Timer = internal::NoDimming>
class Simulation {
 public:
  using Cube = LedCube<DataPin, ClockPin, StoragePin, Timer>;

  // As ledcube::Timer calls Update(), whose rate it keeps to itself: 100
  // refreshes of 8 layers. Changed with it, or the simulation runs off.
  static constexpr uint32_t kUpdatesPerSecond{800u};
  // A refresh: the calls of Update() that show each layer once.
  static constexpr uint32_t kMillisecondsPerRefresh{
      (kLayers * kMillisecondsPerSecond) / kUpdatesPerSecond};
  /*
   * The most an advance runs: a browser that was in the background for
   * minutes would otherwise compute all of them before it shows the next
   * look.
   */
  static constexpr uint32_t kMaxMillisecondsPerAdvance{1000u};

  // The cube, which the sketch begins, starts and draws on.
  Cube& cube() & { return cube_; }

  /*
   * Runs `milliseconds` of the cube's time: each millisecond it calls `loop`
   * once, as a sketch's loop(), with `uint32_t now` as millis() gives it,
   * from 0 at the first call and on from where the run before ended, and the
   * cube's Update() as often as ledcube::Timer calls it by then.
   */
  template <typename Loop>
  void Run(uint32_t milliseconds, Loop const& loop) {
    for (uint32_t i{0u}; i < milliseconds; i++) {
      // As millis(), which overflows after 49 days.
      loop(static_cast<uint32_t>(elapsed_));
      ++elapsed_;
      UpdateAsDue();
    }
  }

  /*
   * Runs on by `milliseconds` of the host's time, as Run(), but
   * kMaxMillisecondsPerAdvance at most and in whole refreshes, so that each
   * look shows every layer of the frames it saw; the rest of a refresh is run
   * at a later advance.
   */
  template <typename Loop>
  void Advance(uint32_t milliseconds, Loop const& loop) {
    uint32_t const capped{std::min(milliseconds, kMaxMillisecondsPerAdvance)};
    uint32_t const passed{pending_ + capped};
    uint32_t const run{(passed / kMillisecondsPerRefresh) *
                       kMillisecondsPerRefresh};
    pending_ = passed - run;
    Run(run, loop);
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
  // The milliseconds passed but not run, less than a refresh.
  uint32_t pending_{0u};
};

}  // namespace ledcube::sim

#endif  // LEDCUBE_SIM_SIMULATION_H_
