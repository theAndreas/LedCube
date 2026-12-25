// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// Lights each part of a cube just built in turn, once after each reset, to find
// a broken joint or a wrong wire: docs/wiring.md says what to look for.

#include <Arduino.h>
#include <Utl.h>
#include <stdint.h>
#include <utl/attributes.h>

#include "LedCube.h"

/*
 * The pins of the chain of 74HC595, adapt them to the board: here the SPI's,
 * D11, D13 and D10 on the Uno, D51, D52 and D53 on the Mega, PA7, PA5 and PA4
 * on the Black Pill.
 */
constexpr uint8_t kDataPin{MOSI};   // SER, the serial input of the first
constexpr uint8_t kClockPin{SCK};   // SRCLK, the shift clock of every one
constexpr uint8_t kStoragePin{SS};  // RCLK, the storage clock of every one

namespace {

// Timer1 calls its Update() 800 times a second from Start() on, a layer each:
// 100 frames a second.
ledcube::LedCube<kDataPin, kClockPin, kStoragePin, ledcube::Timer<1>> cube;
ledcube::Player<ledcube::WiringCheck> player;

}  // namespace

void setup() {
  cube.Begin();
  // Cannot fail: the cube is ready after Begin(), and Timer1 not yet running.
  utl::Discard(cube.Start());
  // A time of a step of its own, as uint16_t{300}, runs it slower.
  player.Start<ledcube::WiringCheck>();
}

void loop() {
  // Refused while the frame drawn before waits to be shown: drawn again at
  // the next call.
  utl::Discard(player.Update(cube, millis()));
}
