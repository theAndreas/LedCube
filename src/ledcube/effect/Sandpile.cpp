// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Sandpile.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/columns.h"
#include "ledcube/effect/random.h"
#include "ledcube/effect/way.h"

namespace ledcube {
namespace {

using Settings = internal::SandpileSettings;

// The grains at which a column topples, one for each side.
constexpr uint8_t kSides{4u};
static_assert(Settings::kMostGrains < kSides, "a pile that stands at first");

// The voxels of a grain, one on the other.
constexpr uint8_t kVoxelsPerGrain{2u};
static_assert((kSides * kVoxelsPerGrain) == kLedsPerSide,
              "a column that topples is as high as the cube");

uint8_t DrawnBelow(uint32_t bound) {
  return static_cast<uint8_t>(internal::EffectRandom().Below(bound));
}

// The layers `grains` fill: a column may have more than four for a step, which
// are cut off at the top.
uint8_t LayersOf(uint8_t grains) {
  return static_cast<uint8_t>(((grains < kSides) ? grains : kSides) *
                              kVoxelsPerGrain);
}

// Hands a grain of the column at `from` to each of the four beside it; one over
// the edge is lost.
void HandOut(internal::SandHeights& heights, Voxel from) {
  uint8_t& column{heights[from.y][from.x]};
  column = static_cast<uint8_t>(column - kSides);
  // The ways along x and y are the first four.
  for (uint_fast8_t way{0u}; way < kSides; way++) {
    Voxel const beside{internal::NextOn(static_cast<uint8_t>(way), from)};
    if (internal::IsInside(beside)) {
      heights[beside.y][beside.x]++;
    }
  }
}

}  // namespace

namespace internal {

bool Topple(SandHeights& heights) {
  // As they were, so that a column that gets its fourth grain now topples in
  // the next step.
  SandHeights const before{heights};
  bool has_toppled{false};
  ForEachColumn([&heights, &before, &has_toppled](Voxel column) {
    if (before[column.y][column.x] >= kSides) {
      HandOut(heights, column);
      has_toppled = true;
    }
  });
  return has_toppled;
}

}  // namespace internal

Sandpile::Sandpile(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void Sandpile::Begin() {
  constexpr uint32_t kChoices{Settings::kMostGrains - Settings::kFewestGrains +
                              1u};
  for (auto& row : heights_) {
    for (uint8_t& height : row) {
      height =
          static_cast<uint8_t>(Settings::kFewestGrains + DrawnBelow(kChoices));
    }
  }
  has_begun_ = true;
  DropAGrain();
}

void Sandpile::DropAGrain() {
  constexpr uint8_t kLow{kLastCoordinate / 2u};
  constexpr uint32_t kMiddleColumns{2u};
  auto const x{static_cast<uint8_t>(kLow + DrawnBelow(kMiddleColumns))};
  auto const y{static_cast<uint8_t>(kLow + DrawnBelow(kMiddleColumns))};
  grain_ = Voxel{x, y, kLastCoordinate};
}

void Sandpile::Step() {
  if (!has_begun_) {
    Begin();
    return;
  }
  if (internal::Topple(heights_)) {
    return;
  }
  uint8_t& column{heights_[grain_.y][grain_.x]};
  if (grain_.z > LayersOf(column)) {
    grain_.z--;
  } else {
    column++;
    DropAGrain();
  }
}

void Sandpile::Draw(Frame& frame) const {
  frame.ClearVoxels();
  if (!has_begun_) {
    return;
  }
  internal::ForEachColumn([this, &frame](Voxel column) {
    uint8_t const layers{LayersOf(heights_[column.y][column.x])};
    frame.SetVoxelsZ(column.x, column.y, internal::LowestLayers(layers));
  });
  frame.SetVoxel(grain_.x, grain_.y, grain_.z);
}

}  // namespace ledcube
