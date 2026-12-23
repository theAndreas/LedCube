// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// The characters of a text stand in pairs on the front and the back of the
// cube and turn about its upright axis, played by a Player.

#include <Arduino.h>
#include <stdint.h>

#include "LedCube.h"
#include "ledcube/attributes.h"

// The pins of the chain of 74HC595, adapt them to the board: here the SPI's,
// D11, D13 and D10 on the Uno, D51, D52 and D53 on the Mega.
constexpr uint8_t kDataPin{MOSI};   // SER, the serial input of the first
constexpr uint8_t kClockPin{SCK};   // SRCLK, the shift clock of every one
constexpr uint8_t kStoragePin{SS};  // RCLK, the storage clock of every one

// The time of a step, in which a pair turns a column on or holds; adapt it to
// the speed you like.
constexpr uint16_t kMillisecondsPerStep{60u};

namespace {

// Timer1 calls its Update() 800 times a second from Start() on, a layer each:
// 100 frames a second.
ledcube::LedCube<kDataPin, kClockPin, kStoragePin, ledcube::Timer<1>> cube;
ledcube::Player<ledcube::TurningCharacters> player;

}  // namespace

void setup() {
  cube.Begin();
  // Cannot fail: the cube is ready after Begin(), and Timer1 not yet running.
  ledcube::Discard(cube.Start());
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
