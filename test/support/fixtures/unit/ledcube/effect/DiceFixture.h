// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/DiceTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_DICEFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_DICEFIXTURE_H_

#include <Utl.h>
#include <gtest/gtest.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/attributes.h>
#include <utl/bit.h>

#include <algorithm>
#include <initializer_list>
#include <string>

#include "ledcube/Frame.h"
#include "ledcube/effect/Dice.h"
#include "ledcube/effect/random.h"
#include "ledcube/graphics/point.h"
#include "ledcube/graphics/transform.h"
#include "test/support/frames.h"

namespace ledcube {

// The voxels of the edges of a face, lit on each face of the die.
constexpr uint8_t kDiceFaceEdges{28u};
// The voxels of a pip.
constexpr uint8_t kDicePipVoxels{4u};

// Each test of Dice seeds the effects with 1.
class DiceTest : public ::testing::Test {
 protected:
  void SetUp() override { SeedEffects(1u); }
};

// The voxels lit in `plane` of `frame`.
inline uint8_t CountLitIn(Frame const& frame, Plane plane) {
  uint8_t lit{0u};
  for (uint8_t u{0u}; u < kLedsPerSide; u++) {
    for (uint8_t v{0u}; v < kLedsPerSide; v++) {
      internal::Point const point{internal::ToCube(
          plane.axis, internal::PlaneVoxel{u, v}, plane.index)};
      lit =
          static_cast<uint8_t>(lit + (internal::IsLit(frame, point) ? 1u : 0u));
    }
  }
  return lit;
}

// The number whose pips `face` of `frame` shows, beside the face's edges.
inline uint8_t NumberOn(Frame const& frame, Plane face) {
  return static_cast<uint8_t>((CountLitIn(frame, face) - kDiceFaceEdges) /
                              kDicePipVoxels);
}

// A face of the die and the number it shows at the start.
struct DiceFace {
  Plane face;
  uint8_t number;
};

class DiceFaceTest : public ::testing::TestWithParam<DiceFace> {};

inline std::string DiceFaceName(
    ::testing::TestParamInfo<DiceFace> const& info) {
  constexpr utl::array<char const*, 3u> kNames{{"X", "Y", "Z"}};
  return kNames[static_cast<uint8_t>(info.param.face.axis)] +
         std::to_string(info.param.face.index);
}

// A number and the front face with its pips alone, as FrontFaceOf() shows it.
struct DicePips {
  uint8_t number;
  FacePicture face;
};

class DicePipsTest : public ::testing::TestWithParam<DicePips> {};

inline std::string DicePipsName(
    ::testing::TestParamInfo<DicePips> const& info) {
  return "Number" + std::to_string(info.param.number);
}

// The front face of a frame with the pips of `number` drawn on it alone.
inline FacePicture PipsOnTheFront(uint8_t number) {
  Frame frame;
  internal::DrawPips(frame, Plane{Axis::kX, 0u}, number);
  return FrontFaceOf(frame);
}

// The turns of `throws` throws drawn: each count drawn, as its bit.
inline uint32_t TurnsDrawnOf(uint16_t throws) {
  uint32_t drawn{0u};
  for (uint16_t i{0u}; i < throws; i++) {
    drawn = utl::Bit<uint32_t>::SetBit(drawn, internal::TurnsOfChance());
  }
  return drawn;
}

/*
 * The quarter turns of `tumbles` tumbles of a die: each made, as bit 2 * axis
 * + direction, 0 clockwise; and the tumbles that no quarter turn about x or y
 * made.
 */
struct DiceTumbles {
  uint8_t made;
  uint16_t astray;
};

// Tumbles `die` by chance, and returns the quarter turns that make it of the
// die before, each as bit 2 * axis + direction, 0 clockwise.
inline uint8_t TumbleOf(Frame& die) {
  Frame const before{die};
  internal::TumbleOfChance(die);
  uint8_t turns{0u};
  for (Axis const axis : {Axis::kX, Axis::kY, Axis::kZ}) {
    for (RotationDirection const direction :
         {RotationDirection::kClockwise,
          RotationDirection::kCounterclockwise}) {
      Frame turned{before};
      utl::Discard(Rotate(turned, axis, direction));
      bool const counterclockwise{direction ==
                                  RotationDirection::kCounterclockwise};
      auto const bit{static_cast<uint8_t>((2u * static_cast<uint8_t>(axis)) +
                                          (counterclockwise ? 1u : 0u))};
      turns = utl::Bit<uint8_t>::WriteBit(turns, bit,
                                          CountDiffering(turned, die) == 0u);
    }
  }
  return turns;
}

inline DiceTumbles TumblesOf(uint16_t tumbles) {
  DiceTumbles result{0u, 0u};
  Frame die{internal::NewDie()};
  for (uint16_t i{0u}; i < tumbles; i++) {
    uint8_t const turns{TumbleOf(die)};
    result.made = utl::Bit<uint8_t>::Combine(result.made, turns);
    result.astray =
        static_cast<uint16_t>(result.astray + ((turns == 0u) ? 1u : 0u));
  }
  return result;
}

// What `dice` draws after `steps` steps more.
inline Frame DrawnAfter(Dice& dice, uint16_t steps) {
  for (uint16_t i{0u}; i < steps; i++) {
    dice.Step();
  }
  Frame frame;
  dice.Draw(frame);
  return frame;
}

/*
 * A throw of a Dice from its first step until it is done: its steps; the
 * turns, the steps at which the die changed, that came after another pause
 * than a step longer than the one before; the fewest and the most voxels lit
 * after a turn; the steps from the last turn until it was done; and the
 * number on top.
 */
struct DiceThrow {
  uint16_t steps;
  uint8_t wrong_pauses;
  uint16_t fewest_lit;
  uint16_t most_lit;
  uint16_t rest;
  uint8_t top;
};

// The steps after which a throw that is not done is given up, and more voxels
// than the cube has, as a start of the fewest lit.
constexpr uint16_t kDiceMostSteps{1000u};
constexpr uint16_t kDiceMoreThanLit{1000u};

// The steps the first pause of a throw should take: a type of its own, as it
// and the count of throws would swap unnoticed (FN-16).
struct DiceFirstPause {
  uint8_t steps;
};

// A throw of `dice`, whose first pause should take `first_pause`.
inline DiceThrow ThrowOf(Dice& dice, DiceFirstPause first_pause) {
  DiceThrow result{1u, 0u, kDiceMoreThanLit, 0u, 0u, 0u};
  Frame before{DrawnAfter(dice, 1u)};
  uint16_t since{0u};
  uint16_t pause{first_pause.steps};
  while (!dice.IsDone() && (result.steps < kDiceMostSteps)) {
    Frame const now{DrawnAfter(dice, 1u)};
    result.steps++;
    since++;
    if (CountDiffering(now, before) != 0u) {
      result.wrong_pauses = static_cast<uint8_t>(result.wrong_pauses +
                                                 ((since != pause) ? 1u : 0u));
      uint16_t const lit{CountLit(now)};
      result.fewest_lit = (lit < result.fewest_lit) ? lit : result.fewest_lit;
      result.most_lit = (lit > result.most_lit) ? lit : result.most_lit;
      pause++;
      since = 0u;
    }
    before = now;
  }
  result.rest = since;
  result.top = NumberOn(before, Plane{Axis::kZ, kLastCoordinate});
  return result;
}

/*
 * `throws` throws of a new Dice each, its first pause expected to take
 * `first_pause`: the fewest and the most steps of one; the throws with
 * a pause not as it should be; the fewest and the most voxels lit after a
 * turn; the shortest and the longest rest; and how often each number came
 * up, at its index.
 */
struct DiceThrows {
  uint16_t fewest_steps;
  uint16_t most_steps;
  uint16_t wrong_pauses;
  uint16_t fewest_lit;
  uint16_t most_lit;
  uint16_t shortest_rest;
  uint16_t longest_rest;
  utl::array<uint16_t, 7u> tops;
};

inline DiceThrows ThrowsOf(uint16_t throws, DiceFirstPause first_pause) {
  DiceThrows result{kDiceMostSteps, 0u, 0u, kDiceMoreThanLit, 0u,
                    kDiceMostSteps, 0u, {}};
  for (uint16_t i{0u}; i < throws; i++) {
    Dice dice;
    DiceThrow const one{ThrowOf(dice, first_pause)};
    result.fewest_steps = std::min(one.steps, result.fewest_steps);
    result.most_steps = std::max(one.steps, result.most_steps);
    result.wrong_pauses = static_cast<uint16_t>(
        result.wrong_pauses + ((one.wrong_pauses != 0u) ? 1u : 0u));
    result.fewest_lit = std::min(one.fewest_lit, result.fewest_lit);
    result.most_lit = std::max(one.most_lit, result.most_lit);
    result.shortest_rest = std::min(one.rest, result.shortest_rest);
    result.longest_rest = std::max(one.rest, result.longest_rest);
    if (one.top < result.tops.size()) {
      result.tops[one.top]++;
    }
  }
  return result;
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_DICEFIXTURE_H_
