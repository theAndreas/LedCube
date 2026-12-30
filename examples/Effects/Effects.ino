// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*
 * Every effect of the library one after another in a playlist, each after a
 * transition of its own, and from the first again after the last: for a board
 * of more flash than the Uno, as the Mega or the Black Pill. On the Uno,
 * examples/FewEffects plays some of them.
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
 * D51, D52 and D53 on the Mega, PA7, PA5 and PA4 on the Black Pill.
 */
constexpr uint8_t kDataPin{MOSI};   // SER, the serial input of the first
constexpr uint8_t kClockPin{SCK};   // SRCLK, the shift clock of every one
constexpr uint8_t kStoragePin{SS};  // RCLK, the storage clock of every one
// A pin left unconnected, whose noise seeds the effects of chance.
constexpr uint8_t kNoisePin{A0};

namespace {

/*
 * An entry for each effect, by its place in the playlist below: the seconds it
 * plays at most, 0 for no limit, how often it runs, 0 for as long as its
 * seconds, and the transition into it with its tenths of a second. Those that
 * run on and on play for 8 to 30 s, the others once to eight times.
 */
constexpr utl::array<ledcube::PlaylistEntry, 168> kShow PROGMEM{
    {{0u, 10u, 0u, ledcube::Transition::kDissolve, 10u},
     {1u, 0u, 2u, ledcube::Transition::kWipeDown, 5u},
     {2u, 0u, 4u, ledcube::Transition::kDissolve, 5u},
     {3u, 0u, 3u, ledcube::Transition::kWipeAlongX, 5u},
     {4u, 10u, 0u, ledcube::Transition::kWipeUp, 8u},
     {5u, 8u, 0u, ledcube::Transition::kDissolve, 8u},
     {6u, 8u, 0u, ledcube::Transition::kWipeAlongY, 5u},
     {7u, 0u, 1u, ledcube::Transition::kDissolve, 10u},
     {8u, 0u, 1u, ledcube::Transition::kWipeDown, 5u},
     {9u, 0u, 4u, ledcube::Transition::kGrow, 8u},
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
     {20u, 0u, 1u, ledcube::Transition::kSweep, 8u},
     {21u, 0u, 2u, ledcube::Transition::kWipeAlongX, 5u},
     {22u, 0u, 4u, ledcube::Transition::kDissolve, 5u},
     {23u, 8u, 0u, ledcube::Transition::kWipeUp, 5u},
     {24u, 10u, 0u, ledcube::Transition::kWipeDown, 5u},
     {25u, 0u, 1u, ledcube::Transition::kPour, 8u},
     {26u, 0u, 1u, ledcube::Transition::kWipeAlongX, 5u},
     {27u, 10u, 0u, ledcube::Transition::kWipeUp, 5u},
     {28u, 0u, 1u, ledcube::Transition::kWipeDown, 5u},
     {29u, 10u, 0u, ledcube::Transition::kDissolve, 5u},
     {30u, 0u, 1u, ledcube::Transition::kWipeAslant, 8u},
     {31u, 10u, 0u, ledcube::Transition::kWipeUp, 5u},
     {32u, 10u, 0u, ledcube::Transition::kDissolve, 5u},
     {33u, 10u, 0u, ledcube::Transition::kWipeAlongY, 5u},
     {34u, 10u, 0u, ledcube::Transition::kWipeAlongX, 5u},
     {35u, 0u, 2u, ledcube::Transition::kBlocks, 8u},
     {36u, 60u, 1u, ledcube::Transition::kDissolve, 5u},
     {37u, 8u, 0u, ledcube::Transition::kShrink, 8u},
     {38u, 8u, 0u, ledcube::Transition::kDissolve, 5u},
     {39u, 8u, 0u, ledcube::Transition::kWipeUp, 5u},
     {40u, 0u, 1u, ledcube::Transition::kGrow, 8u},
     {41u, 8u, 0u, ledcube::Transition::kWipeAlongX, 5u},
     {42u, 0u, 2u, ledcube::Transition::kDissolve, 5u},
     {43u, 0u, 1u, ledcube::Transition::kWipeDown, 5u},
     {44u, 0u, 4u, ledcube::Transition::kSweep, 8u},
     {45u, 0u, 2u, ledcube::Transition::kWipeAlongY, 5u},
     {46u, 0u, 3u, ledcube::Transition::kDissolve, 5u},
     {47u, 0u, 2u, ledcube::Transition::kWipeUp, 5u},
     {48u, 15u, 0u, ledcube::Transition::kPour, 8u},
     {49u, 0u, 1u, ledcube::Transition::kWipeAlongX, 5u},
     {50u, 0u, 3u, ledcube::Transition::kDissolve, 5u},
     {51u, 0u, 2u, ledcube::Transition::kWipeDown, 5u},
     {52u, 8u, 0u, ledcube::Transition::kWipeAslant, 8u},
     {53u, 10u, 0u, ledcube::Transition::kWipeAlongY, 5u},
     {54u, 8u, 0u, ledcube::Transition::kDissolve, 5u},
     {55u, 0u, 3u, ledcube::Transition::kWipeUp, 5u},
     {56u, 0u, 8u, ledcube::Transition::kBlocks, 8u},
     {57u, 8u, 0u, ledcube::Transition::kWipeAlongX, 5u},
     {58u, 10u, 0u, ledcube::Transition::kDissolve, 5u},
     {59u, 10u, 0u, ledcube::Transition::kWipeDown, 5u},
     {60u, 8u, 0u, ledcube::Transition::kShrink, 8u},
     {61u, 10u, 0u, ledcube::Transition::kWipeAlongY, 5u},
     {62u, 10u, 0u, ledcube::Transition::kDissolve, 5u},
     {63u, 8u, 0u, ledcube::Transition::kWipeUp, 5u},
     {64u, 10u, 0u, ledcube::Transition::kGrow, 8u},
     {65u, 0u, 1u, ledcube::Transition::kWipeAlongX, 5u},
     {66u, 0u, 6u, ledcube::Transition::kDissolve, 5u},
     {67u, 15u, 0u, ledcube::Transition::kWipeUp, 5u},
     {68u, 15u, 0u, ledcube::Transition::kSweep, 8u},
     {69u, 10u, 0u, ledcube::Transition::kDissolve, 5u},
     {70u, 10u, 0u, ledcube::Transition::kWipeAlongX, 5u},
     {71u, 10u, 0u, ledcube::Transition::kPour, 8u},
     {72u, 0u, 2u, ledcube::Transition::kWipeUp, 5u},
     {73u, 12u, 0u, ledcube::Transition::kDissolve, 5u},
     {74u, 12u, 0u, ledcube::Transition::kWipeAslant, 8u},
     {75u, 0u, 1u, ledcube::Transition::kWipeAlongY, 5u},
     {76u, 0u, 2u, ledcube::Transition::kDissolve, 5u},
     {77u, 0u, 1u, ledcube::Transition::kWipeUp, 5u},
     {78u, 20u, 0u, ledcube::Transition::kBlocks, 8u},
     {79u, 12u, 0u, ledcube::Transition::kDissolve, 5u},
     {80u, 12u, 0u, ledcube::Transition::kWipeUp, 5u},
     {81u, 0u, 1u, ledcube::Transition::kShrink, 8u},
     {82u, 20u, 0u, ledcube::Transition::kWipeAlongX, 5u},
     {83u, 12u, 0u, ledcube::Transition::kDissolve, 5u},
     {84u, 20u, 0u, ledcube::Transition::kWipeUp, 5u},
     {85u, 0u, 1u, ledcube::Transition::kGrow, 8u},
     {86u, 15u, 0u, ledcube::Transition::kWipeAlongX, 5u},
     {87u, 16u, 0u, ledcube::Transition::kDissolve, 5u},
     {88u, 15u, 0u, ledcube::Transition::kWipeUp, 5u},
     {89u, 0u, 1u, ledcube::Transition::kSweep, 8u},
     {90u, 15u, 0u, ledcube::Transition::kWipeAlongY, 5u},
     {91u, 18u, 0u, ledcube::Transition::kDissolve, 5u},
     {92u, 20u, 0u, ledcube::Transition::kPour, 8u},
     {93u, 15u, 0u, ledcube::Transition::kWipeUp, 5u},
     {94u, 0u, 2u, ledcube::Transition::kDissolve, 5u},
     {95u, 12u, 0u, ledcube::Transition::kWipeAlongX, 5u},
     {96u, 15u, 0u, ledcube::Transition::kWipeAslant, 8u},
     {97u, 0u, 2u, ledcube::Transition::kWipeDown, 5u},
     {98u, 0u, 1u, ledcube::Transition::kDissolve, 5u},
     {99u, 20u, 0u, ledcube::Transition::kWipeUp, 5u},
     {100u, 15u, 0u, ledcube::Transition::kBlocks, 8u},
     {101u, 20u, 0u, ledcube::Transition::kWipeAlongY, 5u},
     {102u, 20u, 0u, ledcube::Transition::kDissolve, 5u},
     {103u, 30u, 0u, ledcube::Transition::kShrink, 8u},
     {104u, 20u, 0u, ledcube::Transition::kWipeUp, 5u},
     {105u, 0u, 1u, ledcube::Transition::kDissolve, 5u},
     {106u, 20u, 0u, ledcube::Transition::kGrow, 8u},
     {107u, 30u, 0u, ledcube::Transition::kWipeUp, 5u},
     {108u, 0u, 1u, ledcube::Transition::kDissolve, 5u},
     {109u, 20u, 0u, ledcube::Transition::kWipeAlongX, 5u},
     {110u, 15u, 0u, ledcube::Transition::kSweep, 8u},
     {111u, 30u, 0u, ledcube::Transition::kDissolve, 5u},
     {112u, 12u, 0u, ledcube::Transition::kWipeUp, 5u},
     {113u, 20u, 0u, ledcube::Transition::kPour, 8u},
     {114u, 16u, 0u, ledcube::Transition::kWipeAlongX, 5u},
     {115u, 11u, 0u, ledcube::Transition::kDissolve, 5u},
     {116u, 20u, 0u, ledcube::Transition::kWipeAslant, 8u},
     {117u, 15u, 0u, ledcube::Transition::kWipeDown, 5u},
     {118u, 12u, 0u, ledcube::Transition::kWipeUp, 5u},
     {119u, 10u, 0u, ledcube::Transition::kDissolve, 5u},
     {120u, 14u, 0u, ledcube::Transition::kWipeAlongX, 5u},
     {121u, 16u, 0u, ledcube::Transition::kBlocks, 8u},
     {122u, 12u, 0u, ledcube::Transition::kDissolve, 5u},
     {123u, 10u, 0u, ledcube::Transition::kWipeAlongX, 5u},
     {124u, 24u, 0u, ledcube::Transition::kWipeUp, 5u},
     {125u, 16u, 0u, ledcube::Transition::kShrink, 8u},
     {126u, 11u, 0u, ledcube::Transition::kDissolve, 5u},
     {127u, 16u, 0u, ledcube::Transition::kWipeDown, 5u},
     {128u, 10u, 0u, ledcube::Transition::kWipeUp, 5u},
     {129u, 27u, 0u, ledcube::Transition::kGrow, 8u},
     {130u, 11u, 0u, ledcube::Transition::kDissolve, 5u},
     {131u, 11u, 0u, ledcube::Transition::kWipeUp, 5u},
     {132u, 10u, 0u, ledcube::Transition::kWipeAlongX, 5u},
     {133u, 13u, 0u, ledcube::Transition::kSweep, 8u},
     {134u, 10u, 0u, ledcube::Transition::kWipeDown, 5u},
     {135u, 13u, 0u, ledcube::Transition::kDissolve, 5u},
     {136u, 24u, 0u, ledcube::Transition::kWipeUp, 5u},
     {137u, 20u, 0u, ledcube::Transition::kPour, 8u},
     {138u, 21u, 0u, ledcube::Transition::kWipeUp, 5u},
     {139u, 16u, 0u, ledcube::Transition::kDissolve, 5u},
     {140u, 12u, 0u, ledcube::Transition::kWipeDown, 5u},
     {141u, 18u, 0u, ledcube::Transition::kWipeAlongX, 5u},
     {142u, 21u, 0u, ledcube::Transition::kWipeUp, 5u},
     {143u, 21u, 0u, ledcube::Transition::kWipeDown, 5u},
     {144u, 20u, 0u, ledcube::Transition::kWipeAslant, 8u},
     {145u, 16u, 0u, ledcube::Transition::kWipeAlongX, 5u},
     {146u, 21u, 0u, ledcube::Transition::kWipeUp, 5u},
     {147u, 21u, 0u, ledcube::Transition::kDissolve, 5u},
     {148u, 21u, 0u, ledcube::Transition::kWipeDown, 5u},
     {149u, 21u, 0u, ledcube::Transition::kWipeUp, 5u},
     {150u, 19u, 0u, ledcube::Transition::kWipeDown, 5u},
     {151u, 21u, 0u, ledcube::Transition::kWipeUp, 5u},
     {152u, 21u, 0u, ledcube::Transition::kBlocks, 8u},
     {153u, 21u, 0u, ledcube::Transition::kWipeDown, 5u},
     {154u, 21u, 0u, ledcube::Transition::kWipeDown, 5u},
     {155u, 21u, 0u, ledcube::Transition::kWipeUp, 5u},
     {156u, 21u, 0u, ledcube::Transition::kDissolve, 5u},
     {157u, 21u, 0u, ledcube::Transition::kWipeDown, 5u},
     {158u, 21u, 0u, ledcube::Transition::kWipeDown, 5u},
     {159u, 21u, 0u, ledcube::Transition::kWipeUp, 5u},
     {160u, 21u, 0u, ledcube::Transition::kShrink, 8u},
     {161u, 21u, 0u, ledcube::Transition::kWipeDown, 5u},
     {162u, 21u, 0u, ledcube::Transition::kWipeDown, 5u},
     {163u, 21u, 0u, ledcube::Transition::kWipeUp, 5u},
     {164u, 11u, 0u, ledcube::Transition::kDissolve, 10u},
     {165u, 20u, 0u, ledcube::Transition::kWipeUp, 5u},
     {166u, 15u, 0u, ledcube::Transition::kDissolve, 5u},
     {167u, 19u, 0u, ledcube::Transition::kGrow, 8u}}};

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
    ledcube::Pong, ledcube::SpinningSlab, ledcube::TwistedPlane,
    ledcube::SpinningFrame, ledcube::WindingPlane, ledcube::TippingPlane,
    ledcube::FoldingPlane, ledcube::FillingPlanes, ledcube::FillingBox,
    ledcube::UnfoldingVoxel, ledcube::RisingPyramid, ledcube::Sparkle,
    ledcube::TogglingPoint, ledcube::Eraser, ledcube::PressedVoxels,
    ledcube::DroppingLayer, ledcube::SwingingBalls, ledcube::WanderingSphere,
    ledcube::LoopingBall, ledcube::CornerCubes, ledcube::NewtonsCradle,
    ledcube::Atom, ledcube::ChristmasTree, ledcube::SpinningSmiley,
    ledcube::CirclingArrow, ledcube::WanderingLine, ledcube::Ripples,
    ledcube::SidewaysWave, ledcube::LissajousTrail, ledcube::HilbertCurve,
    ledcube::Fireworks, ledcube::Snake, ledcube::Metaballs, ledcube::Starfield,
    ledcube::OrbitingBalls, ledcube::TwistingSurface, ledcube::SortedColumns,
    ledcube::Radar, ledcube::Bird, ledcube::Crystal, ledcube::Jellyfish,
    ledcube::Pipes, ledcube::LifeInSpace, ledcube::Plasma, ledcube::Gyroid,
    ledcube::Flower, ledcube::Sandpile, ledcube::TorusKnot,
    ledcube::WaterSurface, ledcube::Maze, ledcube::Snakes, ledcube::Tesseract,
    ledcube::BlackHole, ledcube::Volcano, ledcube::Aquarium,
    ledcube::MorphingSolids, ledcube::MarbleRun, ledcube::RollerCoaster,
    ledcube::Dominoes, ledcube::BeatingHeart, ledcube::Tunnel,
    ledcube::SpaceInvaders, ledcube::LangtonsAnt, ledcube::Butterfly,
    ledcube::Galaxy, ledcube::LorenzAttractor, ledcube::SloshingWater,
    ledcube::Fireflies, ledcube::DoublePendulum, ledcube::RocketLaunch,
    ledcube::SpinningTop, ledcube::ForestFire, ledcube::Dandelion,
    ledcube::FerrisWheel, ledcube::MoebiusStrip, ledcube::IsingModel,
    ledcube::RollingCube, ledcube::VibratingPlate, ledcube::Inchworm,
    ledcube::Dna, ledcube::WindTurbine, ledcube::Carousel, ledcube::Spring,
    ledcube::Umbrella, ledcube::Sailboat, ledcube::HotAirBalloon,
    ledcube::Lighthouse, ledcube::Flag, ledcube::Crane, ledcube::Candle,
    ledcube::Saturn, ledcube::Spider, ledcube::Trampoline, ledcube::Seasons,
    ledcube::Gyroscope, ledcube::Pumpjack, ledcube::Staircase, ledcube::Kite,
    ledcube::WaterWheel, ledcube::Slinky, ledcube::HanoiTowers,
    ledcube::MoonPhases, ledcube::Helicopter, ledcube::NorthernLights,
    ledcube::YoYo, ledcube::Metronome, ledcube::Submarine, ledcube::Well,
    ledcube::Frog, ledcube::MengerSponge, ledcube::Drawbridge,
    ledcube::SolarEclipse, ledcube::Whale, ledcube::LavaLamp, ledcube::Octopus,
    ledcube::Lift, ledcube::Popcorn, ledcube::Parachutist, ledcube::Seesaw,
    ledcube::Chick, ledcube::Mushroom, ledcube::Snail, ledcube::ConveyorBelt,
    ledcube::DripstoneCave, ledcube::KnightsTour, ledcube::EightQueens,
    ledcube::Percolation, ledcube::Caterpillar, ledcube::ShadowLetters,
    ledcube::MeltingCrystal, ledcube::PlasmaBall, ledcube::CellDivision>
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
