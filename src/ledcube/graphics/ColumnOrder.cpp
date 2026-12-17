// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/graphics/ColumnOrder.h"

#include <Utl.h>
#include <avr/pgmspace.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/bit.h>
#include <utl/flash_span.h>

#include "ledcube/Frame.h"

namespace ledcube {
namespace internal {
namespace {

using Bits = utl::Bit<uint8_t>;
using Key = utl::Bit<uint16_t>;

// A coordinate's 3 bits, and those of the key of a round, as many.
constexpr uint8_t kCoordinateBits{0x7u};
constexpr uint8_t kBitsOfCoordinate{3u};
constexpr uint_fast8_t kRounds{4u};
// The function of a round: a shuffle of 0 to 7, which makes the network
// other than a sum of its keys.
constexpr utl::array<uint8_t, kLedsPerSide> kShuffle PROGMEM{
    {3u, 6u, 0u, 5u, 7u, 1u, 4u, 2u}};

}  // namespace

// A Feistel network of four rounds over a column's y and x, each round a
// permutation of the 64, so that every column has a place of its own.
uint8_t ColumnOrder::PlaceOf(Voxel column) const {
  utl::flash_span<uint8_t> const shuffle{kShuffle};
  uint_fast8_t left{column.y};
  uint_fast8_t right{column.x};
  for (uint_fast8_t round{0u}; round < kRounds; round++) {
    auto const position{static_cast<uint8_t>(round * kBitsOfCoordinate)};
    auto const key{static_cast<uint8_t>(
        Key::ReadBitGroup(key_, kCoordinateBits, position))};
    auto const keyed{
        Bits::ReadBitGroup(static_cast<uint8_t>(right + key), kCoordinateBits)};
    // A sum of 3 bits, which undoes as an exclusive or would.
    auto const mixed{static_cast<uint8_t>(left + shuffle[keyed])};
    left = right;
    right = Bits::ReadBitGroup(mixed, kCoordinateBits);
  }
  return Bits::Combine(
      Bits::ShiftUp(static_cast<uint8_t>(left), kBitsOfCoordinate),
      static_cast<uint8_t>(right));
}

}  // namespace internal
}  // namespace ledcube
