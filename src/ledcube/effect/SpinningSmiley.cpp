// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/SpinningSmiley.h"

#include <Utl.h>
#include <avr/pgmspace.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/bit.h>
#include <utl/flash_span.h>

#include "ledcube/Frame.h"
#include "ledcube/math/sine.h"

namespace ledcube {
namespace {

using Settings = internal::SpinningSmileySettings;

/*
 * The columns of the smiley from the left, bit z for the voxel in layer z:
 *
 *   . . # # # # . .
 *   . # . . . . # .
 *   # . # . . # . #
 *   # . . . . . . #
 *   # . # . . # . #
 *   # . . # # . . #
 *   . # . . . . # .
 *   . . # # # # . .
 */
constexpr utl::array<uint8_t, kLedsPerSide> kSmiley PROGMEM{
    {0x3Cu, 0x42u, 0xA9u, 0x85u, 0x85u, 0xA9u, 0x42u, 0x3Cu}};

/*
 * The coordinate along an axis, rounded, of what lies `offset` from the middle:
 * half voxels times the wave of the plane's angle along that axis.
 */
uint8_t AlongTheAxis(int_fast16_t offset) {
  auto const parts{internal::kMiddleInWaveParts + offset + internal::kWavePeak};
  return static_cast<uint8_t>(parts / internal::kWaveRange);
}

}  // namespace

SpinningSmiley::SpinningSmiley(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void SpinningSmiley::Step() {
  angle_ = static_cast<uint8_t>(angle_ + Settings::kAnglePerStep);
}

void SpinningSmiley::Draw(Frame& frame) const {
  frame.ClearVoxels();
  int8_t const cosine{Cosine(angle_)};
  int8_t const sine{Sine(angle_)};
  for (uint_fast8_t column{0u}; column < kLedsPerSide; column++) {
    // The column's distance from the middle, -7 to 7 half voxels, is the
    // diameter of the circle it runs on, to either side.
    auto const half_voxels{
        static_cast<int_fast8_t>((2 * column) - kLastCoordinate)};
    uint8_t const x{
        AlongTheAxis(static_cast<int_fast16_t>(half_voxels * cosine))};
    uint8_t const y{
        AlongTheAxis(static_cast<int_fast16_t>(half_voxels * sine))};
    uint8_t const voxels{utl::flash_span<uint8_t>{kSmiley}[column]};
    // Two columns may fall onto one of the cube, aslant.
    frame.SetVoxelsZ(
        x, y, utl::Bit<uint8_t>::Combine(frame.GetVoxelsZ(x, y), voxels));
  }
}

}  // namespace ledcube
