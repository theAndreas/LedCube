// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*
 * Three effects on an STM32, here the Black Pill, an STM32F411CE: the library
 * has no timer of its own there, so the sketch calls Update() from a
 * HardwareTimer of the core, and the cube does not dim.
 */

#include <Arduino.h>
#include <HardwareTimer.h>
#include <Utl.h>
#include <avr/pgmspace.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/flash_span.h>

#include "LedCube.h"
#include "ledcube/animation/Transition.h"
#include "ledcube/attributes.h"

/*
 * The pins of the chain of 74HC595, adapt them to the board. The 74HC595 at
 * 5 V take more for HIGH than the 3.3 V of an STM32: each of the three goes
 * through a buffer with TTL inputs at 5 V, as a 74AHCT125.
 */
constexpr uint8_t kDataPin{PA7};     // SER, the serial input of the first
constexpr uint8_t kClockPin{PA5};    // SRCLK, the shift clock of every one
constexpr uint8_t kStoragePin{PA4};  // RCLK, the storage clock of every one

// A layer each: 100 frames a second.
constexpr uint32_t kLayersPerSecond{800u};

namespace {

// The wave and the rain for 10 s each, the sphere three times, each after a
// transition of half a second to a second.
constexpr utl::array<ledcube::PlaylistEntry, 3> kShow PROGMEM{
    {{0u, 10u, 0u, ledcube::Transition::kDissolve, 10u},
     {1u, 10u, 0u, ledcube::Transition::kWipeDown, 5u},
     {2u, 0u, 3u, ledcube::Transition::kWipeAlongX, 5u}}};

ledcube::LedCube<kDataPin, kClockPin, kStoragePin> cube;
ledcube::Playlist<ledcube::SineWave, ledcube::Rain, ledcube::PulsingSphere>
    playlist{utl::flash_span<ledcube::PlaylistEntry>{kShow}};
// Set up in setup(), as the core cannot report an error before it.
HardwareTimer layer_timer;

// What the interrupt of the timer calls.
void ShowLayer() { cube.Update(); }

}  // namespace

void setup() {
  cube.Begin();
  // Cannot fail: the cube is ready after Begin().
  ledcube::Discard(cube.Start());
  playlist.UseTransitions();

  // The core takes TIM3 from the chip's own header, which Arduino.h chooses.
  // NOLINTNEXTLINE(misc-include-cleaner): S-1, a header of one chip alone
  layer_timer.setup(TIM3);
  layer_timer.setOverflow(kLayersPerSecond, HERTZ_FORMAT);
  layer_timer.attachInterrupt(ShowLayer);
  layer_timer.resume();
}

void loop() {
  // Refused while the frame drawn before waits to be shown: drawn again at
  // the next call.
  ledcube::Discard(playlist.Update(cube, millis()));
}
