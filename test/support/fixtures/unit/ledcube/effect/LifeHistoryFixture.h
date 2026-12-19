// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/LifeHistoryTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_LIFEHISTORYFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_LIFEHISTORYFIXTURE_H_

#include <Utl.h>
#include <gtest/gtest.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/bit.h>

#include <initializer_list>

#include "ledcube/Frame.h"
#include "ledcube/effect/LifeHistory.h"
#include "ledcube/effect/random.h"

namespace ledcube {

// A cell of a generation.
struct LifeCell {
  uint8_t x;
  uint8_t y;
};

// A generation in which `cells` live.
inline internal::Generation LifeWith(std::initializer_list<LifeCell> cells) {
  internal::Generation generation{};
  for (LifeCell const& cell : cells) {
    generation[cell.y] = utl::Bit<uint8_t>::SetBit(generation[cell.y], cell.x);
  }
  return generation;
}

// A generation in which every cell lives.
inline internal::Generation LifeFull() {
  internal::Generation full{};
  full.fill(0xFFu);
  return full;
}

inline bool IsAlive(internal::Generation const& generation, uint8_t x,
                    uint8_t y) {
  return utl::Bit<uint8_t>::ReadBit(generation[y], x);
}

inline uint16_t LivingCells(internal::Generation const& generation) {
  uint16_t living{0u};
  for (uint8_t y{0u}; y < kLedsPerSide; y++) {
    for (uint8_t x{0u}; x < kLedsPerSide; x++) {
      if (IsAlive(generation, x, y)) {
        living++;
      }
    }
  }
  return living;
}

/*
 * A generation of the cell at 3, 3, living where `alive`, and the first
 * `neighbours` of its eight, row by row from 2, 2 to 4, 4.
 */
inline internal::Generation LifeAround(bool alive, uint8_t neighbours) {
  constexpr utl::array<LifeCell, 8u> kAround{{{2u, 2u},
                                              {3u, 2u},
                                              {4u, 2u},
                                              {2u, 3u},
                                              {4u, 3u},
                                              {2u, 4u},
                                              {3u, 4u},
                                              {4u, 4u}}};
  internal::Generation generation{alive ? LifeWith({{3u, 3u}}) : LifeWith({})};
  for (uint8_t i{0u}; i < neighbours; i++) {
    LifeCell const cell{kAround[i]};
    generation[cell.y] = utl::Bit<uint8_t>::SetBit(generation[cell.y], cell.x);
  }
  return generation;
}

// A cell, living or dead, with a count of living neighbours, and whether it
// lives in the next generation.
struct LifeRule {
  bool alive;
  uint8_t neighbours;
  bool lives;
};

// Each test of the rule seeds the effects with 1.
class LifeRuleTest : public ::testing::TestWithParam<LifeRule> {
 protected:
  void SetUp() override { SeedEffects(1u); }
};

// The generation `generations` after `generation`.
inline internal::Generation NextBy(internal::Generation generation,
                                   uint8_t generations) {
  for (uint8_t i{0u}; i < generations; i++) {
    generation = internal::Next(generation);
  }
  return generation;
}

/*
 * A glider that flies toward x and y up, a cell along each every four
 * generations, its corner at `x` and `y`, its cells wrapping around the edges.
 */
inline internal::Generation GliderAt(uint8_t x, uint8_t y) {
  auto const at{[](uint8_t corner, uint8_t offset) {
    return static_cast<uint8_t>((corner + offset) % kLedsPerSide);
  }};
  return LifeWith({{at(x, 1u), at(y, 0u)},
                   {at(x, 2u), at(y, 1u)},
                   {at(x, 0u), at(y, 2u)},
                   {at(x, 1u), at(y, 2u)},
                   {at(x, 2u), at(y, 2u)}});
}

// The generation that layer `z` of `frame` shows.
inline internal::Generation LifeAt(Frame const& frame, uint8_t z) {
  internal::Generation generation{};
  for (uint8_t y{0u}; y < kLedsPerSide; y++) {
    generation[y] = frame.GetVoxelsX(y, z);
  }
  return generation;
}

// The cells living in generations of chance, and those that lived in any.
struct LifeSoups {
  uint16_t living;
  internal::Generation ever;
};

inline LifeSoups LifeSoupsOf(uint16_t generations) {
  LifeSoups soups{0u, {}};
  for (uint16_t i{0u}; i < generations; i++) {
    internal::Generation const soup{internal::GenerationOfChance()};
    soups.living = static_cast<uint16_t>(soups.living + LivingCells(soup));
    for (uint8_t y{0u}; y < kLedsPerSide; y++) {
      soups.ever[y] = utl::Bit<uint8_t>::Combine(soups.ever[y], soup[y]);
    }
  }
  return soups;
}

/*
 * What a run of steps showed: at how many layers 1 to 7 did not show what
 * layers 0 to 6 showed the step before; at how many the bottom layer was not
 * the generation the rule makes of the one before, or was it where that
 * stands still; and at how many it started anew.
 */
struct LifeRun {
  uint16_t not_risen;
  uint16_t not_by_the_rule;
  uint16_t anew;
};

// Whether layers 1 to 7 of `after` show layers 0 to 6 of `before`.
inline bool IsRisen(Frame const& before, Frame const& after) {
  bool risen{true};
  for (uint8_t z{1u}; z < kLedsPerSide; z++) {
    risen = risen &&
            (LifeAt(after, z) == LifeAt(before, static_cast<uint8_t>(z - 1u)));
  }
  return risen;
}

// Adds what a step from `before` to `after` showed to `run`.
inline LifeRun Adding(LifeRun run, Frame const& before, Frame const& after) {
  internal::Generation const now{LifeAt(before, 0u)};
  internal::Generation const next{internal::Next(now)};
  bool const stands_still{(next == now) || (next == LifeAt(before, 1u))};
  bool const by_the_rule{LifeAt(after, 0u) == next};
  if (!IsRisen(before, after)) {
    run.not_risen++;
  }
  if (stands_still == by_the_rule) {
    run.not_by_the_rule++;
  }
  if (stands_still) {
    run.anew++;
  }
  return run;
}

// Steps `life` once, then `steps` times more, and returns what those showed.
inline LifeRun LifeRunOver(LifeHistory& life, uint16_t steps) {
  LifeRun run{0u, 0u, 0u};
  Frame before;
  Frame after;
  life.Step();
  for (uint16_t step{0u}; step < steps; step++) {
    life.Draw(before);
    life.Step();
    life.Draw(after);
    run = Adding(run, before, after);
  }
  return run;
}

// Each test seeds the effects with 1.
class LifeHistoryTest : public ::testing::Test {
 protected:
  void SetUp() override { SeedEffects(1u); }
};

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_LIFEHISTORYFIXTURE_H_
