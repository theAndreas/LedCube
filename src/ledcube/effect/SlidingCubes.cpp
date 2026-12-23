// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/SlidingCubes.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/random.h"
#include "ledcube/graphics/draw.h"

namespace ledcube {
namespace {

// The grid's cells along each axis, 4, and in all, 64; the steps of a cell
// along y and z, signed, as a cube may slide back.
constexpr uint8_t kCellsPerSide{kLedsPerSide / 2u};
constexpr uint8_t kLastCell{kCellsPerSide - 1u};
constexpr uint8_t kCellsPerLayer{kCellsPerSide * kCellsPerSide};
constexpr uint8_t kCells{internal::kGridCells};
constexpr int_fast8_t kStepY{kCellsPerSide};
constexpr int_fast8_t kStepZ{kCellsPerLayer};
constexpr uint8_t kVoxelsPerCell{2u};
constexpr uint8_t kWays{6u};

using Settings = internal::SlidingCubesSettings;

uint8_t XOf(uint8_t cell) { return static_cast<uint8_t>(cell % kCellsPerSide); }

uint8_t YOf(uint8_t cell) {
  return static_cast<uint8_t>((cell / kCellsPerSide) % kCellsPerSide);
}

uint8_t ZOf(uint8_t cell) {
  return static_cast<uint8_t>(cell / kCellsPerLayer);
}

// The voxels a cube has moved along x, y and z.
struct Moved {
  int_fast8_t x;
  int_fast8_t y;
  int_fast8_t z;
};

Moved MovedBy(internal::Sliding sliding) {
  auto const on{static_cast<int_fast8_t>(sliding.voxels)};
  auto const back{static_cast<int_fast8_t>(-on)};
  Moved moved{0, 0, 0};
  if (sliding.way == internal::Slide::kPlusX) {
    moved.x = on;
  } else if (sliding.way == internal::Slide::kMinusX) {
    moved.x = back;
  } else if (sliding.way == internal::Slide::kPlusY) {
    moved.y = on;
  } else if (sliding.way == internal::Slide::kMinusY) {
    moved.y = back;
  } else if (sliding.way == internal::Slide::kPlusZ) {
    moved.z = on;
  } else {
    moved.z = back;
  }
  return moved;
}

// Lights the 2 x 2 x 2 voxels of a cube on `cell`, moved by `moved`.
void DrawCube(uint8_t cell, Moved moved, Frame& frame) {
  auto const x{static_cast<uint8_t>((XOf(cell) * kVoxelsPerCell) + moved.x)};
  auto const y{static_cast<uint8_t>((YOf(cell) * kVoxelsPerCell) + moved.y)};
  auto const z{static_cast<uint8_t>((ZOf(cell) * kVoxelsPerCell) + moved.z)};
  Voxel const corner{x, y, z};
  Voxel const opposite{static_cast<uint8_t>(x + 1u),
                       static_cast<uint8_t>(y + 1u),
                       static_cast<uint8_t>(z + 1u)};
  // Cannot fail: a cube moves only toward a free cell within the cube, so
  // both corners lie within it, and the style is named.
  DrawBox(frame, corner, opposite, BoxStyle::kFilled);
}

// The `index`-th cell, from 0, whose bit in `grid` is `taken`; there are
// more than `index` such.
uint8_t NthCell(internal::CubeGrid const& grid, bool taken, uint8_t index) {
  uint_fast8_t cell{0u};
  uint_fast8_t left{index};
  while ((grid[cell] != taken) || (left != 0u)) {
    if (grid[cell] == taken) {
      left--;
    }
    cell++;
  }
  return static_cast<uint8_t>(cell);
}

// A move of the cube on a cell a way, cell * 6 + way, 0 to 383.
uint8_t CellOfMove(uint_fast16_t move) {
  return static_cast<uint8_t>(move / kWays);
}

internal::Slide WayOfMove(uint_fast16_t move) {
  return static_cast<internal::Slide>(move % kWays);
}

// Whether a cube lies on the cell of `move` and can slide its way.
bool CanSlide(internal::CubeGrid const& grid, uint_fast16_t move) {
  uint8_t const cell{CellOfMove(move)};
  return grid[cell] && internal::BesideOf(grid, cell, WayOfMove(move)).free;
}

}  // namespace

namespace internal {

CellBeside BesideOf(CubeGrid const& grid, uint8_t cell, Slide way) {
  uint8_t const x{XOf(cell)};
  uint8_t const y{YOf(cell)};
  uint8_t const z{ZOf(cell)};
  bool inside{false};
  int_fast8_t step{0};
  if (way == Slide::kPlusX) {
    inside = x < kLastCell;
    step = 1;
  } else if (way == Slide::kMinusX) {
    inside = x > 0u;
    step = -1;
  } else if (way == Slide::kPlusY) {
    inside = y < kLastCell;
    step = kStepY;
  } else if (way == Slide::kMinusY) {
    inside = y > 0u;
    step = -kStepY;
  } else if (way == Slide::kPlusZ) {
    inside = z < kLastCell;
    step = kStepZ;
  } else {
    inside = z > 0u;
    step = -kStepZ;
  }
  // Beyond a wall, the cell itself, so that the cell given is always one of
  // the grid's.
  uint8_t const beside{inside ? static_cast<uint8_t>(cell + step) : cell};
  bool const free{inside && !grid[beside]};
  return CellBeside{free, beside};
}

// Each cube goes to the `index`-th of the cells still free, so that each
// draw takes a cell and the grid fills in as many draws as cubes.
CubeGrid GridOfChance(uint8_t cubes) {
  CubeGrid grid{};
  for (uint_fast8_t laid{0u}; laid < cubes; laid++) {
    auto const free{static_cast<uint32_t>(kCells - laid)};
    auto const index{static_cast<uint8_t>(EffectRandom().Below(free))};
    grid.set(NthCell(grid, false, index));
  }
  return grid;
}

// The moves of a cube a way it can slide are counted, and the move of
// an index of chance among them taken, so that no draw is in vain.
Sliding SlideOfChance(CubeGrid const& grid) {
  constexpr uint_fast16_t kMoves{uint_fast16_t{kCells} * kWays};
  uint_fast16_t can{0u};
  for (uint_fast16_t move{0u}; move < kMoves; move++) {
    if (CanSlide(grid, move)) {
      can++;
    }
  }
  auto left{static_cast<uint_fast16_t>(
      EffectRandom().Below(static_cast<uint32_t>(can)))};
  uint_fast16_t move{0u};
  while (!CanSlide(grid, move) || (left != 0u)) {
    if (CanSlide(grid, move)) {
      left--;
    }
    move++;
  }
  return Sliding{CellOfMove(move), WayOfMove(move), 0u, false};
}

Sliding SlidOn(Sliding sliding, CubeGrid& grid) {
  if (sliding.voxels == 0u) {
    return Sliding{sliding.cell, sliding.way, 1u, false};
  }
  uint8_t const next{BesideOf(grid, sliding.cell, sliding.way).cell};
  grid.reset(sliding.cell);
  grid.set(next);
  bool const resting{!BesideOf(grid, next, sliding.way).free};
  return Sliding{next, sliding.way, 0u, resting};
}

}  // namespace internal

SlidingCubes::SlidingCubes(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void SlidingCubes::Step() {
  if (!started_) {
    grid_ = internal::GridOfChance(Settings::kCubes);
    sliding_ = internal::SlideOfChance(grid_);
    started_ = true;
  } else if (!IsDone()) {
    sliding_ = internal::SlidOn(sliding_, grid_);
    if (sliding_.resting) {
      slides_++;
      if (slides_ < Settings::kSlides) {
        sliding_ = internal::SlideOfChance(grid_);
      }
    }
  } else {
    // At rest once done.
  }
}

void SlidingCubes::Draw(Frame& frame) const {
  frame.ClearVoxels();
  if (started_) {
    Moved const resting{0, 0, 0};
    for (uint_fast8_t index{0u}; index < kCells; index++) {
      auto const cell{static_cast<uint8_t>(index)};
      if (grid_[cell]) {
        bool const sliding{cell == sliding_.cell};
        DrawCube(cell, sliding ? MovedBy(sliding_) : resting, frame);
      }
    }
  }
}

bool SlidingCubes::IsDone() const { return slides_ >= Settings::kSlides; }

}  // namespace ledcube
