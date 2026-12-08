// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// The show on a simulated cube, run on by the time that passes on the host.

#ifndef LEDCUBE_SIM_SHOWRUNNER_H_
#define LEDCUBE_SIM_SHOWRUNNER_H_

#include <stdint.h>

#include "ledcube/Frame.h"
#include "sim/Show.h"
#include "sim/Simulation.h"

namespace ledcube::sim {

// Runs the show on a Simulation in whole refreshes, so that each look shows
// every layer of the frames it saw: the terminal and the browser each advance
// it by the time that passed for them, and what is left of a refresh is run at
// a later advance.
class ShowRunner {
 public:
  // The pins of the examples, where SER and SRCLK are those of the SPI, as its
  // variant of the tests asks.
  static constexpr uint8_t kDataPin{11};
  static constexpr uint8_t kClockPin{13};
  static constexpr uint8_t kStoragePin{10};
  using CubeSimulation = Simulation<kDataPin, kClockPin, kStoragePin>;

  // The most an advance runs: a browser that was in the background for
  // minutes would otherwise compute all of them before it shows the next
  // look.
  static constexpr uint32_t kMaxMillisecondsPerAdvance{1000u};

  // Begins and starts the cube, as a sketch's setup() does.
  void Begin();

  // Runs the show on by `milliseconds`, kMaxMillisecondsPerAdvance at most, in
  // whole refreshes; the rest of a refresh is run at a later advance.
  void Advance(uint32_t milliseconds);

  // Returns what the cube lit since the last look, as Simulation::Look().
  Frame Look() { return simulation_.Look(); }

  // Returns the milliseconds the show has run.
  [[nodiscard]] uint32_t now() const { return simulation_.now(); }

 private:
  CubeSimulation simulation_;
  Show show_;
  // The milliseconds passed but not run, less than a refresh.
  uint32_t pending_{0u};
};

}  // namespace ledcube::sim

#endif  // LEDCUBE_SIM_SHOWRUNNER_H_
