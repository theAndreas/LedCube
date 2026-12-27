// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Plasma.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/graphics/rows.h"
#include "ledcube/math/sine.h"

namespace ledcube {
namespace {

using Settings = internal::PlasmaSettings;

// The angle of a wave from a voxel to the next, in 256ths of a turn: the waves
// along x, y and z are 12.8, 16 and 10.7 voxels long.
constexpr uint8_t kAngleAlongX{20u};
constexpr uint8_t kAngleAlongY{16u};
constexpr uint8_t kAngleAlongZ{24u};
constexpr uint8_t kAngleAlongTheDiagonal{12u};

// How often each wave passes a voxel in a round; the one along y runs the other
// way.
constexpr uint8_t kPassesAlongX{1u};
constexpr uint8_t kPassesAlongY{2u};
constexpr uint8_t kPassesAlongZ{3u};
constexpr uint8_t kPassesAlongTheDiagonal{2u};

// The voxels of the row through `start` that the surface lights at `phase`.
uint8_t RowThrough(Voxel start, uint8_t phase) {
  auto const along_y{
      static_cast<uint8_t>((kAngleAlongY * start.y) - (kPassesAlongY * phase))};
  auto const along_z{
      static_cast<uint8_t>((kAngleAlongZ * start.z) + (kPassesAlongZ * phase))};
  // The same along the row.
  auto const across{static_cast<int_fast16_t>(Sine(along_y) + Sine(along_z))};
  return internal::RowWhere([start, phase, across](uint8_t x) {
    auto const along_x{
        static_cast<uint8_t>((kAngleAlongX * x) + (kPassesAlongX * phase))};
    auto const from_the_corner{static_cast<uint8_t>(x + start.y + start.z)};
    auto const diagonal{
        static_cast<uint8_t>((kAngleAlongTheDiagonal * from_the_corner) +
                             (kPassesAlongTheDiagonal * phase))};
    auto const sum{
        static_cast<int_fast16_t>(across + Sine(along_x) + Sine(diagonal))};
    return (sum > -int16_t{Settings::kThickness}) &&
           (sum < int16_t{Settings::kThickness});
  });
}

}  // namespace

Plasma::Plasma(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void Plasma::Step() {
  phase_ = static_cast<uint8_t>(phase_ + Settings::kPhasePerStep);
}

void Plasma::Draw(Frame& frame) const {
  uint8_t const phase{phase_};
  internal::WriteRows(
      frame, [phase](Voxel start) { return RowThrough(start, phase); });
}

}  // namespace ledcube
