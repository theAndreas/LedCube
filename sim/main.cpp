// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// The simulator (ROADMAP V-1): the library's animations in a terminal, as the
// cube shows them. `make sim` builds and starts it; Ctrl+C ends it.

#include <avr/pgmspace.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/flash_span.h>

#include <chrono>
#include <iostream>
#include <thread>

#include "Arduino.h"
#include "ledcube/Frame.h"
#include "ledcube/animation/Playlist.h"
#include "ledcube/attributes.h"
#include "ledcube/effect/SineWave.h"
#include "ledcube/text/ScrollingText.h"
#include "sim/Simulation.h"
#include "sim/render.h"

namespace {

// The pins of the examples; any three would do, as the mock has no board.
constexpr uint8_t kDataPin{13};
constexpr uint8_t kClockPin{11};
constexpr uint8_t kStoragePin{12};

constexpr uint16_t kMillisecondsPerColumn{80u};

using CubeSimulation =
    ledcube::sim::Simulation<kDataPin, kClockPin, kStoragePin>;

// The time between two looks at the cube, in its time and in the host's: 25
// images a second. A whole number of refreshes, so that a look shows every
// layer of the frames it saw, and none of half a refresh.
constexpr uint32_t kMillisecondsPerLook{40u};
static_assert((kMillisecondsPerLook %
               CubeSimulation::kMillisecondsPerRefresh) == 0u,
              "A look lasts a whole number of refreshes.");

// ANSI escapes: clear the terminal; move the cursor to its top left.
constexpr char kClearScreen[] = "\x1b[2J";
constexpr char kCursorHome[] = "\x1b[H";

// A text for the playlist, which makes each animation by its default
// constructor, as ScrollingText.h shows.
class Greeting {
 public:
  Greeting() : text_{F("Hello, cube"), kMillisecondsPerColumn} {}

  void Step() { text_.Step(); }
  void Draw(ledcube::Frame& frame) const { text_.Draw(frame); }
  [[nodiscard]] bool IsDone() const { return text_.IsDone(); }
  [[nodiscard]] uint16_t GetMillisecondsPerStep() const {
    return text_.GetMillisecondsPerStep();
  }

 private:
  ledcube::ScrollingText text_;
};

// The wave for 10 s, then the greeting once, and again.
constexpr utl::array<ledcube::PlaylistEntry, 2> kShow PROGMEM{
    {{0u, 10u, 0u}, {1u, 0u, 1u}}};

}  // namespace

int main() {
  CubeSimulation simulation;
  ledcube::Playlist<ledcube::SineWave, Greeting> playlist{
      utl::flash_span<ledcube::PlaylistEntry>{kShow}};
  simulation.cube().Begin();
  // Cannot fail: the cube is ready after Begin().
  ledcube::Discard(simulation.cube().Start());

  std::cout << kClearScreen;
  // Paced by deadlines, so that the time to compute and print a look does not
  // add up.
  std::chrono::steady_clock::time_point next_look{
      std::chrono::steady_clock::now()};
  for (;;) {
    simulation.Run(kMillisecondsPerLook, [&](uint32_t now) {
      // Refused while the frame drawn before waits to be shown: drawn again
      // at the next call.
      ledcube::Discard(playlist.Update(simulation.cube(), now));
    });
    ledcube::Frame const seen{simulation.Look()};
    std::cout << kCursorHome << ledcube::sim::RenderLayers(seen) << '\n'
              << ledcube::sim::RenderFront(seen) << std::flush;
    next_look += std::chrono::milliseconds{kMillisecondsPerLook};
    std::this_thread::sleep_until(next_look);
  }
}
