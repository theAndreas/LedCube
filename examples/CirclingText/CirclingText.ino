// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// A text runs round the cube as a belt, across its four side faces, played
// by a Player.

#include <Arduino.h>
#include <avr/interrupt.h>
#include <stdint.h>

#include "LedCube.h"
#include "ledcube/attributes.h"

// The pins of the chain of 74HC595; adapt them to the board.
constexpr uint8_t kDataPin{13};     // SER, the serial input of the first
constexpr uint8_t kClockPin{11};    // SRCLK, the shift clock of every one
constexpr uint8_t kStoragePin{12};  // RCLK, the storage clock of every one

// The time the text takes to move a column on; adapt it to the speed you
// like.
constexpr uint16_t kMillisecondsPerColumn{80u};

namespace {

ledcube::LedCube<kDataPin, kClockPin, kStoragePin> cube;
ledcube::Player<ledcube::CirclingText> player;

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
  // At the start, and once the text has gone round: the text again.
  if (player.IsDone()) {
    player.Start<ledcube::CirclingText>(F("Round the LedCube"),
                                        kMillisecondsPerColumn);
  }
  // Refused while the frame drawn before waits to be shown: the text is
  // drawn again at the next call, a column on by then.
  ledcube::Discard(player.Update(cube, millis()));
}
