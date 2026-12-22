// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// The characters of a text, played by a Player, come in at the left, turn
// onto the back, fly to the front and flash there, one after another.

#include <Arduino.h>
#include <avr/interrupt.h>
#include <stdint.h>

#include "LedCube.h"
#include "ledcube/attributes.h"

// The pins of the chain of 74HC595; adapt them to the board.
constexpr uint8_t kDataPin{11};     // SER, the serial input of the first
constexpr uint8_t kClockPin{13};    // SRCLK, the shift clock of every one
constexpr uint8_t kStoragePin{10};  // RCLK, the storage clock of every one

// The time of a step, in which a character moves a column or a plane on, or
// flashes; adapt it to the speed you like.
constexpr uint16_t kMillisecondsPerStep{60u};

namespace {

ledcube::LedCube<kDataPin, kClockPin, kStoragePin> cube;
ledcube::Player<ledcube::ArrivingText> player;

}  // namespace

// Timer1's interrupt, 800 times a second: a layer each, 100 frames a second.
ISR(TIMER1_COMPA_vect) { cube.Update(); }

void setup() {
  cube.Begin();
  // Cannot fail: the cube is ready after Begin().
  ledcube::Discard(cube.Start());
  ledcube::Atmega328pTimer1::Begin();
}

void loop() {
  // At the start, and once the last character has flashed: the text again.
  if (player.IsDone()) {
    player.Start<ledcube::ArrivingText>(F("LedCube"), kMillisecondsPerStep);
  }
  // Refused while the frame drawn before waits to be shown: the character is
  // drawn again at the next call, a step on by then.
  ledcube::Discard(player.Update(cube, millis()));
}
