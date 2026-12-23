// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/CosineSurface.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/math/sine.h"

namespace ledcube {
namespace {

using Settings = internal::CosineSurfaceSettings;

/*
 * The sum of two cosines is -254 to 254; plus 254 it is 0 to 508, and the
 * layer its 7 / 508ths, rounded, so that the top layer is reached as often as
 * the bottom one.
 */
constexpr int16_t kSumToPositive{254};
constexpr uint16_t kSumRange{508u};
// Half of kSumRange, so that the division rounds.
constexpr uint16_t kHalfALayer{kSumRange / 2u};

uint8_t AngleAt(uint8_t coordinate, uint8_t phase) {
  return static_cast<uint8_t>((coordinate * Settings::kAnglePerVoxel) + phase);
}

uint8_t Height(uint8_t x, uint8_t y, uint8_t phase) {
  auto const sum{static_cast<int_fast16_t>(Cosine(AngleAt(x, phase)) +
                                           Cosine(AngleAt(y, phase)))};
  auto const positive{static_cast<uint_fast16_t>(sum + kSumToPositive)};
  // At most 508 * 7 + 254, 3810, within an int of 16 bits (T-19).
  auto const scaled{
      static_cast<uint_fast16_t>((positive * kLastCoordinate) + kHalfALayer)};
  return static_cast<uint8_t>(scaled / kSumRange);
}

}  // namespace

CosineSurface::CosineSurface(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void CosineSurface::Step() {
  phase_ = static_cast<uint8_t>(phase_ + Settings::kPhasePerStep);
}

void CosineSurface::Draw(Frame& frame) const {
  frame.ClearVoxels();
  for (uint_fast8_t y{0u}; y < kLedsPerSide; y++) {
    for (uint_fast8_t x{0u}; x < kLedsPerSide; x++) {
      auto const column_x{static_cast<uint8_t>(x)};
      auto const column_y{static_cast<uint8_t>(y)};
      frame.SetVoxel(column_x, column_y, Height(column_x, column_y, phase_));
    }
  }
}

}  // namespace ledcube
