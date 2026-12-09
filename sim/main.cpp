// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// The simulator (roadmap.md V-1): the library's animations in a terminal, as
// the cube shows them. `make sim` builds and starts it; Ctrl+C ends it.

#include <stdint.h>

#include <chrono>
#include <iostream>
#include <thread>

#include "ledcube/Frame.h"
#include "sim/ShowRunner.h"
#include "sim/render.h"

namespace {

// The time between two looks at the cube, in its time and in the host's: 25
// images a second.
constexpr uint32_t kMillisecondsPerLook{40u};

// ANSI escapes: clear the terminal; move the cursor to its top left.
constexpr char kClearScreen[] = "\x1b[2J";
constexpr char kCursorHome[] = "\x1b[H";

}  // namespace

int main() {
  ledcube::sim::ShowRunner runner;
  runner.Begin();

  std::cout << kClearScreen;
  // Paced by deadlines, so that the time to compute and print a look does not
  // add up.
  std::chrono::steady_clock::time_point next_look{
      std::chrono::steady_clock::now()};
  for (;;) {
    runner.Advance(kMillisecondsPerLook);
    ledcube::Frame const seen{runner.Look()};
    std::cout << kCursorHome << ledcube::sim::RenderLayers(seen) << '\n'
              << ledcube::sim::RenderFront(seen) << std::flush;
    next_look += std::chrono::milliseconds{kMillisecondsPerLook};
    std::this_thread::sleep_until(next_look);
  }
}
