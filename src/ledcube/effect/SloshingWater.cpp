// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/SloshingWater.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/clamp.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/WaterSurface.h"
#include "ledcube/effect/columns.h"
#include "ledcube/effect/random.h"
#include "ledcube/math/distance.h"
#include "ledcube/math/sine.h"

namespace ledcube {
namespace {

using internal::Tilt;
using Settings = internal::SloshingWaterSettings;

constexpr int16_t kPartsPerVoxel{128};
constexpr uint8_t kLayersAtRest{kLedsPerSide / 2u};
// Half full, and half a voxel, so that a height is rounded.
constexpr int16_t kRestParts{(kLayersAtRest * kPartsPerVoxel) +
                             (kPartsPerVoxel / 2)};
static_assert((Settings::kSteepness * kLastCoordinate) <
                  (kLayersAtRest * kPartsPerVoxel),
              "tilted water that leaves no side dry and fills none");

// How high the water at rest lies in `column` above the middle, tilted by
// `tilt`, in 128ths of a voxel.
int16_t RestAt(Voxel column, Tilt tilt) {
  return static_cast<int16_t>(
      (tilt.x * internal::HalfVoxelsFromCenter(column.x)) +
      (tilt.y * internal::HalfVoxelsFromCenter(column.y)));
}

// A step on from `from` toward `to`.
int8_t Toward(int8_t from, int8_t to) {
  auto const way{static_cast<int16_t>(to - from)};
  constexpr int16_t kMost{Settings::kTiltPerStep};
  int16_t const step{utl::Clamp<int16_t>(way, -kMost, kMost)};
  return static_cast<int8_t>(from + step);
}

// `wave`, a value of Sine() or Cosine(), as the steepness along its axis.
int8_t SteepnessOf(int8_t wave) {
  return static_cast<int8_t>((Settings::kSteepness * wave) /
                             internal::kWavePeak);
}

// A side of chance, at least a quarter turn from `side`.
uint8_t AnotherSide(uint8_t side) {
  return static_cast<uint8_t>(side + kQuarterTurn +
                              internal::DrawnBelow(kHalfTurn + 1u));
}

}  // namespace

namespace internal {

void TiltUnder(Water& water, Tilt from, Tilt to) {
  Tilt const change{static_cast<int8_t>(to.x - from.x),
                    static_cast<int8_t>(to.y - from.y)};
  ForEachColumn([&water, change](Voxel column) {
    int16_t const sunk{RestAt(column, change)};
    water.heights[column.y][column.x] =
        static_cast<int16_t>(water.heights[column.y][column.x] - sunk);
    water.before[column.y][column.x] =
        static_cast<int16_t>(water.before[column.y][column.x] - sunk);
  });
}

}  // namespace internal

SloshingWater::SloshingWater(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void SloshingWater::Step() {
  if (waiting_ == 0u) {
    side_ = AnotherSide(side_);
    waiting_ = Settings::kStepsPerTilt;
  }
  waiting_--;
  Tilt const next{Toward(tilt_.x, SteepnessOf(Cosine(side_))),
                  Toward(tilt_.y, SteepnessOf(Sine(side_)))};
  internal::TiltUnder(water_, tilt_, next);
  tilt_ = next;
  internal::MoveOn(water_);
}

void SloshingWater::Draw(Frame& frame) const {
  internal::ForEachColumn([this, &frame](Voxel column) {
    auto const parts{static_cast<int16_t>(kRestParts + RestAt(column, tilt_) +
                                          water_.heights[column.y][column.x])};
    auto const layers{static_cast<int16_t>(parts / kPartsPerVoxel)};
    auto const height{
        static_cast<uint8_t>(utl::Clamp<int16_t>(layers, 0, kLedsPerSide))};
    frame.SetVoxelsZ(column.x, column.y, internal::LowestLayers(height));
  });
}

}  // namespace ledcube
