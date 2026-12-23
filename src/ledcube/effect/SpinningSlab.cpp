// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/SpinningSlab.h"

#include <stdint.h>
#include <utl/bit.h>

#include "ledcube/Frame.h"
#include "ledcube/math/sine.h"

namespace ledcube {
namespace {

using Settings = internal::SpinningSlabSettings;

/*
 * Twice the distance of a coordinate from the axis, 3.5, so that it is a
 * whole number: -7 to 7, odd.
 */
constexpr int_fast8_t TwiceFromTheAxis(uint_fast8_t coordinate) {
  return static_cast<int_fast8_t>((2 * coordinate) - kLastCoordinate);
}

// The direction of the slab within a layer, as Cosine() and Sine() give it, a
// type of its own, so that the two cannot be swapped (FN-16).
struct Direction {
  int8_t cosine;
  int8_t sine;
};

/*
 * Whether the voxel at `x` and `y` of a layer lies at most a voxel from the
 * upright plane through the axis along `direction`. Its offsets from the axis
 * doubled, and the direction a wave of 127, give its distance across the plane
 * in 254ths of a voxel: within a voxel where that is at most 254, kWaveRange.
 */
bool IsWithinTheSlab(uint_fast8_t x, uint_fast8_t y, Direction direction) {
  // An int on every target, as the factors are promoted: at most 7 * 127 * 2.
  auto const along_y{TwiceFromTheAxis(y) * direction.cosine};
  auto const along_x{TwiceFromTheAxis(x) * direction.sine};
  auto const across{along_y - along_x};
  return (across <= internal::kWaveRange) && (across >= -internal::kWaveRange);
}

}  // namespace

SpinningSlab::SpinningSlab(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void SpinningSlab::Step() {
  angle_ = static_cast<uint8_t>(angle_ + Settings::kAnglePerStep);
}

void SpinningSlab::Draw(Frame& frame) const {
  Direction const direction{Cosine(angle_), Sine(angle_)};
  // Each layer the same: a row computed once is written into each, which
  // darkens what the frame held before.
  for (uint_fast8_t y{0u}; y < kLedsPerSide; y++) {
    uint8_t row{0u};
    for (uint_fast8_t x{0u}; x < kLedsPerSide; x++) {
      bool const lit{IsWithinTheSlab(x, y, direction)};
      row = utl::Bit<uint8_t>::WriteBit(row, static_cast<uint8_t>(x), lit);
    }
    for (uint_fast8_t z{0u}; z < kLedsPerSide; z++) {
      frame.SetVoxelsX(static_cast<uint8_t>(y), static_cast<uint8_t>(z), row);
    }
  }
}

}  // namespace ledcube
