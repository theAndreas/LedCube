// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// The animations of the firmware: the library's effects, texts and clocks,
// each made by its default constructor with what the settings hold.

#ifndef LEDCUBE_EXTRAS_FIRMWARE_SRC_ANIMATIONS_H_
#define LEDCUBE_EXTRAS_FIRMWARE_SRC_ANIMATIONS_H_

#include <Utl.h>
#include <avr/pgmspace.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/attributes.h>
#include <utl/string_view.h>

#include "LedCube.h"
#include "Settings.h"
#include "ledcube/animation/Transition.h"

namespace firmware {

/*
 * An effect at the time of a step the settings hold for its number, as a
 * Playlist and a Player make it by a default constructor.
 */
template <typename Effect, uint8_t Number>
class Paced : public Effect {
 public:
  using Base = Effect;

  Paced() : Effect{TheSettings().effect_speeds[Number]} {}
};

/*
 * A text of the settings in a kind, at the time of a step the settings hold
 * for the kind. It runs a copy of the text, made when it starts, as a text in
 * RAM has to stay as it is while it runs, and a message may write the text
 * meanwhile; so it is neither copied nor moved, which would leave the view of
 * the copy behind.
 */
template <typename RamText, uint8_t Kind>
class ShownText {
 public:
  ShownText()
      : copy_{TheSettings().text},
        text_{utl::string_view{copy_.data(), TheSettings().text_length},
              TheSettings().text_speeds[Kind]} {}
  ShownText(ShownText const&) = delete;
  ShownText& operator=(ShownText const&) & = delete;
  ShownText(ShownText&&) noexcept = delete;
  ShownText& operator=(ShownText&&) & noexcept = delete;
  ~ShownText() = default;

  void Step() { text_.Step(); }
  void Draw(ledcube::Frame& frame) const { text_.Draw(frame); }
  UTL_NODISCARD bool IsDone() const { return text_.IsDone(); }
  UTL_NODISCARD uint16_t GetMillisecondsPerStep() const {
    return text_.GetMillisecondsPerStep();
  }

 private:
  utl::array<char, kTextCapacity> copy_;
  RamText text_;
};

using Scrolling = ShownText<ledcube::RamScrollingText, 0u>;
using Flying = ShownText<ledcube::RamFlyingText, 1u>;
using Circling = ShownText<ledcube::RamCirclingText, 2u>;
using Turning = ShownText<ledcube::RamTurningCharacters, 3u>;
using Arriving = ShownText<ledcube::RamArrivingText, 4u>;

// The time of a column of the time running round, as examples/CirclingTime
// runs it.
inline constexpr uint16_t kMillisecondsPerTimeColumn{80u};

// The analog clock at the time of day the settings hold.
class Clock : public ledcube::AnalogClock {
 public:
  Clock() : ledcube::AnalogClock{TheSettings().time} {}
};

// The time of day the settings hold, running round the cube.
class Time : public ledcube::CirclingTime {
 public:
  Time()
      : ledcube::CirclingTime{TheSettings().time, kMillisecondsPerTimeColumn} {}
};

// The number of the first text among the animations, after the effects.
inline constexpr uint8_t kFirstText{kEffects};

// Types gathered, as NumberEffects numbers the effects one by one.
template <typename... Types>
struct TypeList {};

/*
 * `List<...>` of each effect of `Effects` at the time of a step of its
 * number, its position from `Number` on, after the `Numbered` before it, and
 * then the animations Then<> is given: the numbers follow from the order, so
 * that none is written and none can be given twice. Each step a template of
 * its own, made when compiling, which takes no flash; at the end the number
 * is the count of the effects, kEffects.
 */
template <template <typename...> class List, uint8_t Number, typename Numbered,
          typename... Effects>
struct NumberEffects;

template <template <typename...> class List, uint8_t Number,
          typename... Numbered>
struct NumberEffects<List, Number, TypeList<Numbered...>> {
  static_assert(Number == kEffects,
                "NumberEffects: an effect for each number of a message");

