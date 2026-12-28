// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/ForestFire.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/columns.h"
#include "ledcube/effect/random.h"
#include "ledcube/effect/way.h"

namespace ledcube {
namespace {

using internal::Forest;
using internal::IsBurning;
using internal::kTallestTree;
using Settings = internal::ForestFireSettings;

// The columns at the sides of a column, on the ways along x and y, the first
// four.
constexpr uint8_t kSides{4u};

bool HappensOneIn(uint8_t chances) {
  return internal::DrawnBelow(chances) == 0u;
}

uint8_t CellAt(Forest const& forest, Voxel column) {
  return forest[column.y][column.x];
}

// Whether a tree beside `column` that burns sets it on fire in this step.
bool CatchesFire(Forest const& forest, Voxel column) {
  for (uint_fast8_t way{0u}; way < kSides; way++) {
    Voxel const beside{internal::NextOn(static_cast<uint8_t>(way), column)};
    bool const burns{internal::IsInside(beside) &&
                     IsBurning(CellAt(forest, beside))};
    if (burns && HappensOneIn(Settings::kSpreadsOneIn)) {
      return true;
    }
  }
  return false;
}

// What stands in `column` of `forest` a step later.
uint8_t CellAfter(Forest const& forest, Voxel column) {
  uint8_t const cell{CellAt(forest, column)};
  if (IsBurning(cell)) {
    auto const later{static_cast<uint8_t>(cell - 1u)};
    return IsBurning(later) ? later : uint8_t{0u};
  }
  if (cell == 0u) {
    return HappensOneIn(Settings::kComesUpOneIn) ? uint8_t{1u} : uint8_t{0u};
  }
  if (CatchesFire(forest, column)) {
    return internal::kSetOnFire;
  }
  bool const grows{(cell < kTallestTree) &&
                   HappensOneIn(Settings::kGrowsOneIn)};
  return grows ? static_cast<uint8_t>(cell + 1u) : cell;
}

// The trees that stand; none where one burns, so that no lightning strikes
// before the fire is out.
uint8_t CountTreesInPeace(Forest const& forest) {
  uint8_t trees{0u};
  for (auto const& row : forest) {
    for (uint8_t const cell : row) {
      if (IsBurning(cell)) {
        return 0u;
      }
      if (cell != 0u) {
        trees++;
      }
    }
  }
  return trees;
}

// The layers of the flames of a tree in `column`, 2 to 5, otherwise in the next
// step and in the column beside.
uint8_t FlamesAt(Voxel column, uint8_t left) {
  constexpr uint8_t kPerX{3u};
  constexpr uint8_t kPerY{5u};
  constexpr uint8_t kPerStep{7u};
  auto const of_place{
      static_cast<uint8_t>((column.x * kPerX) + (column.y * kPerY))};
  auto const of_time{static_cast<uint8_t>((left / 2u) * kPerStep)};
  auto const mixed{static_cast<uint8_t>(of_place + of_time)};
  return static_cast<uint8_t>(Settings::kLowestFlames +
                              (mixed % Settings::kFlameHeights));
}

}  // namespace

namespace internal {

void LiveOn(Forest& forest) {
  Forest const before{forest};
  ForEachColumn([&forest, &before](Voxel column) {
    forest[column.y][column.x] = CellAfter(before, column);
  });
}

}  // namespace internal

ForestFire::ForestFire(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void ForestFire::Strike(uint8_t trees) {
  uint8_t trees_before{internal::DrawnBelow(trees)};
  internal::ForEachColumn([this, &trees_before](Voxel column) {
    if (CellAt(forest_, column) == 0u) {
      return;
    }
    if (trees_before == 0u) {
      struck_ = column;
    }
    // Beyond the tree struck it wraps around, and is not 0 again.
    trees_before--;
  });
  forest_[struck_.y][struck_.x] = internal::kSetOnFire;
  bolt_ = Settings::kBoltSteps;
}

void ForestFire::Step() {
  internal::LiveOn(forest_);
  if (bolt_ > 0u) {
    bolt_--;
  }
  uint8_t const trees{CountTreesInPeace(forest_)};
  if (trees >= Settings::kDenseForest) {
    Strike(trees);
  }
}

void ForestFire::Draw(Frame& frame) const {
  internal::ForEachColumn([this, &frame](Voxel column) {
    uint8_t const cell{CellAt(forest_, column)};
    uint8_t const layers{IsBurning(cell) ? FlamesAt(column, cell) : cell};
    frame.SetVoxelsZ(column.x, column.y, internal::LowestLayers(layers));
  });
  if (bolt_ > 0u) {
    frame.SetVoxelsZ(struck_.x, struck_.y,
                     internal::LowestLayers(kLedsPerSide));
  }
}

}  // namespace ledcube
