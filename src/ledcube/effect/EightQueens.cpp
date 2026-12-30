// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/EightQueens.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/columns.h"

namespace ledcube {
namespace {

using Settings = internal::EightQueensSettings;

// The heights above the board of a queen that searches and of one in its place.
constexpr uint8_t kSearches{2u};
constexpr uint8_t kPlaced{4u};

// Whether a queen at `queen` threatens the field at `field`: along its row, its
// column or a diagonal.
bool Threatens(Voxel queen, Voxel field) {
  auto const across{static_cast<int8_t>(queen.x - field.x)};
  auto const along{static_cast<int8_t>(queen.y - field.y)};
  bool const is_straight{(across == 0) || (along == 0)};
  bool const is_diagonal{(across == along) || (across == -along)};
  return is_straight || is_diagonal;
}

// Lights the fields the queen at `queen` threatens.
void DrawThreats(Frame& frame, Voxel queen) {
  internal::ForEachColumn([&frame, queen](Voxel field) {
    if (Threatens(queen, field)) {
      frame.SetVoxel(field.x, field.y, 0u);
    }
  });
}

}  // namespace

EightQueens::EightQueens(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

bool EightQueens::IsThreatened() const {
  Voxel const queen{columns_[row_], row_, 0u};
  for (uint8_t row{0u}; row < row_; row++) {
    if (Threatens(Voxel{columns_[row], row, 0u}, queen)) {
      return true;
    }
  }
  return false;
}

void EightQueens::MoveOn() {
  while ((row_ > 0u) && (columns_[row_] == kLastCoordinate)) {
    row_--;
  }
  // The first queen begins anew after the last solution.
  columns_[row_] = static_cast<uint8_t>((columns_[row_] + 1u) % kLedsPerSide);
}

void EightQueens::Step() {
  if (IsThreatened()) {
    MoveOn();
  } else if (row_ < kLastCoordinate) {
    row_++;
    columns_[row_] = 0u;
  } else if (shown_ < Settings::kShowSteps) {
    shown_++;
  } else {
    shown_ = 0u;
    MoveOn();
  }
}

void EightQueens::Draw(Frame& frame) const {
  frame.ClearVoxels();
  if (shown_ > 0u) {
    for (uint8_t row{0u}; row < kLedsPerSide; row++) {
      frame.SetVoxelsZ(columns_[row], row, internal::kRowLit);
    }
    return;
  }
  for (uint8_t row{0u}; row <= row_; row++) {
    bool const searches{row == row_};
    if (!searches) {
      DrawThreats(frame, Voxel{columns_[row], row, 0u});
    }
    uint8_t const height{searches ? kSearches : kPlaced};
    for (uint8_t z{1u}; z <= height; z++) {
      frame.SetVoxel(columns_[row], row, z);
    }
  }
}

}  // namespace ledcube
