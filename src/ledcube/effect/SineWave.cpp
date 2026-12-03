// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/SineWave.h"

#include <Utl.h>
#include <avr/pgmspace.h>
#include <stdint.h>
#include <utl/array.h>

#include "ledcube/Frame.h"
#include "ledcube/math/sine.h"

namespace ledcube {
namespace {

// 256 steps of the phase, a turn, each 1024 ms.
constexpr uint32_t kMillisecondsPerStep{4u};
// The columns on each side of the axis, along x and along y.
constexpr uint8_t kHalfSide{kLedsPerSide / 2u};
// Sine() is -127 to 127; plus 127 it is 0 to 254, a byte, and by 32 a layer,
// 0 to 7, as the README reckons a height.
constexpr int16_t kSineToPositive{127};
constexpr uint8_t kSinePerLayer{32u};

using Distances = utl::array<utl::array<uint8_t, kHalfSide>, kHalfSide>;

/*
 * The distance of a column to the central axis as an angle of the wave, for
 * a column i and j steps out from the axis along y and x:
 * round(32 * sqrt((2i + 1)^2 + (2j + 1)^2)) mod 256, as the distance in half
 * voxels, 32 steps each, so that a wave is 8 half voxels, 4 voxels, long. A
 * table of a quarter of the columns, as the others mirror it, rather than a
 * square root each time.
 */
constexpr Distances kDistances PROGMEM{{
    {{45, 101, 163, 226}},
    {{101, 136, 187, 244}},
    {{163, 187, 226, 19}},
    {{226, 244, 19, 61}},
}};

// The steps of `coordinate` out from the axis: 0 for 3 and 4, 3 for 0 and 7.
constexpr uint8_t StepsOut(uint8_t coordinate) {
  return (coordinate < kHalfSide)
             ? static_cast<uint8_t>((kHalfSide - 1u) - coordinate)
             : static_cast<uint8_t>(coordinate - kHalfSide);
}

uint8_t Height(uint8_t angle) {
  uint8_t const positive{static_cast<uint8_t>(Sine(angle) + kSineToPositive)};
  return static_cast<uint8_t>(positive / kSinePerLayer);
}

}  // namespace

void SineWave::Tick(uint32_t elapsed) {
  phase_ = static_cast<uint8_t>(elapsed / kMillisecondsPerStep);
}

void SineWave::Draw(Frame& frame) const {
  frame.ClearVoxels();
  for (uint8_t y{0u}; y < kLedsPerSide; y++) {
    for (uint8_t x{0u}; x < kLedsPerSide; x++) {
      uint8_t const distance{
          pgm_read_byte(&kDistances[StepsOut(y)][StepsOut(x)])};
      uint8_t const angle{static_cast<uint8_t>(phase_ - distance)};
      frame.SetVoxelFast(x, y, Height(angle));
    }
  }
}

}  // namespace ledcube
