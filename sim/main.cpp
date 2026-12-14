// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// The simulator (roadmap.md V-1): the library's animations in a terminal, as
// the cube shows them. `make sim` builds and starts it; Ctrl+C ends it. The
// random effects take their seed from the host, so that the show differs from
// one start to the next; it is shown below the cube, and `--seed N` plays the
// show of seed N again, as the time of the show does not depend on the host's.

#include <stddef.h>
#include <stdint.h>
#include <utl/span.h>

#include <chrono>
#include <iostream>
#include <limits>
#include <optional>
#include <random>
#include <thread>

#include "ledcube/Frame.h"
#include "ledcube/effect/random.h"
#include "sim/ShowRunner.h"
#include "sim/options.h"
#include "sim/render.h"

namespace {

// The time between two looks at the cube, in its time and in the host's: 25
// images a second.
constexpr uint32_t kMillisecondsPerLook{40u};

// ANSI escapes: clear the terminal; move the cursor to its top left.
constexpr char kClearScreen[] = "\x1b[2J";
constexpr char kCursorHome[] = "\x1b[H";

}  // namespace

int main(int argc, char const* const* argv) {
  utl::span<char const* const> const arguments{argv, static_cast<size_t>(argc)};
  std::random_device host{};
  std::optional<uint32_t> const seed{ledcube::sim::ReadSeed(arguments, host())};
  if (!seed) {
    std::cerr << "usage: ledcube_sim [--seed N], N from 0 to "
              << std::numeric_limits<uint32_t>::max() << '\n';
    return 2;
  }
  ledcube::SeedEffects(*seed);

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
              << ledcube::sim::RenderFront(seen) << "seed " << *seed
              << std::flush;
    next_look += std::chrono::milliseconds{kMillisecondsPerLook};
    std::this_thread::sleep_until(next_look);
  }
}
