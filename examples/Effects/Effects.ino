// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// The library's effects one after another in a playlist, each after a
// transition of its own, and from the first again after the last.

#include <Arduino.h>
#include <Utl.h>
#include <avr/pgmspace.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/flash_span.h>

#include "LedCube.h"
#include "ledcube/animation/Transition.h"
#include "ledcube/attributes.h"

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
 * The wave and the surface for 10 s each, the plane twice, the cube four
 * times and the sphere three times, the spinning plane and the helix for 8 s
 * each, the pendulums and the ball once, the heart four beats, the rain for
 * 10 s, the random fill once, four strikes of lightning, three splashes, the
 * digital rain for 10 s, the voxels up and down once, the hourglass twice,
 * the equalizer for 10 s, the falling blocks for 20 s, the growing box three
 * times, the bouncing box once, the diagonal plane twice, the nested cubes
 * four times, the tornado for 8 s, the fire for 10 s, the bit patterns once,
 * the turning wireframe once, the fountain for 10 s, the settling snow once,
 * the bubbles for 10 s, the sliding cubes once, the life for 10 s, the
 * turning slices for 10 s, the swarm for 10 s, the sound waves for 10 s, the
 * die thrown twice, a game of pong of 60 s at most and the spinning slab for
 * 8 s, each after a dissolve or a wipe of half a second to a second, or a cut
 * into what starts dark.
 */
constexpr utl::array<ledcube::PlaylistEntry, 38> kShow PROGMEM{
    {{0u, 10u, 0u, ledcube::Transition::kDissolve, 10u},
     {1u, 0u, 2u, ledcube::Transition::kWipeDown, 5u},
     {2u, 0u, 4u, ledcube::Transition::kDissolve, 5u},
     {3u, 0u, 3u, ledcube::Transition::kWipeAlongX, 5u},
     {4u, 10u, 0u, ledcube::Transition::kWipeUp, 8u},
     {5u, 8u, 0u, ledcube::Transition::kDissolve, 8u},
     {6u, 8u, 0u, ledcube::Transition::kWipeAlongY, 5u},
     {7u, 0u, 1u, ledcube::Transition::kDissolve, 10u},
     {8u, 0u, 1u, ledcube::Transition::kWipeDown, 5u},
     {9u, 0u, 4u, ledcube::Transition::kDissolve, 5u},
     {10u, 10u, 0u, ledcube::Transition::kWipeDown, 5u},
     {11u, 0u, 1u, ledcube::Transition::kCut, 0u},
     {12u, 0u, 4u, ledcube::Transition::kCut, 0u},
     {13u, 0u, 3u, ledcube::Transition::kWipeDown, 5u},
     {14u, 10u, 0u, ledcube::Transition::kDissolve, 8u},
     {15u, 0u, 1u, ledcube::Transition::kDissolve, 5u},
     {16u, 0u, 2u, ledcube::Transition::kWipeDown, 5u},
     {17u, 10u, 0u, ledcube::Transition::kWipeUp, 5u},
     {18u, 20u, 0u, ledcube::Transition::kWipeDown, 5u},
     {19u, 0u, 3u, ledcube::Transition::kCut, 0u},
     {20u, 0u, 1u, ledcube::Transition::kDissolve, 5u},
     {21u, 0u, 2u, ledcube::Transition::kWipeAlongX, 5u},
     {22u, 0u, 4u, ledcube::Transition::kDissolve, 5u},
     {23u, 8u, 0u, ledcube::Transition::kWipeUp, 5u},
     {24u, 10u, 0u, ledcube::Transition::kWipeDown, 5u},
     {25u, 0u, 1u, ledcube::Transition::kDissolve, 5u},
     {26u, 0u, 1u, ledcube::Transition::kWipeAlongX, 5u},
     {27u, 10u, 0u, ledcube::Transition::kWipeUp, 5u},
     {28u, 0u, 1u, ledcube::Transition::kWipeDown, 5u},
     {29u, 10u, 0u, ledcube::Transition::kDissolve, 5u},
     {30u, 0u, 1u, ledcube::Transition::kDissolve, 5u},
     {31u, 10u, 0u, ledcube::Transition::kWipeUp, 5u},
     {32u, 10u, 0u, ledcube::Transition::kDissolve, 5u},
     {33u, 10u, 0u, ledcube::Transition::kWipeAlongY, 5u},
     {34u, 10u, 0u, ledcube::Transition::kWipeAlongX, 5u},
     {35u, 0u, 2u, ledcube::Transition::kDissolve, 5u},
     {36u, 60u, 1u, ledcube::Transition::kDissolve, 5u},
     {37u, 8u, 0u, ledcube::Transition::kDissolve, 5u}}};

// Timer1 calls its Update() 800 times a second from Start() on, a layer each:
// 100 frames a second.
ledcube::LedCube<kDataPin, kClockPin, kStoragePin, ledcube::Timer<1>> cube;
ledcube::Playlist<
    ledcube::SineWave, ledcube::BouncingPlane, ledcube::PulsingCube,
    ledcube::PulsingSphere, ledcube::CosineSurface, ledcube::SpinningPlane,
    ledcube::Helix, ledcube::PendulumWave, ledcube::BouncingBall,
    ledcube::Heartbeat, ledcube::Rain, ledcube::RandomFill, ledcube::Lightning,
    ledcube::Splash, ledcube::DigitalRain, ledcube::UpAndDown,
    ledcube::Hourglass, ledcube::Equalizer, ledcube::FallingBlocks,
    ledcube::GrowingBox, ledcube::BouncingBox, ledcube::DiagonalPlane,
    ledcube::NestedCubes, ledcube::Tornado, ledcube::Fire, ledcube::BitPatterns,
    ledcube::TurningWireframe, ledcube::Fountain, ledcube::SettlingSnow,
    ledcube::Bubbles, ledcube::SlidingCubes, ledcube::LifeHistory,
    ledcube::TurningSlices, ledcube::Swarm, ledcube::SoundWave, ledcube::Dice,
    ledcube::Pong, ledcube::SpinningSlab>
    playlist{utl::flash_span<ledcube::PlaylistEntry>{kShow}};

}  // namespace

void setup() {
  // So that the rain falls differently at each start.
  ledcube::SeedEffects(static_cast<uint32_t>(analogRead(kNoisePin)));
  cube.Begin();
  // Cannot fail: the cube is ready after Begin(), and Timer1 not yet running.
  ledcube::Discard(cube.Start());
  playlist.UseTransitions();
}

void loop() {
  // Refused while the frame drawn before waits to be shown: drawn again at
  // the next call.
  ledcube::Discard(playlist.Update(cube, millis()));
}