  template <typename... Others>
  using Then = List<Numbered..., Others...>;
};

template <template <typename...> class List, uint8_t Number,
          typename... Numbered, typename Effect, typename... Effects>
struct NumberEffects<List, Number, TypeList<Numbered...>, Effect, Effects...>
    : NumberEffects<List, static_cast<uint8_t>(Number + 1u),
                    TypeList<Numbered..., Paced<Effect, Number>>, Effects...> {
};

/*
 * The animations, the effects by their numbers first, then the texts by their
 * kinds, then the clocks, as `List<...>`: a Playlist and a Player of them, as
 * a type of the tests.
 */
template <template <typename...> class List>
using WithAnimations = typename NumberEffects<
    List, 0u, TypeList<>, ledcube::SineWave, ledcube::BouncingPlane,
    ledcube::PulsingCube, ledcube::PulsingSphere, ledcube::CosineSurface,
    ledcube::SpinningPlane, ledcube::Helix, ledcube::PendulumWave,
    ledcube::BouncingBall, ledcube::Heartbeat, ledcube::Rain,
    ledcube::RandomFill, ledcube::Lightning, ledcube::Splash,
    ledcube::DigitalRain, ledcube::UpAndDown, ledcube::Hourglass,
    ledcube::Equalizer, ledcube::FallingBlocks, ledcube::GrowingBox,
    ledcube::BouncingBox, ledcube::DiagonalPlane, ledcube::NestedCubes,
    ledcube::Tornado, ledcube::Fire, ledcube::BitPatterns,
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
    ledcube::MeltingCrystal, ledcube::PlasmaBall, ledcube::CellDivision>::
    template Then<Scrolling, Flying, Circling, Turning, Arriving, Clock, Time>;

/*
 * The show: every effect, in the order of their numbers, after a transition of
 * half a second to a second, or a cut into what starts dark; after
 * the 18th, 36th, 54th, 72nd and last effect one of the texts once, and the two
 * clocks at the end.
 */
inline constexpr utl::array<ledcube::PlaylistEntry, 175> kShow PROGMEM{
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
     {168u, 0u, 1u, ledcube::Transition::kDissolve, 5u},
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
     {169u, 0u, 1u, ledcube::Transition::kDissolve, 5u},
     {36u, 60u, 1u, ledcube::Transition::kShrink, 8u},
     {37u, 8u, 0u, ledcube::Transition::kDissolve, 5u},
     {38u, 8u, 0u, ledcube::Transition::kDissolve, 5u},
     {39u, 8u, 0u, ledcube::Transition::kWipeUp, 5u},
     {40u, 0u, 1u, ledcube::Transition::kPour, 8u},
     {41u, 8u, 0u, ledcube::Transition::kWipeAlongX, 5u},
     {42u, 0u, 2u, ledcube::Transition::kDissolve, 5u},
     {43u, 0u, 1u, ledcube::Transition::kWipeDown, 5u},
     {44u, 0u, 4u, ledcube::Transition::kWipeAslant, 8u},
     {45u, 0u, 2u, ledcube::Transition::kWipeAlongY, 5u},
     {46u, 0u, 3u, ledcube::Transition::kDissolve, 5u},
     {47u, 0u, 2u, ledcube::Transition::kWipeUp, 5u},
     {48u, 15u, 0u, ledcube::Transition::kBlocks, 8u},
     {49u, 0u, 1u, ledcube::Transition::kWipeAlongX, 5u},
     {50u, 0u, 3u, ledcube::Transition::kDissolve, 5u},
     {51u, 0u, 2u, ledcube::Transition::kWipeDown, 5u},
     {52u, 8u, 0u, ledcube::Transition::kShrink, 8u},
     {53u, 10u, 0u, ledcube::Transition::kWipeAlongY, 5u},
     {170u, 0u, 1u, ledcube::Transition::kDissolve, 5u},
     {54u, 8u, 0u, ledcube::Transition::kDissolve, 5u},
     {55u, 0u, 3u, ledcube::Transition::kWipeUp, 5u},
     {56u, 0u, 8u, ledcube::Transition::kDissolve, 5u},
     {57u, 8u, 0u, ledcube::Transition::kWipeAlongX, 5u},
     {58u, 10u, 0u, ledcube::Transition::kDissolve, 5u},
     {59u, 10u, 0u, ledcube::Transition::kWipeDown, 5u},
     {60u, 8u, 0u, ledcube::Transition::kDissolve, 5u},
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
     {71u, 10u, 0u, ledcube::Transition::kDissolve, 5u},
     {171u, 0u, 1u, ledcube::Transition::kPour, 8u},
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
     {167u, 19u, 0u, ledcube::Transition::kGrow, 8u},
     {172u, 0u, 1u, ledcube::Transition::kDissolve, 5u},
     {173u, 0u, 1u, ledcube::Transition::kDissolve, 5u},
     {174u, 0u, 1u, ledcube::Transition::kDissolve, 5u}}};

}  // namespace firmware

#endif  // LEDCUBE_EXTRAS_FIRMWARE_SRC_ANIMATIONS_H_
