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

// Runs the show on a Simulation, which the terminal and the browser each
// advance by the time that passed for them.
class ShowRunner {
 public:
  // The pins of the examples, where SER and SRCLK are those of the SPI, as its
  // variant of the tests asks.
  static constexpr uint8_t kDataPin{11};
  static constexpr uint8_t kClockPin{13};
  static constexpr uint8_t kStoragePin{10};
  using CubeSimulation = Simulation<kDataPin, kClockPin, kStoragePin>;

  // Begins and starts the cube, as a sketch's setup() does.
  void Begin();

  // Runs the show on by `milliseconds`, as Simulation::Advance().
  void Advance(uint32_t milliseconds);

  // Returns what the cube lit since the last look, as Simulation::Look().
  Frame Look() { return simulation_.Look(); }

  // Returns the milliseconds the show has run.
  [[nodiscard]] uint32_t now() const { return simulation_.now(); }

 private:
  CubeSimulation simulation_;
  Show show_;
};

}  // namespace ledcube::sim

#endif  // LEDCUBE_SIM_SHOWRUNNER_H_
