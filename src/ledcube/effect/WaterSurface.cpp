// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/WaterSurface.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/clamp.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/columns.h"
#include "ledcube/effect/random.h"
#include "ledcube/effect/way.h"

namespace ledcube {
namespace {

using Settings = internal::WaterSurfaceSettings;

constexpr uint8_t kPartsPerVoxel{128u};
constexpr uint8_t kLayerAtRest{kLastCoordinate / 2u};
// The most a column rises or sinks, so that the surface stays within the cube.
constexpr int16_t kMostHeight{(kLayerAtRest * kPartsPerVoxel) +
                              (kPartsPerVoxel / 2)};
static_assert(((2 * kMostHeight) / kPartsPerVoxel) == kLastCoordinate,
              "the highest wave reaches the top layer, and no further");
static_assert(Settings::kPush <= kMostHeight, "a push the water can take");

// The columns at the sides of a column, on the ways along x and y, the first
// four.
constexpr uint8_t kSides{4u};

int16_t Bounded(int16_t height) {
  return utl::Clamp<int16_t>(height, -kMostHeight, kMostHeight);
}

// The heights at the four sides of `column` together; beyond a wall, its own.
int16_t SumBeside(internal::WaterHeights const& heights, Voxel column) {
  int16_t sum{0};
  for (uint_fast8_t way{0u}; way < kSides; way++) {
    Voxel const beside{internal::NextOn(static_cast<uint8_t>(way), column)};
    Voxel const seen{internal::IsInside(beside) ? beside : column};
    sum = static_cast<int16_t>(sum + heights[seen.y][seen.x]);
  }
  return sum;
}

// The layer of the surface at `height`, rounded to the nearest.
uint8_t LayerAt(int16_t height) {
  return static_cast<uint8_t>((kMostHeight + height) / kPartsPerVoxel);
}

// Pushes `column` down by `by`.
void PushDown(internal::WaterHeights& heights, Voxel column, int16_t by) {
  heights[column.y][column.x] =
      Bounded(static_cast<int16_t>(heights[column.y][column.x] - by));
}

}  // namespace

namespace internal {

void MoveOn(Water& water) {
  WaterHeights const now{water.heights};
  ForEachColumn([&water, &now](Voxel column) {
    int16_t const height{now[column.y][column.x]};
    int16_t const before{water.before[column.y][column.x]};
    /*
     * The wave equation: as far on as in the step before, 2 * height - before,
     * and a quarter of the way to the four beside it, 4 * height less than
     * their sum. At most 448 + 448 + 448, far within 16 bits.
     */
    auto const drawn{SumBeside(now, column) / kSides};
    auto const moved{static_cast<int16_t>(height + drawn - before)};
    // Rounded down, it leaves waves of less than a quarter of a voxel, which
    // are not seen.
    auto const lost{static_cast<int16_t>(moved / Settings::kLossOf)};
    water.heights[column.y][column.x] =
        Bounded(static_cast<int16_t>(moved - lost));
  });
  water.before = now;
}

void Splash(Water& water, Voxel column) {
  PushDown(water.heights, column, Settings::kPush);
  for (uint_fast8_t way{0u}; way < kSides; way++) {
    Voxel const beside{NextOn(static_cast<uint8_t>(way), column)};
    if (IsInside(beside)) {
      PushDown(water.heights, beside, Settings::kPush / 2);
    }
  }
}

}  // namespace internal

WaterSurface::WaterSurface(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void WaterSurface::DropAnew() {
  uint8_t const x{internal::DrawnBelow(kLedsPerSide)};
  uint8_t const y{internal::DrawnBelow(kLedsPerSide)};
  drop_ = Voxel{x, y, kLastCoordinate};
}

void WaterSurface::Step() {
  internal::MoveOn(water_);
  if (waiting_ > 0u) {
    waiting_--;
    if (waiting_ == 0u) {
      DropAnew();
    }
    return;
  }
  if (drop_.z > LayerAt(water_.heights[drop_.y][drop_.x])) {
    drop_.z--;
  } else {
    internal::Splash(water_, drop_);
    waiting_ = Settings::kStepsBetweenDrops;
  }
}

void WaterSurface::Draw(Frame& frame) const {
  frame.ClearVoxels();
  internal::ForEachColumn([this, &frame](Voxel column) {
    int16_t const height{water_.heights[column.y][column.x]};
    frame.SetVoxel(column.x, column.y, LayerAt(height));
  });
  if (waiting_ == 0u) {
    frame.SetVoxel(drop_.x, drop_.y, drop_.z);
  }
}

}  // namespace ledcube
