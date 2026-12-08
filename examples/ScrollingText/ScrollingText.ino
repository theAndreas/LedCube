// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// A text that runs across the front of the cube, played by a Player.

#include <Arduino.h>
#include <avr/interrupt.h>
#include <stdint.h>

#include "LedCube.h"
#include "ledcube/attributes.h"

// The pins of the chain of 74HC595; adapt them to the board.
constexpr uint8_t kDataPin{11};     // SER, the serial input of the first
constexpr uint8_t kClockPin{13};    // SRCLK, the shift clock of every one
constexpr uint8_t kStoragePin{10};  // RCLK, the storage clock of every one

// The time a column takes to move on; adapt it to the speed you like.
constexpr uint16_t kMillisecondsPerColumn{80u};

namespace {

ledcube::LedCube<kDataPin, kClockPin, kStoragePin> cube;
ledcube::Player<ledcube::ScrollingText> player;

// Starts the text anew, its first column coming in at the right.
void StartText() {
  // UTF-8: the degree sign is its two bytes, as the sketch is ASCII.
  player.Start<ledcube::ScrollingText>(F("Hello, cube: 23\xC2\xB0"
                                         "C"),
                                       kMillisecondsPerColumn);
}

}  // namespace

// Timer1's interrupt, 800 times a second: a layer each, 100 frames a second.
ISR(TIMER1_COMPA_vect) { cube.Update(); }

void setup() {
  cube.Begin();
  // Cannot fail: the cube is ready after Begin().
  ledcube::Discard(cube.Start());
  StartText();
  ledcube::Atmega328pTimer1::Begin();
}

void loop() {
  // The text runs once and is done once it has left: again.
  if (player.IsDone()) {
    StartText();
  }
  // Refused while the frame drawn before waits to be shown: the text is
  // drawn again at the next call, a step on by then.
  ledcube::Discard(player.Update(cube, millis()));
}
