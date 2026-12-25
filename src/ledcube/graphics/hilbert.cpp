// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/graphics/hilbert.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/bit.h>
#include <utl/utility.h>

#include "ledcube/Frame.h"
#include "ledcube/graphics/point.h"

namespace ledcube {
namespace internal {
namespace {

using Bits = utl::Bit<uint8_t>;

constexpr uint_fast8_t kBitsPerCoordinate{3u};

/*
 * The bits of `index` dealt out to the three axes in turn, from its highest:
 * Skilling's transposed index.
 */
Point Transposed(uint16_t index) {
  Point point{};
  for (uint_fast8_t bit{0u}; bit < kBitsPerCoordinate; bit++) {
    auto const first{static_cast<uint8_t>(bit * kAxes)};
    for (uint_fast8_t axis{0u}; axis < kAxes; axis++) {
      auto const from{static_cast<uint8_t>(first + (kAxes - 1u - axis))};
      bool const value{utl::Bit<uint16_t>::ReadBit(index, from)};
      point[axis] =
          Bits::WriteBit(point[axis], static_cast<uint8_t>(bit), value);
    }
  }
  return point;
}

// Undoes the Gray code across the axes.
void DecodeGray(Point& point) {
  uint8_t const carried{Bits::ShiftDown(point[kAxes - 1u], 1u)};
  for (uint_fast8_t axis{kAxes - 1u}; axis > 0u; axis--) {
    point[axis] = Bits::ToggleBitGroup(point[axis], point[axis - 1u]);
  }
  point[0] = Bits::ToggleBitGroup(point[0], carried);
}

// Undoes the turn of a part of the curve at `bit`: the lower bits of x are
// inverted, or change places with those of `axis`.
void Unturn(Point& point, uint8_t axis, uint8_t bit) {
  auto const lower{static_cast<uint8_t>(Bits::ToMask(bit) - 1u)};
  if (Bits::ReadBit(point[axis], bit)) {
    point[0] = Bits::ToggleBitGroup(point[0], lower);
  } else {
    uint8_t const differing{
        Bits::ReadBitGroup(Bits::ToggleBitGroup(point[0], point[axis]), lower)};
    point[0] = Bits::ToggleBitGroup(point[0], differing);
    point[axis] = Bits::ToggleBitGroup(point[axis], differing);
  }
}

}  // namespace

Voxel VoxelOnHilbertCurve(uint16_t index) {
  Point point{Transposed(index)};
  DecodeGray(point);
  for (uint_fast8_t bit{1u}; bit < kBitsPerCoordinate; bit++) {
    for (uint_fast8_t axis{kAxes}; axis > 0u; axis--) {
      Unturn(point, static_cast<uint8_t>(axis - 1u), static_cast<uint8_t>(bit));
    }
  }
  return Voxel{point[utl::to_underlying(Axis::kX)],
               point[utl::to_underlying(Axis::kY)],
               point[utl::to_underlying(Axis::kZ)]};
}

}  // namespace internal
}  // namespace ledcube
