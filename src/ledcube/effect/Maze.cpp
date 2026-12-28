// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Maze.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/bit.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/random.h"
#include "ledcube/effect/way.h"
#include "ledcube/graphics/VoxelOrder.h"
#include "ledcube/graphics/rows.h"

namespace ledcube {
namespace {

constexpr Voxel kStart{0u, 0u, 0u};
constexpr Voxel kGoal{kLastCoordinate, kLastCoordinate, kLastCoordinate};

constexpr bool IsGoal(Voxel voxel) {
  return (voxel.x == kGoal.x) && (voxel.y == kGoal.y) && (voxel.z == kGoal.z);
}

bool IsLitAt(Frame const& frame, Voxel voxel) {
  return frame.GetVoxel(voxel.x, voxel.y, voxel.z) != 0u;
}

// The first way, tried from one of chance on, from the cell `from` to a cell
// that is dark in `maze`, or kWays where none is.
uint8_t WayToADarkCell(Frame const& maze, Voxel from) {
  uint8_t const first{internal::DrawnBelow(internal::kWays)};
  for (uint_fast8_t i{0u}; i < internal::kWays; i++) {
    auto const way{static_cast<uint8_t>((first + i) % internal::kWays)};
    Voxel const cell{internal::NextCellOn(way, from)};
    if (internal::IsInside(cell) && !IsLitAt(maze, cell)) {
      return way;
    }
  }
  return internal::kWays;
}

}  // namespace

namespace internal {

Voxel NextCellOn(uint8_t way, Voxel from) {
  Voxel next{NextOn(way, from)};
  while (IsInside(next) && !IsCell(next)) {
    next = NextOn(way, next);
  }
  return next;
}

MazeEnd BranchOf(Frame const& maze) {
  VoxelOrder order{OrderOfChance()};
  for (uint_fast16_t i{0u}; i < kVoxelsInOrder; i++) {
    Voxel const voxel{order.Next()};
    if (IsCell(voxel) && IsLitAt(maze, voxel)) {
      uint8_t const way{WayToADarkCell(maze, voxel)};
      if (way < kWays) {
        return MazeEnd{voxel, way};
      }
    }
  }
  return MazeEnd{kStart, kWays};
}

}  // namespace internal

Maze::Maze(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void Maze::Grow() {
  bool const has_begun{IsLitAt(maze_, end_.voxel)};
  if (has_begun) {
    if (internal::IsCell(end_.voxel)) {
      end_.way = WayToADarkCell(maze_, end_.voxel);
    }
    if (end_.way == internal::kWays) {
      end_ = internal::BranchOf(maze_);
    }
    if (end_.way == internal::kWays) {
      // Whole: the searcher sets out from where BranchOf() ends, the start.
      searched_.SetVoxel(kStart.x, kStart.y, kStart.z);
      phase_ = Phase::kSearching;
      return;
    }
    end_.voxel = internal::NextOn(end_.way, end_.voxel);
  }
  maze_.SetVoxel(end_.voxel.x, end_.voxel.y, end_.voxel.z);
}

void Maze::Search() {
  Voxel const here{end_.voxel};
  auto const is_lit{[this](Voxel voxel) {
    return internal::IsInside(voxel) && IsLitAt(maze_, voxel);
  }};
  auto const is_new{[this, &is_lit](Voxel voxel) {
    return is_lit(voxel) && !IsLitAt(searched_, voxel);
  }};
  uint8_t const first{internal::DrawnBelow(internal::kWays)};
  uint8_t const way{internal::FirstFreeWay(first, here, is_new)};
  if (way < internal::kWays) {
    end_.voxel = internal::NextOn(way, here);
    searched_.SetVoxel(end_.voxel.x, end_.voxel.y, end_.voxel.z);
  } else {
    // What lies ahead is dark, so that the one voxel lit beside it is the one
    // it came from.
    maze_.ClearVoxel(here.x, here.y, here.z);
    uint8_t const back{internal::FirstFreeWay(0u, here, is_lit)};
    end_.voxel = internal::NextOn(back, here);
  }
  if (IsGoal(end_.voxel)) {
    ShowTheWay();
    phase_ = Phase::kResting;
  }
}

void Maze::ShowTheWay() {
  // What was searched in vain is dark in the maze already.
  Frame const maze{maze_};
  internal::WriteRows(maze_, [this, &maze](Voxel start) {
    return utl::Bit<uint8_t>::ReadBitGroup(
        maze.GetVoxelsX(start.y, start.z),
        searched_.GetVoxelsX(start.y, start.z));
  });
}

void Maze::Step() {
  if (IsDone()) {
    return;
  }
  if (phase_ == Phase::kGrowing) {
    Grow();
  } else if (phase_ == Phase::kSearching) {
    Search();
  } else {
    rested_++;
  }
}

void Maze::Draw(Frame& frame) const {
  frame = maze_;
  if (phase_ == Phase::kSearching) {
    frame.ClearVoxel(end_.voxel.x, end_.voxel.y, end_.voxel.z);
  }
}

}  // namespace ledcube
