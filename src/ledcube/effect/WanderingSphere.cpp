// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/WanderingSphere.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/graphics/rows.h"
#include "ledcube/math/sine.h"

namespace ledcube {
namespace {

using Settings = internal::WanderingSphereSettings;

// The times the radius swings a turn.
constexpr uint8_t kSwingsPerTurn{3u};
// The thickness of the shell, a voxel, in half voxels.
constexpr int_fast16_t kShell{2};

// The squared distance of `coordinate` to `center`, given in half voxels.
int_fast16_t SquaredFrom(uint_fast8_t coordinate, int_fast16_t center) {
  auto const distance{static_cast<int_fast16_t>(2u * coordinate) - center};
  return static_cast<int_fast16_t>(distance * distance);
}

}  // namespace

WanderingSphere::WanderingSphere(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void WanderingSphere::Step() {
  angle_ = static_cast<uint8_t>(angle_ + Settings::kAnglePerStep);
}

void WanderingSphere::Draw(Frame& frame) const {
  int_fast16_t const center_x{
      internal::Swung(kLastCoordinate, Settings::kFromTheAxis, Cosine(angle_))};
  int_fast16_t const center_y{
      internal::Swung(kLastCoordinate, Settings::kFromTheAxis, Sine(angle_))};
  auto const swing{static_cast<uint8_t>(angle_ * kSwingsPerTurn)};
  int_fast16_t const radius{
      internal::Swung(Settings::kRadius, Settings::kSwing, Sine(swing))};
  auto const inside{radius - kShell};
  // Each row is written, which darkens what the frame held before.
  internal::WriteRows(frame, [center_x, center_y, radius, inside](Voxel start) {
    auto const from_the_line{SquaredFrom(start.z, kLastCoordinate) +
                             SquaredFrom(start.y, center_y)};
    return internal::RowWhere([from_the_line, center_x, radius,
                               inside](uint8_t x) {
      auto const squared{from_the_line + SquaredFrom(x, center_x)};
      return (squared <= (radius * radius)) && (squared > (inside * inside));
    });
  });
}

}  // namespace ledcube
