// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// The effects examples/Effects has no room for on the Uno, one after another
// in a playlist, and from the first again after the last.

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
 * Those that run on and on for 8 to 20 s each, the others once to eight times,
 * each after a dissolve or a wipe of half a second.
 */
constexpr utl::array<ledcube::PlaylistEntry, 54> kShow PROGMEM{
    {{0u, 8u, 0u, ledcube::Transition::kDissolve, 5u},
     {1u, 8u, 0u, ledcube::Transition::kWipeUp, 5u},
     {2u, 0u, 1u, ledcube::Transition::kDissolve, 5u},
     {3u, 8u, 0u, ledcube::Transition::kWipeAlongX, 5u},
     {4u, 0u, 2u, ledcube::Transition::kDissolve, 5u},
     {5u, 0u, 1u, ledcube::Transition::kWipeDown, 5u},
     {6u, 0u, 4u, ledcube::Transition::kDissolve, 5u},
     {7u, 0u, 2u, ledcube::Transition::kWipeAlongY, 5u},
     {8u, 0u, 3u, ledcube::Transition::kDissolve, 5u},
     {9u, 0u, 2u, ledcube::Transition::kWipeUp, 5u},
     {10u, 15u, 0u, ledcube::Transition::kDissolve, 5u},
     {11u, 0u, 1u, ledcube::Transition::kWipeAlongX, 5u},
     {12u, 0u, 3u, ledcube::Transition::kDissolve, 5u},
     {13u, 0u, 2u, ledcube::Transition::kWipeDown, 5u},
     {14u, 8u, 0u, ledcube::Transition::kDissolve, 5u},
     {15u, 10u, 0u, ledcube::Transition::kWipeAlongY, 5u},
     {16u, 8u, 0u, ledcube::Transition::kDissolve, 5u},
     {17u, 0u, 3u, ledcube::Transition::kWipeUp, 5u},
     {18u, 0u, 8u, ledcube::Transition::kDissolve, 5u},
     {19u, 8u, 0u, ledcube::Transition::kWipeAlongX, 5u},
     {20u, 10u, 0u, ledcube::Transition::kDissolve, 5u},
     {21u, 10u, 0u, ledcube::Transition::kWipeDown, 5u},
     {22u, 8u, 0u, ledcube::Transition::kDissolve, 5u},
     {23u, 10u, 0u, ledcube::Transition::kWipeAlongY, 5u},
     {24u, 10u, 0u, ledcube::Transition::kDissolve, 5u},
     {25u, 8u, 0u, ledcube::Transition::kWipeUp, 5u},
     {26u, 10u, 0u, ledcube::Transition::kDissolve, 5u},
     {27u, 0u, 1u, ledcube::Transition::kWipeAlongX, 5u},
     {28u, 0u, 6u, ledcube::Transition::kDissolve, 5u},
     {29u, 15u, 0u, ledcube::Transition::kWipeUp, 5u},
     {30u, 15u, 0u, ledcube::Transition::kDissolve, 5u},
     {31u, 10u, 0u, ledcube::Transition::kDissolve, 5u},
     {32u, 10u, 0u, ledcube::Transition::kWipeAlongX, 5u},
     {33u, 10u, 0u, ledcube::Transition::kDissolve, 5u},
     {34u, 0u, 2u, ledcube::Transition::kWipeUp, 5u},
     {35u, 12u, 0u, ledcube::Transition::kDissolve, 5u},
     {36u, 12u, 0u, ledcube::Transition::kDissolve, 5u},
     {37u, 0u, 1u, ledcube::Transition::kWipeAlongY, 5u},
     {38u, 0u, 2u, ledcube::Transition::kDissolve, 5u},
     {39u, 0u, 1u, ledcube::Transition::kWipeUp, 5u},
     {40u, 20u, 0u, ledcube::Transition::kDissolve, 5u},
     {41u, 12u, 0u, ledcube::Transition::kDissolve, 5u},
     {42u, 12u, 0u, ledcube::Transition::kWipeUp, 5u},
     {43u, 0u, 1u, ledcube::Transition::kDissolve, 5u},
     {44u, 20u, 0u, ledcube::Transition::kWipeAlongX, 5u},
     {45u, 12u, 0u, ledcube::Transition::kDissolve, 5u},
     {46u, 20u, 0u, ledcube::Transition::kWipeUp, 5u},
     {47u, 0u, 1u, ledcube::Transition::kDissolve, 5u},
     {48u, 15u, 0u, ledcube::Transition::kWipeAlongX, 5u},
     {49u, 16u, 0u, ledcube::Transition::kDissolve, 5u},
     {50u, 15u, 0u, ledcube::Transition::kWipeUp, 5u},
     {51u, 0u, 1u, ledcube::Transition::kDissolve, 5u},
     {52u, 15u, 0u, ledcube::Transition::kWipeAlongY, 5u},
     {53u, 18u, 0u, ledcube::Transition::kDissolve, 5u}}};

// Timer1 calls its Update() 800 times a second from Start() on, a layer each:
// 100 frames a second.
ledcube::LedCube<kDataPin, kClockPin, kStoragePin, ledcube::Timer<1>> cube;
ledcube::Playlist<
    ledcube::TwistedPlane, ledcube::SpinningFrame, ledcube::WindingPlane,
    ledcube::TippingPlane, ledcube::FoldingPlane, ledcube::FillingPlanes,
    ledcube::FillingBox, ledcube::UnfoldingVoxel, ledcube::RisingPyramid,
    ledcube::Sparkle, ledcube::TogglingPoint, ledcube::Eraser,
    ledcube::PressedVoxels, ledcube::DroppingLayer, ledcube::SwingingBalls,
    ledcube::WanderingSphere, ledcube::LoopingBall, ledcube::CornerCubes,
    ledcube::NewtonsCradle, ledcube::Atom, ledcube::ChristmasTree,
    ledcube::SpinningSmiley, ledcube::CirclingArrow, ledcube::WanderingLine,
    ledcube::Ripples, ledcube::SidewaysWave, ledcube::LissajousTrail,
    ledcube::HilbertCurve, ledcube::Fireworks, ledcube::Snake,
    ledcube::Metaballs, ledcube::Starfield, ledcube::OrbitingBalls,
    ledcube::TwistingSurface, ledcube::SortedColumns, ledcube::Radar,
    ledcube::Bird, ledcube::Crystal, ledcube::Jellyfish, ledcube::Pipes,
    ledcube::LifeInSpace, ledcube::Plasma, ledcube::Gyroid, ledcube::Flower,
    ledcube::Sandpile, ledcube::TorusKnot, ledcube::WaterSurface, ledcube::Maze,
    ledcube::Snakes, ledcube::Tesseract, ledcube::BlackHole, ledcube::Volcano,
    ledcube::Aquarium, ledcube::MorphingSolids>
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
