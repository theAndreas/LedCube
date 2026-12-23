// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/FallingBlocks.h"

#include <Utl.h>
#include <avr/pgmspace.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/bit.h>
#include <utl/flash_span.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/random.h"
#include "ledcube/math/Xorshift32.h"

namespace ledcube {
namespace {

using Settings = internal::FallingBlocksSettings;

using Cells = utl::Bit<uint16_t>;

constexpr uint8_t kCellsPerSide{4u};
constexpr uint16_t kFullLayer{0xFFFFu};
// The cells at x 3, and those at y 3.
constexpr uint16_t kLastColumn{0x8888u};
constexpr uint16_t kLastRow{0xF000u};
// A row of 4 cells.
constexpr uint16_t kRowCells{0x000Fu};
constexpr uint8_t kShapes{20u};
// Each shape in each of its turns, at x and y 0: the square, the bar, the L,
// the T and the S of four cells, the bar of two, the L of three, a cell.
constexpr utl::array<uint16_t, kShapes> kShapeCells PROGMEM{
    {0x0033u, 0x000Fu, 0x1111u, 0x0311u, 0x0074u, 0x0223u, 0x0017u,
     0x0027u, 0x0131u, 0x0072u, 0x0232u, 0x0036u, 0x0231u, 0x0003u,
     0x0011u, 0x0013u, 0x0031u, 0x0032u, 0x0023u, 0x0001u}};
// A row of 4 cells as the row of 8 voxels it lights, each cell's bit twice.
constexpr utl::array<uint8_t, 16u> kVoxelsOfRow PROGMEM{
    {0x00u, 0x03u, 0x0Cu, 0x0Fu, 0x30u, 0x33u, 0x3Cu, 0x3Fu, 0xC0u, 0xC3u,
     0xCCu, 0xCFu, 0xF0u, 0xF3u, 0xFCu, 0xFFu}};

bool Overlap(uint16_t one, uint16_t other) {
  return Cells::ReadBitGroup(one, other) != 0u;
}

// Calls `visit(block)` for each place of each shape in each of its turns:
// the shapes in their order, each along y, and at each y along x.
template <typename Visit>
void ForEachPlace(Visit visit) {
  utl::flash_span<uint16_t> const shapes{kShapeCells};
  for (uint_fast8_t i{0u}; i < kShapes; i++) {
    uint16_t row{shapes[i]};
    bool rows_left{true};
    while (rows_left) {
      uint16_t block{row};
      bool columns_left{true};
      while (columns_left) {
        visit(block);
        columns_left = !Overlap(block, kLastColumn);
        block = Cells::ShiftUp(block, 1u);
      }
      rows_left = !Overlap(row, kLastRow);
      row = Cells::ShiftUp(row, kCellsPerSide);
    }
  }
}

// The cells to light in the layer at `z`.
struct Layer {
  uint8_t z;
  uint16_t cells;
};

// Lights the voxels of the layer's cells, and darkens the others.
void DrawLayer(Frame& frame, Layer layer) {
  utl::flash_span<uint8_t> const voxels_of_row{kVoxelsOfRow};
  for (uint_fast8_t row{0u}; row < kCellsPerSide; row++) {
    auto const position{static_cast<uint8_t>(row * kCellsPerSide)};
    auto const cells_of_row{static_cast<uint8_t>(
        Cells::ReadBitGroup(layer.cells, kRowCells, position))};
    uint8_t const voxels{voxels_of_row[cells_of_row]};
    auto const y{static_cast<uint8_t>(row * 2u)};
    frame.SetVoxelsX(y, layer.z, voxels);
    frame.SetVoxelsX(static_cast<uint8_t>(y + 1u), layer.z, voxels);
  }
}

}  // namespace

FallingBlocks::FallingBlocks(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

// The first block appears at the first step, not when it is made, so that a
// Playlist that holds it is made when compiling (M-5).
void FallingBlocks::Step() {
  if (flashing_ != 0u) {
    Flash();
  } else if (block_ == 0u) {
    Appear();
  } else if ((height_ > 0u) && !Overlap(layers_[height_ - 1u], block_)) {
    height_ = static_cast<uint8_t>(height_ - 1u);
  } else {
    Settle();
  }
}

// Every voxel of every layer is written, so what it found is gone with no
// ClearVoxels().
void FallingBlocks::Draw(Frame& frame) const {
  bool const full_dark{utl::Bit<uint8_t>::ReadBit(flashing_, 0u)};
  for (uint_fast8_t i{0u}; i < kLedsPerSide; i++) {
    auto const z{static_cast<uint8_t>(i)};
    uint16_t cells{layers_[z]};
    if (full_dark && (z == full_)) {
      cells = 0u;
    }
    if (z == height_) {
      cells = Cells::Combine(cells, block_);
    }
    DrawLayer(frame, Layer{z, cells});
  }
}

/*
 * A place in the lowest layer leaves no gap beneath the block: a single cell
 * lands in the lowest column, so no column under a block there stands lower.
 * There is always a place to choose: a single cell fits any cell left in the
 * top layer, and a full top layer disappears, so the game never ends.
 */
void FallingBlocks::Appear() {
  bool const anywhere{internal::EffectRandom().Below(Settings::kAnywhereOdds) ==
                      0u};
  uint8_t const lowest{LowestLanding()};
  uint_fast16_t choices{0u};
  ForEachPlace([this, anywhere, lowest, &choices](uint16_t block) {
    if (IsChoice(block, anywhere, lowest)) {
      choices++;
    }
  });
  auto const chosen{static_cast<uint_fast16_t>(
      internal::EffectRandom().Below(static_cast<uint32_t>(choices)))};
  // The choice numbered `chosen`, counted in the same order; the visitor
  // goes on to the end, as it cannot stop.
  uint_fast16_t counted{0u};
  ForEachPlace([this, anywhere, lowest, chosen, &counted](uint16_t block) {
    if (IsChoice(block, anywhere, lowest)) {
      if (counted == chosen) {
        block_ = block;
      }
      counted++;
    }
  });
  height_ = kLastCoordinate;
}

void FallingBlocks::Settle() {
  layers_[height_] = Cells::Combine(layers_[height_], block_);
  block_ = 0u;
  if (layers_[height_] == kFullLayer) {
    flashing_ = Settings::kFlashSteps;
    full_ = height_;
  } else {
    Appear();
  }
}

void FallingBlocks::Flash() {
  flashing_ = static_cast<uint8_t>(flashing_ - 1u);
  if (flashing_ != 0u) {
    return;
  }
  for (uint_fast8_t z{full_}; z < kLastCoordinate; z++) {
    layers_[z] = layers_[z + 1u];
  }
  layers_[kLastCoordinate] = 0u;
  Appear();
}

bool FallingBlocks::Enters(uint16_t block) const {
  return !Overlap(layers_[kLastCoordinate], block);
}

uint8_t FallingBlocks::LandingOf(uint16_t block) const {
  uint8_t z{kLastCoordinate};
  while ((z > 0u) && !Overlap(layers_[z - 1u], block)) {
    z = static_cast<uint8_t>(z - 1u);
  }
  return z;
}

uint8_t FallingBlocks::LowestLanding() const {
  uint8_t lowest{kLedsPerSide};
  ForEachPlace([this, &lowest](uint16_t block) {
    if (Enters(block)) {
      uint8_t const z{LandingOf(block)};
      lowest = (z < lowest) ? z : lowest;
    }
  });
  return lowest;
}

bool FallingBlocks::IsChoice(uint16_t block, bool anywhere,
                             uint8_t lowest) const {
  if (!Enters(block)) {
    return false;
  }
  if (anywhere) {
    return true;
  }
  return LandingOf(block) == lowest;
}

}  // namespace ledcube
