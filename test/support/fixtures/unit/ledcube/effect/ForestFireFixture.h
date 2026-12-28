// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/ForestFireTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_FORESTFIREFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_FORESTFIREFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include <set>

#include "ledcube/Frame.h"
#include "ledcube/effect/ForestFire.h"
#include "ledcube/effect/random.h"
#include "test/support/frames.h"

namespace ledcube {

// Each test seeds the effects with 1, so that it knows their chance.
class ForestFireTest : public ::testing::Test {
 protected:
  void SetUp() override { SeedEffects(1u); }
};

// The trees of `forest` that stand, and those that burn.
inline uint8_t CountTrees(internal::Forest const& forest) {
  uint8_t trees{0u};
  for (auto const& row : forest) {
    for (uint8_t const cell : row) {
      bool const stands{(cell != 0u) && !internal::IsBurning(cell)};
      trees = static_cast<uint8_t>(trees + (stands ? 1u : 0u));
    }
  }
  return trees;
}

inline uint8_t CountBurning(internal::Forest const& forest) {
  uint8_t burning{0u};
  for (auto const& row : forest) {
    for (uint8_t const cell : row) {
      burning =
          static_cast<uint8_t>(burning + (internal::IsBurning(cell) ? 1u : 0u));
    }
  }
  return burning;
}

// A forest of 64 trees grown up.
inline internal::Forest GrownForest() {
  internal::Forest forest{};
  for (auto& row : forest) {
    row.fill(internal::kTallestTree);
  }
  return forest;
}

inline void LiveOnBy(internal::Forest& forest, uint16_t steps) {
  for (uint16_t i{0u}; i < steps; i++) {
    internal::LiveOn(forest);
  }
}

// The columns `frame` lights, the most and the least over `steps`.
struct ColumnRange {
  uint8_t least;
  uint8_t most;
};

inline ColumnRange ColumnsOver(ForestFire& effect, uint16_t steps) {
  ColumnRange range{64u, 0u};
  for (uint16_t i{0u}; i < steps; i++) {
    effect.Step();
    Frame frame;
    effect.Draw(frame);
    uint8_t const columns{CountColumnsLighting(frame, 1u, 8u)};
    range.least = (columns < range.least) ? columns : range.least;
    range.most = (columns > range.most) ? columns : range.most;
  }
  return range;
}

// The steps until `effect` shows a bolt, a voxel in the top layer, 2000 at
// most.
inline uint16_t StepUntilABolt(ForestFire& effect) {
  uint16_t steps{0u};
  Frame frame;
  while ((CountLitInLayer(frame, 7u) == 0u) && (steps < 2000u)) {
    effect.Step();
    effect.Draw(frame);
    steps++;
  }
  return steps;
}

// The column of `frame` that lights the top layer, as a bolt does; 0, 0 where
// none does.
inline Voxel BoltIn(Frame const& frame) {
  for (uint8_t y{0u}; y < kLedsPerSide; y++) {
    for (uint8_t x{0u}; x < kLedsPerSide; x++) {
      if (frame.GetVoxel(x, y, kLastCoordinate) != 0u) {
        return Voxel{x, y, 0u};
      }
    }
  }
  return Voxel{0u, 0u, 0u};
}

// What `effect` shows in `column` over the next `steps`, each once.
inline std::set<uint8_t> SeenIn(ForestFire& effect, Voxel column,
                                uint8_t steps) {
  std::set<uint8_t> seen;
  for (uint8_t i{0u}; i < steps; i++) {
    effect.Step();
    Frame frame;
    effect.Draw(frame);
    seen.insert(frame.GetVoxelsZ(column.x, column.y));
  }
  return seen;
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_FORESTFIREFIXTURE_H_
