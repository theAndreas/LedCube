// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// A text runs round the cube as a belt, across its four side faces, played
// by a Player.

#include <Arduino.h>
#include <stdint.h>

#include "LedCube.h"
#include "ledcube/attributes.h"

// The pins of the chain of 74HC595, adapt them to the board: here the SPI's,
// D11, D13 and D10 on the Uno, D51, D52 and D53 on the Mega.
constexpr uint8_t kDataPin{MOSI};   // SER, the serial input of the first
constexpr uint8_t kClockPin{SCK};   // SRCLK, the shift clock of every one
constexpr uint8_t kStoragePin{SS};  // RCLK, the storage clock of every one

// The time the text takes to move a column on; adapt it to the speed you
// like.
constexpr uint16_t kMillisecondsPerColumn{80u};

namespace {

// Timer1 calls its Update() 800 times a second from Start() on, a layer each:
// 100 frames a second.
ledcube::LedCube<kDataPin, kClockPin, kStoragePin, ledcube::Timer<1>> cube;
ledcube::Player<ledcube::CirclingText> player;

}  // namespace

void setup() {
  cube.Begin();
  // Cannot fail: the cube is ready after Begin(), and Timer1 not yet running.
  ledcube::Discard(cube.Start());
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
