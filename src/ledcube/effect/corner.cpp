// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/corner.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/bit.h>

#include "ledcube/Frame.h"

namespace ledcube {
namespace internal {
namespace {

// The bits of a corner's number.
constexpr uint8_t kXBit{0u};
constexpr uint8_t kYBit{1u};
constexpr uint8_t kZBit{2u};

uint8_t Inward(uint8_t coordinate, uint8_t reach) {
  return (coordinate == 0u) ? reach
                            : static_cast<uint8_t>(kLastCoordinate - reach);
}

}  // namespace

Voxel CornerVoxel(uint8_t corner) {
  auto const along{[corner](uint8_t bit) {
    return utl::Bit<uint8_t>::ReadBit(corner, bit) ? kLastCoordinate
                                                   : uint8_t{0u};
  }};
  return Voxel{along(kXBit), along(kYBit), along(kZBit)};
}

Voxel Opposite(Voxel corner, Voxel reach) {
  return Voxel{Inward(corner.x, reach.x), Inward(corner.y, reach.y),
               Inward(corner.z, reach.z)};
}

}  // namespace internal
}  // namespace ledcube
