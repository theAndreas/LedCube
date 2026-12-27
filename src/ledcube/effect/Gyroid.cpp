// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Gyroid.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/graphics/rows.h"
#include "ledcube/math/sine.h"

namespace ledcube {
namespace {

using Settings = internal::GyroidSettings;

// How often the surface wanders through its own length along each axis in a
// round.
constexpr uint8_t kRoundsAlongX{1u};
constexpr uint8_t kRoundsAlongY{2u};
constexpr uint8_t kRoundsAlongZ{3u};

// The sine and the cosine of an angle.
struct Wave {
  int8_t sine;
  int8_t cosine;
};

// The wave at `coordinate` along an axis on which the surface has wandered on
// by the angle `wandered`.
Wave WaveAt(uint8_t coordinate, uint8_t wandered) {
  auto const angle{
      static_cast<uint8_t>((Settings::kAnglePerVoxel * coordinate) + wandered)};
  return Wave{Sine(angle), Cosine(angle)};
}

/*
 * Half the product of `sine` and `cosine`, at most 8064 either way, so that the
 * sum of three, at most 24192, stays within an int of 16 bits (T-19).
 */
int16_t HalfProduct(int8_t sine, int8_t cosine) {
  return static_cast<int16_t>((sine * cosine) / 2);
}

// The voxels of the row through `start` that the surface lights at `phase`.
uint8_t RowThrough(Voxel start, uint8_t phase) {
  Wave const y{WaveAt(start.y, static_cast<uint8_t>(kRoundsAlongY * phase))};
  Wave const z{WaveAt(start.z, static_cast<uint8_t>(kRoundsAlongZ * phase))};
  // The same along the row.
  int16_t const across{HalfProduct(y.sine, z.cosine)};
  return internal::RowWhere([y, z, across, phase](uint8_t place) {
    Wave const x{WaveAt(place, static_cast<uint8_t>(kRoundsAlongX * phase))};
    auto const sum{static_cast<int_fast16_t>(across +
                                             HalfProduct(x.sine, y.cosine) +
                                             HalfProduct(z.sine, x.cosine))};
    return (sum > -int16_t{Settings::kThickness}) &&
           (sum < int16_t{Settings::kThickness});
  });
}

}  // namespace

Gyroid::Gyroid(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void Gyroid::Step() {
  phase_ = static_cast<uint8_t>(phase_ + Settings::kPhasePerStep);
}

void Gyroid::Draw(Frame& frame) const {
  uint8_t const phase{phase_};
  internal::WriteRows(
      frame, [phase](Voxel start) { return RowThrough(start, phase); });
}

}  // namespace ledcube
