// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*
 * Every voxel lit, the brightness up through its 16 levels and down again,
 * one level every 200 ms: by the lightness of CIE 1931, each step looks as
 * large as the one before.
 */

#include <Arduino.h>
#include <avr/interrupt.h>
#include <stdint.h>

#include "LedCube.h"
#include "ledcube/attributes.h"

// The pins of the chain of 74HC595; adapt them to the board.
constexpr uint8_t kDataPin{11};     // SER, the serial input of the first
constexpr uint8_t kClockPin{13};    // SRCLK, the shift clock of every one
constexpr uint8_t kStoragePin{10};  // RCLK, the storage clock of every one

namespace {

constexpr uint32_t kMillisecondsPerLevel{200u};

// With Timer1, which dims: its second interrupt lights each layer late.
ledcube::LedCube<kDataPin, kClockPin, kStoragePin, ledcube::Atmega328pTimer1>
    cube;
uint8_t level{0u};
bool rising{true};
uint32_t level_set_at{0u};

// The next level, up to the full and down to 0 and up again.
void StepTheLevel() {
  if (level == ledcube::kMaxBrightness) {
    rising = false;
  } else if (level == 0u) {
    rising = true;
  } else {
    // Between the two ends, the direction stays.
  }
  level = static_cast<uint8_t>(rising ? (level + 1u) : (level - 1u));
}

}  // namespace

// Timer1's interrupt, 800 times a second: a layer each, 100 frames a second.
ISR(TIMER1_COMPA_vect) { cube.Update(); }
// Timer1's second interrupt, below the full brightness: lights the layer.
ISR(TIMER1_COMPB_vect) { cube.Light(); }

void setup() {
  cube.Begin();
  // None of these can fail: the cube is ready after Begin() and running after
  // Start(), no frame waits to be shown yet, and 0 is a level.
  ledcube::Discard(cube.Start());
  ledcube::Discard(cube.Draw([](ledcube::Frame& frame) { frame.SetVoxels(); }));
  ledcube::Discard(cube.SetNextFrameReady());
  // The timer first: SetBrightness() sets it to light the layers late.
  ledcube::Atmega328pTimer1::Begin();
  ledcube::Discard(cube.SetBrightness(level));
}

void loop() {
  uint32_t const now{millis()};
  if ((now - level_set_at) >= kMillisecondsPerLevel) {
    level_set_at = now;
    StepTheLevel();
    // Cannot fail: StepTheLevel() stays within the levels.
    ledcube::Discard(cube.SetBrightness(level));
  }
}
