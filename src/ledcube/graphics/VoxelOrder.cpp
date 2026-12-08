// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/graphics/VoxelOrder.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/bit.h>

#include "ledcube/Frame.h"

namespace ledcube {
namespace internal {
namespace {

using Word = utl::Bit<uint16_t>;

// The taps of x^9 + x^5 + 1.
constexpr uint16_t kTaps{0x110u};
// The states of the LFSR, every one of 9 bits but 0, and the voxels.
constexpr uint16_t kStates{511u};
constexpr uint16_t kVoxels{kStates + 1u};
// The 3 bits of a coordinate in the number of a voxel.
constexpr uint16_t kCoordinate{0x7u};
constexpr uint8_t kBitsPerCoordinate{3u};

uint8_t CoordinateOf(uint16_t voxel, Axis axis) {
  auto const index{static_cast<uint8_t>(axis)};
  auto const shift{static_cast<uint8_t>(index * kBitsPerCoordinate)};
  return static_cast<uint8_t>(Word::ReadBitGroup(voxel, kCoordinate, shift));
}

}  // namespace

Voxel VoxelOrder::Next() {
  uint16_t const voxel{(given_ < kStates) ? state_ : uint16_t{0u}};
  if (given_ < kStates) {
    bool const tap{Word::ReadBit(state_, 0u)};
    uint16_t const shifted{Word::ShiftDown(state_, 1u)};
    state_ = tap ? Word::ToggleBitGroup(shifted, kTaps) : shifted;
  }
  given_ = static_cast<uint16_t>(given_ + 1u);
  if (given_ == kVoxels) {
    given_ = 0u;
  }
  return Voxel{CoordinateOf(voxel, Axis::kX), CoordinateOf(voxel, Axis::kY),
               CoordinateOf(voxel, Axis::kZ)};
}

}  // namespace internal
}  // namespace ledcube
