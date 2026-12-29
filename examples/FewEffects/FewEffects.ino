// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*
 * Eight of the library's effects one after another in a playlist, each after a
 * transition of its own, and from the first again after the last: a choice
 * that fits the Uno, which examples/Effects with all of them does not. For
 * another choice, name its effects in the playlist and give each its entry in
 * the table.
 */

#include <Arduino.h>
#include <Utl.h>
#include <avr/pgmspace.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/attributes.h>
#include <utl/flash_span.h>

#include "LedCube.h"
#include "ledcube/animation/Transition.h"

/*
 * The pins of the chain of 74HC595, adapt them to the board: here the SPI's,
 * D11, D13 and D10 on the Uno, D51, D52 and D53 on the Mega, PA7, PA5 and PA4
 * on the Black Pill.
 */
constexpr uint8_t kDataPin{MOSI};   // SER, the serial input of the first
constexpr uint8_t kClockPin{SCK};   // SRCLK, the shift clock of every one
constexpr uint8_t kStoragePin{SS};  // RCLK, the storage clock of every one
// A pin left unconnected, whose noise seeds the effects of chance.
constexpr uint8_t kNoisePin{A0};

namespace {

/*
 * The wave for 10 s, the plane twice, the cube four times, the helix for 8 s,
 * the rain for 10 s, the heart four beats, six fireworks and the snake for
 * 15 s, each after a dissolve or a wipe of half a second to a second.
 */
constexpr utl::array<ledcube::PlaylistEntry, 8> kShow PROGMEM{
    {{0u, 10u, 0u, ledcube::Transition::kDissolve, 10u},
     {1u, 0u, 2u, ledcube::Transition::kWipeDown, 5u},
     {2u, 0u, 4u, ledcube::Transition::kDissolve, 5u},
     {3u, 8u, 0u, ledcube::Transition::kWipeAlongY, 5u},
     {4u, 10u, 0u, ledcube::Transition::kWipeDown, 5u},
     {5u, 0u, 4u, ledcube::Transition::kDissolve, 5u},
     {6u, 0u, 6u, ledcube::Transition::kDissolve, 5u},
     {7u, 15u, 0u, ledcube::Transition::kWipeUp, 5u}}};

// Timer1 calls its Update() 800 times a second from Start() on, a layer each:
// 100 frames a second.
ledcube::LedCube<kDataPin, kClockPin, kStoragePin, ledcube::Timer<1>> cube;
ledcube::Playlist<ledcube::SineWave, ledcube::BouncingPlane,
                  ledcube::PulsingCube, ledcube::Helix, ledcube::Rain,
                  ledcube::Heartbeat, ledcube::Fireworks, ledcube::Snake>
    playlist{utl::flash_span<ledcube::PlaylistEntry>{kShow}};

}  // namespace

void setup() {
  // So that the rain falls differently at each start.
  ledcube::SeedEffects(static_cast<uint32_t>(analogRead(kNoisePin)));
  cube.Begin();
  // Cannot fail: the cube is ready after Begin(), and Timer1 not yet running.
  utl::Discard(cube.Start());
  playlist.UseTransitions();
}

void loop() {
  // Refused while the frame drawn before waits to be shown: drawn again at
  // the next call.
  utl::Discard(playlist.Update(cube, millis()));
}
