// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// A sine wave that runs out from the middle of the cube, played by a Player.

#include <Arduino.h>
#include <stdint.h>

#include "LedCube.h"
#include "ledcube/attributes.h"

// The pins of the chain of 74HC595; adapt them to the board.
constexpr uint8_t kDataPin{11};     // SER, the serial input of the first
constexpr uint8_t kClockPin{13};    // SRCLK, the shift clock of every one
constexpr uint8_t kStoragePin{10};  // RCLK, the storage clock of every one

namespace {

// Timer1 calls its Update() 800 times a second from Start() on, a layer each:
// 100 frames a second.
ledcube::LedCube<kDataPin, kClockPin, kStoragePin, ledcube::Timer<1>> cube;
ledcube::Player<ledcube::SineWave> player;

}  // namespace

void setup() {
  cube.Begin();
  // Cannot fail: the cube is ready after Begin(), and Timer1 not yet running.
  ledcube::Discard(cube.Start());
  player.Start<ledcube::SineWave>();
}

void loop() {
  // Refused while the frame drawn before waits to be shown: the wave is
  // drawn again at the next call, where it is by then.
  ledcube::Discard(player.Update(cube, millis()));
}
