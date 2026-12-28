// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// The effects examples/MoreEffects has no room for on the Uno, one after
// another in a playlist, and from the first again after the last.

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
 * Those that run on and on for 12 to 30 s each, the ant, the rocket and the
 * dandelion once and the others twice, each after a dissolve or a wipe of half
 * a second.
 */
constexpr utl::array<ledcube::PlaylistEntry, 18> kShow PROGMEM{
    {{0u, 20u, 0u, ledcube::Transition::kDissolve, 5u},
     {1u, 15u, 0u, ledcube::Transition::kWipeUp, 5u},
     {2u, 0u, 2u, ledcube::Transition::kDissolve, 5u},
     {3u, 12u, 0u, ledcube::Transition::kWipeAlongX, 5u},
     {4u, 15u, 0u, ledcube::Transition::kDissolve, 5u},
     {5u, 0u, 2u, ledcube::Transition::kWipeDown, 5u},
     {6u, 0u, 1u, ledcube::Transition::kDissolve, 5u},
     {7u, 20u, 0u, ledcube::Transition::kWipeUp, 5u},
     {8u, 15u, 0u, ledcube::Transition::kDissolve, 5u},
     {9u, 20u, 0u, ledcube::Transition::kWipeAlongY, 5u},
     {10u, 20u, 0u, ledcube::Transition::kDissolve, 5u},
     {11u, 30u, 0u, ledcube::Transition::kDissolve, 5u},
     {12u, 20u, 0u, ledcube::Transition::kWipeUp, 5u},
     {13u, 0u, 1u, ledcube::Transition::kDissolve, 5u},
     {14u, 20u, 0u, ledcube::Transition::kDissolve, 5u},
     {15u, 30u, 0u, ledcube::Transition::kWipeUp, 5u},
     {16u, 0u, 1u, ledcube::Transition::kDissolve, 5u},
     {17u, 20u, 0u, ledcube::Transition::kWipeAlongX, 5u}}};

// Timer1 calls its Update() 800 times a second from Start() on, a layer each:
// 100 frames a second.
ledcube::LedCube<kDataPin, kClockPin, kStoragePin, ledcube::Timer<1>> cube;
ledcube::Playlist<
    ledcube::MarbleRun, ledcube::RollerCoaster, ledcube::Dominoes,
    ledcube::BeatingHeart, ledcube::Tunnel, ledcube::SpaceInvaders,
    ledcube::LangtonsAnt, ledcube::Butterfly, ledcube::Galaxy,
    ledcube::LorenzAttractor, ledcube::SloshingWater, ledcube::Fireflies,
    ledcube::DoublePendulum, ledcube::RocketLaunch, ledcube::SpinningTop,
    ledcube::ForestFire, ledcube::Dandelion, ledcube::FerrisWheel>
    playlist{utl::flash_span<ledcube::PlaylistEntry>{kShow}};

}  // namespace

void setup() {
  // So that the effects of chance differ at each start.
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
