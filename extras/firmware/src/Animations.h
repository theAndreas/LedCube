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
#include <utl/string_view.h>

#include "LedCube.h"
#include "Settings.h"
#include "ledcube/animation/Transition.h"
#include "ledcube/attributes.h"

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
  LEDCUBE_NODISCARD bool IsDone() const { return text_.IsDone(); }
  LEDCUBE_NODISCARD uint16_t GetMillisecondsPerStep() const {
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

/*
 * The animations, the effects by their numbers first, then the texts by their
 * kinds, then the clocks, as `List<...>`: a Playlist and a Player of them, as
 * a type of the tests.
 */
template <template <typename...> class List>
using WithAnimations =
    List<Paced<ledcube::SineWave, 0u>, Paced<ledcube::BouncingPlane, 1u>,
         Paced<ledcube::PulsingCube, 2u>, Paced<ledcube::PulsingSphere, 3u>,
         Paced<ledcube::CosineSurface, 4u>, Paced<ledcube::SpinningPlane, 5u>,
         Paced<ledcube::Helix, 6u>, Paced<ledcube::PendulumWave, 7u>,
         Paced<ledcube::BouncingBall, 8u>, Paced<ledcube::Heartbeat, 9u>,
         Paced<ledcube::Rain, 10u>, Paced<ledcube::RandomFill, 11u>,
         Paced<ledcube::Lightning, 12u>, Paced<ledcube::Splash, 13u>,
         Paced<ledcube::DigitalRain, 14u>, Paced<ledcube::UpAndDown, 15u>,
         Paced<ledcube::Hourglass, 16u>, Paced<ledcube::Equalizer, 17u>,
         Paced<ledcube::FallingBlocks, 18u>, Paced<ledcube::GrowingBox, 19u>,
         Paced<ledcube::BouncingBox, 20u>, Paced<ledcube::DiagonalPlane, 21u>,
         Paced<ledcube::NestedCubes, 22u>, Paced<ledcube::Tornado, 23u>,
         Paced<ledcube::Fire, 24u>, Paced<ledcube::BitPatterns, 25u>,
         Paced<ledcube::TurningWireframe, 26u>, Paced<ledcube::Fountain, 27u>,
         Paced<ledcube::SettlingSnow, 28u>, Paced<ledcube::Bubbles, 29u>,
         Paced<ledcube::SlidingCubes, 30u>, Paced<ledcube::LifeHistory, 31u>,
         Paced<ledcube::TurningSlices, 32u>, Paced<ledcube::Swarm, 33u>,
         Paced<ledcube::SoundWave, 34u>, Paced<ledcube::Dice, 35u>,
         Paced<ledcube::Pong, 36u>, Paced<ledcube::SpinningSlab, 37u>,
         Scrolling, Flying, Circling, Turning, Arriving, Clock, Time>;

/*
 * The show of examples/Effects, each effect after a dissolve or a wipe of
 * half a second to a second, or a cut into what starts dark, after every
 * eighth effect one of the texts once, and the two clocks at the end.
 */
inline constexpr utl::array<ledcube::PlaylistEntry, 45> kShow PROGMEM{
    {{0u, 10u, 0u, ledcube::Transition::kDissolve, 10u},
     {1u, 0u, 2u, ledcube::Transition::kWipeDown, 5u},
     {2u, 0u, 4u, ledcube::Transition::kDissolve, 5u},
     {3u, 0u, 3u, ledcube::Transition::kWipeAlongX, 5u},
     {4u, 10u, 0u, ledcube::Transition::kWipeUp, 8u},
     {5u, 8u, 0u, ledcube::Transition::kDissolve, 8u},
     {6u, 8u, 0u, ledcube::Transition::kWipeAlongY, 5u},
     {7u, 0u, 1u, ledcube::Transition::kDissolve, 10u},
     {38u, 0u, 1u, ledcube::Transition::kDissolve, 5u},
     {8u, 0u, 1u, ledcube::Transition::kWipeDown, 5u},
     {9u, 0u, 4u, ledcube::Transition::kDissolve, 5u},
     {10u, 10u, 0u, ledcube::Transition::kWipeDown, 5u},
     {11u, 0u, 1u, ledcube::Transition::kCut, 0u},
     {12u, 0u, 4u, ledcube::Transition::kCut, 0u},
     {13u, 0u, 3u, ledcube::Transition::kWipeDown, 5u},
     {14u, 10u, 0u, ledcube::Transition::kDissolve, 8u},
     {15u, 0u, 1u, ledcube::Transition::kDissolve, 5u},
     {39u, 0u, 1u, ledcube::Transition::kDissolve, 5u},
     {16u, 0u, 2u, ledcube::Transition::kWipeDown, 5u},
     {17u, 10u, 0u, ledcube::Transition::kWipeUp, 5u},
     {18u, 20u, 0u, ledcube::Transition::kWipeDown, 5u},
     {19u, 0u, 3u, ledcube::Transition::kCut, 0u},
     {20u, 0u, 1u, ledcube::Transition::kDissolve, 5u},
     {21u, 0u, 2u, ledcube::Transition::kWipeAlongX, 5u},
     {22u, 0u, 4u, ledcube::Transition::kDissolve, 5u},
     {23u, 8u, 0u, ledcube::Transition::kWipeUp, 5u},
     {40u, 0u, 1u, ledcube::Transition::kDissolve, 5u},
     {24u, 10u, 0u, ledcube::Transition::kWipeDown, 5u},
     {25u, 0u, 1u, ledcube::Transition::kDissolve, 5u},
     {26u, 0u, 1u, ledcube::Transition::kWipeAlongX, 5u},
     {27u, 10u, 0u, ledcube::Transition::kWipeUp, 5u},
     {28u, 0u, 1u, ledcube::Transition::kWipeDown, 5u},
     {29u, 10u, 0u, ledcube::Transition::kDissolve, 5u},
     {30u, 0u, 1u, ledcube::Transition::kDissolve, 5u},
     {31u, 10u, 0u, ledcube::Transition::kWipeUp, 5u},
     {41u, 0u, 1u, ledcube::Transition::kDissolve, 5u},
     {32u, 10u, 0u, ledcube::Transition::kDissolve, 5u},
     {33u, 10u, 0u, ledcube::Transition::kWipeAlongY, 5u},
     {34u, 10u, 0u, ledcube::Transition::kWipeAlongX, 5u},
     {35u, 0u, 2u, ledcube::Transition::kDissolve, 5u},
     {36u, 60u, 1u, ledcube::Transition::kDissolve, 5u},
     {37u, 8u, 0u, ledcube::Transition::kDissolve, 5u},
     {42u, 0u, 1u, ledcube::Transition::kDissolve, 5u},
     {43u, 0u, 1u, ledcube::Transition::kDissolve, 5u},
     {44u, 0u, 1u, ledcube::Transition::kDissolve, 5u}}};

}  // namespace firmware

#endif  // LEDCUBE_EXTRAS_FIRMWARE_SRC_ANIMATIONS_H_
