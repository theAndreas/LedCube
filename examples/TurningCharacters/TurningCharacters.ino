// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// The characters of a text stand in pairs on the front and the back of the
// cube and turn about its upright axis, played by a Player.

#include <Arduino.h>
#include <avr/interrupt.h>
#include <stdint.h>

#include "LedCube.h"
#include "ledcube/attributes.h"

// The pins of the chain of 74HC595; adapt them to the board.
constexpr uint8_t kDataPin{11};     // SER, the serial input of the first
constexpr uint8_t kClockPin{13};    // SRCLK, the shift clock of every one
constexpr uint8_t kStoragePin{10};  // RCLK, the storage clock of every one

// The time of a step, in which a pair turns a column on or holds; adapt it to
// the speed you like.
constexpr uint16_t kMillisecondsPerStep{60u};

namespace {

ledcube::LedCube<kDataPin, kClockPin, kStoragePin> cube;
ledcube::Player<ledcube::TurningCharacters> player;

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
  // At the start, and once the last pair has gone round: the text again.
  if (player.IsDone()) {
    player.Start<ledcube::TurningCharacters>(F("LedCube"),
                                             kMillisecondsPerStep);
  }
  // Refused while the frame drawn before waits to be shown: the pair is drawn
  // again at the next call, a step on by then.
  ledcube::Discard(player.Update(cube, millis()));
}
