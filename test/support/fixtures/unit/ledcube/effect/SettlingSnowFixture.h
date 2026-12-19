// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/SettlingSnowTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_SETTLINGSNOWFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_SETTLINGSNOWFIXTURE_H_

#include <Utl.h>
#include <gtest/gtest.h>
#include <stdint.h>
#include <utl/bit.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/SettlingSnow.h"
#include "ledcube/effect/random.h"
#include "test/support/frames.h"

namespace ledcube {

constexpr internal::Wind kWindToPlusX{internal::Wind::kPlusX};
constexpr internal::Wind kWindToMinusX{internal::Wind::kMinusX};
constexpr internal::Wind kWindToPlusY{internal::Wind::kPlusY};
constexpr internal::Wind kWindToMinusY{internal::Wind::kMinusY};

constexpr uint16_t kVoxelsOfTheCube{kLedsPerSide * kLedsPerSide * kLedsPerSide};

// The column of the voxels at `x` and `y`, as SnowPile counts them.
constexpr uint8_t ColumnOf(uint8_t x, uint8_t y) {
  return static_cast<uint8_t>(x + (kLedsPerSide * y));
}

// Flakes to lay on a column of a pile.
struct Flakes {
  uint8_t column;
  uint8_t count;
};

inline void HeapBy(internal::SnowPile& pile, Flakes flakes) {
  for (uint8_t i{0u}; i < flakes.count; i++) {
    pile.Heap(flakes.column);
  }
}

// A pile of which every column is full, but `column`, which is empty.
inline internal::SnowPile FullBut(uint8_t column) {
  internal::SnowPile pile{};
  for (uint8_t other{0u}; other < (kLedsPerSide * kLedsPerSide); other++) {
    if (other != column) {
      HeapBy(pile, Flakes{other, kLedsPerSide});
    }
  }
  return pile;
}

inline void StepBy(SettlingSnow& snow, uint16_t steps) {
  for (uint16_t i{0u}; i < steps; i++) {
    snow.Step();
  }
}

// Steps `snow` until it shows the cube lit in full, at most `limit` steps,
// and returns the steps it took, or `limit` where it never did.
inline uint16_t StepsUntilFull(SettlingSnow& snow, uint16_t limit) {
  Frame frame;
  for (uint16_t step{1u}; step <= limit; step++) {
    snow.Step();
    snow.Draw(frame);
    if (CountLit(frame) == kVoxelsOfTheCube) {
      return step;
    }
  }
  return limit;
}

// Steps `snow` until it shows the top layer dark, at most `limit` steps, and
// returns the steps it took, or `limit` where it never did.
inline uint16_t StepsUntilTopLayerDark(SettlingSnow& snow, uint16_t limit) {
  constexpr uint8_t kTopLayer{kLedsPerSide - 1u};
  Frame frame;
  for (uint16_t step{1u}; step <= limit; step++) {
    snow.Step();
    snow.Draw(frame);
    if (!utl::Bit<uint8_t>::ReadBit(LitLayers(frame), kTopLayer)) {
      return step;
    }
  }
  return limit;
}

// Whether each voxel of the bottom layer lit in `before` is lit in `after`
// too.
inline bool KeepsTheBottomLit(Frame const& before, Frame const& after) {
  for (uint8_t y{0u}; y < kLedsPerSide; y++) {
    uint8_t const lit_before{before.GetVoxelsX(y, 0u)};
    uint8_t const lit_after{after.GetVoxelsX(y, 0u)};
    uint8_t const kept{utl::Bit<uint8_t>::ReadBitGroup(lit_after, lit_before)};
    if (kept != lit_before) {
      return false;
    }
  }
  return true;
}

/*
 * Steps `snow` until it shows the cube lit in full, at most `limit` steps,
 * and returns whether a voxel of the bottom layer, once lit, was lit at each
 * step after.
 */
inline bool KeepsTheBottomLitUntilFull(SettlingSnow& snow, uint16_t limit) {
  Frame before;
  Frame after;
  for (uint16_t step{0u}; step < limit; step++) {
    snow.Draw(before);
    snow.Step();
    snow.Draw(after);
    if (!KeepsTheBottomLit(before, after)) {
      return false;
    }
    if (CountLit(after) == kVoxelsOfTheCube) {
      return true;
    }
  }
  return true;
}

// Steps `snow` `steps` times and returns whether it was done after any.
inline bool IsDoneWithin(SettlingSnow& snow, uint16_t steps) {
  for (uint16_t step{0u}; step < steps; step++) {
    snow.Step();
    if (snow.IsDone()) {
      return true;
    }
  }
  return false;
}

// A flake just above the cube, after the steps it waited there.
struct ComeIn {
  uint16_t steps_above;
  internal::Flake flake;
};

// Lets `flake`, just above the cube, fall on `pile` until it comes in, at
// most `limit` steps, with no wind.
inline ComeIn ComingIn(internal::Flake flake, internal::SnowPile& pile,
                       uint16_t limit) {
  ComeIn come_in{0u, flake};
  while ((come_in.flake.height == kLedsPerSide) &&
         (come_in.steps_above < limit)) {
    come_in.flake = internal::Fallen(come_in.flake, kWindToPlusX, false, pile);
    come_in.steps_above++;
  }
  return come_in;
}

// The heights and the columns that flakes came anew at, height h and column
// c as bit h and c.
struct CameAnew {
  uint16_t heights;
  uint64_t columns;
};

inline CameAnew ComingAnew(uint16_t times) {
  CameAnew anew{0u, 0u};
  for (uint16_t i{0u}; i < times; i++) {
    internal::Flake const flake{internal::Anew()};
    anew.heights = utl::Bit<uint16_t>::SetBit(anew.heights, flake.height);
    anew.columns = utl::Bit<uint64_t>::SetBit(anew.columns, flake.column);
  }
  return anew;
}

// How often a wind turned over a number of steps, and the directions it
// blew in, direction d as bit d.
struct Turns {
  uint16_t count;
  uint8_t directions;
};

// Turns a wind that blows toward +x `steps` times.
inline Turns TurningOver(uint16_t steps) {
  internal::Wind wind{kWindToPlusX};
  Turns turns{0u, utl::Bit<uint8_t>::ToMask(0u)};
  for (uint16_t step{0u}; step < steps; step++) {
    internal::Wind const turned{internal::Turned(wind)};
    if (turned != wind) {
      turns.count++;
    }
    auto const direction{static_cast<uint8_t>(turned)};
    turns.directions = utl::Bit<uint8_t>::SetBit(turns.directions, direction);
    wind = turned;
  }
  return turns;
}

// The highest a flake waits above the cube.
constexpr uint8_t kHighestAbove{11u};

// Flakes that all wait above the cube, as high as they can.
inline internal::SnowFlakes AllWaitingAbove() {
  internal::SnowFlakes flakes{};
  for (internal::Flake& flake : flakes) {
    flake = internal::Flake{0u, kHighestAbove};
  }
  return flakes;
}

// The 16 flakes in the top layer above the middle 4 x 4 columns, x and y 2
// to 5, as far from the walls as each can drift.
inline internal::SnowFlakes InTheOpen() {
  internal::SnowFlakes flakes{};
  for (uint8_t index{0u}; index < internal::SettlingSnowSettings::kSnowFlakes;
       index++) {
    auto const x{static_cast<uint8_t>(2u + (index % 4u))};
    auto const y{static_cast<uint8_t>(2u + (index / 4u))};
    flakes[index] = internal::Flake{ColumnOf(x, y), 7u};
  }
  return flakes;
}

// How flakes fell a step: a layer down with the wind, a layer straight down,
// or some other way.
struct Drifts {
  uint8_t with_the_wind;
  uint8_t straight;
  uint8_t otherwise;
};

// How each flake of InTheOpen() fell to the same of `after`, with
// `wind_step` the step of a column the wind drifts to.
inline Drifts DriftsFromTheOpen(internal::SnowFlakes const& after,
                                uint8_t wind_step) {
  internal::SnowFlakes const before{InTheOpen()};
  Drifts drifts{0u, 0u, 0u};
  for (uint8_t index{0u}; index < internal::SettlingSnowSettings::kSnowFlakes;
       index++) {
    internal::Flake const from{before[index]};
    internal::Flake const to{after[index]};
    bool const a_layer_down{to.height == (from.height - 1u)};
    bool const with_the_wind{to.column == (from.column + wind_step)};
    if (a_layer_down && with_the_wind) {
      drifts.with_the_wind++;
    } else if (a_layer_down && (to.column == from.column)) {
      drifts.straight++;
    } else {
      drifts.otherwise++;
    }
  }
  return drifts;
}

// Each test seeds the effects with 1.
class SettlingSnowTest : public ::testing::Test {
 protected:
  void SetUp() override { SeedEffects(1u); }
};

// Each test seeds the effects with its parameter.
class SettlingSnowSeedTest : public ::testing::TestWithParam<uint32_t> {
 protected:
  void SetUp() override { SeedEffects(GetParam()); }
};

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_SETTLINGSNOWFIXTURE_H_
