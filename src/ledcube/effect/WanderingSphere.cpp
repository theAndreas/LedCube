// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/WanderingSphere.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/bit.h>

#include "ledcube/Frame.h"
#include "ledcube/math/sine.h"

namespace ledcube {
namespace {

using Settings = internal::WanderingSphereSettings;

// The times the radius swings a turn.
constexpr uint8_t kSwingsPerTurn{3u};
// The thickness of the shell, a voxel, in half voxels.
constexpr int_fast16_t kShell{2};

/*
 * `middle` and `reach` times `wave`, 1 for 127, in half voxels, rounded: a sum
 * of `middle` first keeps it positive, so that the division rounds down.
 */
int_fast16_t Swung(uint8_t middle, uint8_t reach, int8_t wave) {
  auto const parts{(middle * internal::kWavePeak) + (reach * wave)};
  return static_cast<int_fast16_t>((parts + (internal::kWavePeak / 2)) /
                                   internal::kWavePeak);
}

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
      Swung(kLastCoordinate, Settings::kFromTheAxis, Cosine(angle_))};
  int_fast16_t const center_y{
      Swung(kLastCoordinate, Settings::kFromTheAxis, Sine(angle_))};
  auto const swing{static_cast<uint8_t>(angle_ * kSwingsPerTurn)};
  int_fast16_t const radius{
      Swung(Settings::kRadius, Settings::kSwing, Sine(swing))};
  auto const inside{radius - kShell};
  // Each row is written, which darkens what the frame held before.
  for (uint_fast8_t z{0u}; z < kLedsPerSide; z++) {
    for (uint_fast8_t y{0u}; y < kLedsPerSide; y++) {
      auto const from_the_line{SquaredFrom(z, kLastCoordinate) +
                               SquaredFrom(y, center_y)};
      uint8_t row{0u};
      for (uint_fast8_t x{0u}; x < kLedsPerSide; x++) {
        auto const squared{from_the_line + SquaredFrom(x, center_x)};
        bool const on_the_shell{(squared <= (radius * radius)) &&
                                (squared > (inside * inside))};
        row = utl::Bit<uint8_t>::WriteBit(row, static_cast<uint8_t>(x),
                                          on_the_shell);
      }
      frame.SetVoxelsX(static_cast<uint8_t>(y), static_cast<uint8_t>(z), row);
    }
  }
}

}  // namespace ledcube
