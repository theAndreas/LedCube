// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/BitPatterns.h"

#include <Utl.h>
#include <avr/pgmspace.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/bit.h>
#include <utl/flash_span.h>

#include "ledcube/Frame.h"

namespace ledcube {
namespace {

using Bits = utl::Bit<uint8_t>;

// Whether a pattern lights `voxel` after `time` steps.
using Pattern = bool (*)(Voxel voxel, uint8_t time);

// The bit of x ^ y ^ z plus the time that lights a band, 4 voxels wide.
constexpr uint8_t kBandBit{2u};
// The squares of the checkerboard are 1, 2 and 4 voxels wide, each for 8
// steps.
constexpr uint8_t kSquareSizes{3u};
constexpr uint8_t kStepsPerSquareSize{8u};
// A plane across the diagonal lights each sum that is a multiple of 4.
constexpr uint8_t kPlaneSpacing{4u};

uint8_t XorOf(Voxel voxel) {
  return Bits::ToggleBitGroup(Bits::ToggleBitGroup(voxel.x, voxel.y), voxel.z);
}

bool XorBands(Voxel voxel, uint8_t time) {
  auto const band{static_cast<uint8_t>(XorOf(voxel) + time)};
  return Bits::ReadBit(band, kBandBit);
}

// The voxels of which no two coordinates share a bit, the layer at z showing
// the one `time` layers below it, through the bottom to the top.
bool SierpinskiTetrahedron(Voxel voxel, uint8_t time) {
  auto const below{static_cast<uint8_t>(static_cast<uint8_t>(voxel.z - time) %
                                        kLedsPerSide)};
  uint8_t const shared{Bits::Combine(Bits::ReadBitGroup(voxel.x, voxel.y),
                                     Bits::ReadBitGroup(voxel.y, below),
                                     Bits::ReadBitGroup(below, voxel.x))};
  return shared == 0u;
}

// Bit k of x ^ y ^ z is a checkerboard whose squares are 2^k voxels wide.
bool Checkerboard(Voxel voxel, uint8_t time) {
  auto const size_bit{
      static_cast<uint8_t>((time / kStepsPerSquareSize) % kSquareSizes)};
  return Bits::ReadBit(XorOf(voxel), size_bit);
}

bool DiagonalPlanes(Voxel voxel, uint8_t time) {
  auto const sum{static_cast<uint8_t>(voxel.x + voxel.y + voxel.z + time)};
  return (sum % kPlaneSpacing) == 0u;
}

// The patterns in the order they are shown.
constexpr utl::array<Pattern, 4u> kPatternTable PROGMEM{
    {&XorBands, &SierpinskiTetrahedron, &Checkerboard, &DiagonalPlanes}};

}  // namespace

void BitPatterns::Step() {
  if (IsDone()) {
    return;
  }
  time_++;
  if (time_ == kStepsPerPattern) {
    time_ = 0u;
    pattern_++;
  }
}

void BitPatterns::Draw(Frame& frame) const {
  if (IsDone()) {
    frame.ClearVoxels();
    return;
  }
  static_assert(kPatternTable.size() == kPatterns, "a pattern each");
  Pattern const lights{utl::flash_span<Pattern>{kPatternTable}[pattern_]};
  for (uint_fast8_t z{0u}; z < kLedsPerSide; z++) {
    for (uint_fast8_t y{0u}; y < kLedsPerSide; y++) {
      uint8_t row{0u};
      for (uint_fast8_t x{0u}; x < kLedsPerSide; x++) {
        Voxel const voxel{static_cast<uint8_t>(x), static_cast<uint8_t>(y),
                          static_cast<uint8_t>(z)};
        row = Bits::WriteBit(row, voxel.x, lights(voxel, time_));
      }
      frame.SetVoxelsX(static_cast<uint8_t>(y), static_cast<uint8_t>(z), row);
    }
  }
}

}  // namespace ledcube
