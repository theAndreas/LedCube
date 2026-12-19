// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/SlidingCubesTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_SLIDINGCUBESFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_SLIDINGCUBESFIXTURE_H_

#include <Utl.h>
#include <gtest/gtest.h>
#include <stdint.h>
#include <utl/bit.h>

#include <algorithm>
#include <initializer_list>

#include "ledcube/Frame.h"
#include "ledcube/effect/SlidingCubes.h"
#include "ledcube/effect/random.h"
#include "test/support/frames.h"

namespace ledcube {

// The cell of the grid at `x`, `y` and `z`, each 0 to 3.
constexpr uint8_t CellOf(uint8_t x, uint8_t y, uint8_t z) {
  return static_cast<uint8_t>(x + (4u * y) + (16u * z));
}

// A grid with cubes on `cells`.
inline internal::CubeGrid GridWith(std::initializer_list<uint8_t> cells) {
  internal::CubeGrid grid{};
  for (uint8_t const cell : cells) {
    grid.set(cell);
  }
  return grid;
}

// A cube on `cell` that starts to slide `way`.
inline internal::Sliding StartingAt(uint8_t cell, internal::Slide way) {
  return internal::Sliding{cell, way, 0u, false};
}

// `sliding` slid on `steps` voxels on `grid`.
inline internal::Sliding SlidOnBy(internal::Sliding sliding,
                                  internal::CubeGrid& grid, uint8_t steps) {
  for (uint8_t step{0u}; step < steps; step++) {
    sliding = internal::SlidOn(sliding, grid);
  }
  return sliding;
}

// The cells taken in any of a number of grids of chance, cell c as bit c,
// and the fewest and the most cubes a grid held.
struct GridsOfChance {
  uint64_t cells;
  uint8_t fewest;
  uint8_t most;
};

// Makes 50 grids of chance of `cubes` cubes each.
inline GridsOfChance Making50Grids(uint8_t cubes) {
  GridsOfChance made{0u, UINT8_MAX, 0u};
  for (uint16_t i{0u}; i < 50u; i++) {
    internal::CubeGrid const grid{internal::GridOfChance(cubes)};
    auto const held{static_cast<uint8_t>(grid.count())};
    made.fewest = std::min(made.fewest, held);
    made.most = std::max(made.most, held);
    for (uint8_t cell{0u}; cell < 64u; cell++) {
      if (grid[cell]) {
        made.cells = utl::Bit<uint64_t>::SetBit(made.cells, cell);
      }
    }
  }
  return made;
}

// The ways the slides of chance on a grid took for one cell, way w as bit
// w, and how many slides took another cell.
struct WaysDrawn {
  uint8_t ways;
  uint16_t of_other_cells;
};

// Draws 500 slides of chance on `grid` and returns the ways of `cell`.
inline WaysDrawn WaysOf500Slides(internal::CubeGrid const& grid, uint8_t cell) {
  WaysDrawn drawn{0u, 0u};
  for (uint16_t i{0u}; i < 500u; i++) {
    internal::Sliding const sliding{internal::SlideOfChance(grid)};
    if (sliding.cell == cell) {
      auto const way{static_cast<uint8_t>(sliding.way)};
      drawn.ways = utl::Bit<uint8_t>::SetBit(drawn.ways, way);
    } else {
      drawn.of_other_cells++;
    }
  }
  return drawn;
}

/*
 * What changed from one frame to the next: the first voxel newly lit and the
 * first gone dark, the lowest in z, then in y, then in x, as coordinates
 * that may step back.
 */
struct Change {
  int lit_x;
  int lit_y;
  int lit_z;
  int dark_x;
  int dark_y;
  int dark_z;
};

inline Change ChangeOf(Frame const& before, Frame const& after) {
  constexpr int kVoxels{kLedsPerSide * kLedsPerSide * kLedsPerSide};
  Change change{-1, -1, -1, -1, -1, -1};
  for (int index{kVoxels - 1}; index >= 0; index--) {
    int const x{index % kLedsPerSide};
    int const y{(index / kLedsPerSide) % kLedsPerSide};
    int const z{index / (kLedsPerSide * kLedsPerSide)};
    Voxel const voxel{static_cast<uint8_t>(x), static_cast<uint8_t>(y),
                      static_cast<uint8_t>(z)};
    bool const was{before.GetVoxel(voxel.x, voxel.y, voxel.z) != 0u};
    bool const is{after.GetVoxel(voxel.x, voxel.y, voxel.z) != 0u};
    if (is && !was) {
      change = Change{x, y, z, change.dark_x, change.dark_y, change.dark_z};
    }
    if (was && !is) {
      change = Change{change.lit_x, change.lit_y, change.lit_z, x, y, z};
    }
  }
  return change;
}

/*
 * Whether `current` goes on the slide of `previous`: a cube moved a voxel
 * lights a face 2 voxels on from the one that goes dark, so the way is half the
 * step between them, and the slide goes on where the next face lit is a
 * voxel on that way from the last.
 */
inline bool GoesOn(Change const& previous, Change const& current) {
  int const way_x{(previous.lit_x - previous.dark_x) / 2};
  int const way_y{(previous.lit_y - previous.dark_y) / 2};
  int const way_z{(previous.lit_z - previous.dark_z) / 2};
  bool const same_way{(((current.lit_x - current.dark_x) / 2) == way_x) &&
                      (((current.lit_y - current.dark_y) / 2) == way_y) &&
                      (((current.lit_z - current.dark_z) / 2) == way_z)};
  bool const a_voxel_on{(current.lit_x == (previous.lit_x + way_x)) &&
                        (current.lit_y == (previous.lit_y + way_y)) &&
                        (current.lit_z == (previous.lit_z + way_z))};
  return same_way && a_voxel_on;
}

/*
 * What the cubes showed over their steps until done: the fewest and the most
 * voxels lit, the steps at which the frame changed other than by a voxel of
 * a cube, 8 voxels, the steps until done, and the slides, counted from the
 * frames: a step that does not go on the slide of the step before starts
 * another.
 */
struct Played {
  uint16_t fewest_lit;
  uint16_t most_lit;
  uint16_t steps_not_a_voxel_on;
  uint16_t steps;
  uint16_t slides;
};

// Steps `cubes` until done, at most `limit` steps, from the first step on.
inline Played PlayingUntilDone(SlidingCubes& cubes, uint16_t limit) {
  Played played{UINT16_MAX, 0u, 0u, 0u, 0u};
  Frame before;
  Frame after;
  Change previous{-1, -1, -1, -1, -1, -1};
  cubes.Step();
  cubes.Draw(before);
  while (!cubes.IsDone() && (played.steps < limit)) {
    cubes.Step();
    cubes.Draw(after);
    Change const current{ChangeOf(before, after)};
    if ((played.steps == 0u) || !GoesOn(previous, current)) {
      played.slides++;
    }
    previous = current;
    uint16_t const lit{CountLit(after)};
    played.fewest_lit = std::min(played.fewest_lit, lit);
    played.most_lit = std::max(played.most_lit, lit);
    if (CountDiffering(before, after) != 8u) {
      played.steps_not_a_voxel_on++;
    }
    before = after;
    played.steps++;
  }
  return played;
}

// Each test seeds the effects with 1.
class SlidingCubesTest : public ::testing::Test {
 protected:
  void SetUp() override { SeedEffects(1u); }
};

// Each test seeds the effects with its parameter.
class SlidingCubesSeedTest : public ::testing::TestWithParam<uint32_t> {
 protected:
  void SetUp() override { SeedEffects(GetParam()); }
};

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_SLIDINGCUBESFIXTURE_H_
