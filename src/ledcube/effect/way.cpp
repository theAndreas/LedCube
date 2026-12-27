// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/way.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/graphics/point.h"

namespace ledcube {
namespace internal {

Voxel NextOn(uint8_t way, Voxel from) {
  Point point{PointOf(from)};
  uint8_t& coordinate{point[way / kWaysPerAxis]};
  bool const upward{(way % kWaysPerAxis) == 0u};
  coordinate =
      static_cast<uint8_t>(upward ? (coordinate + 1u) : (coordinate - 1u));
  return Voxel{point[0u], point[1u], point[2u]};
}

uint8_t LitBeside(Frame const& frame, Voxel voxel) {
  uint8_t lit{0u};
  for (uint_fast8_t way{0u}; way < kWays; way++) {
    Voxel const beside{NextOn(static_cast<uint8_t>(way), voxel)};
    if (IsInside(beside)) {
      lit = static_cast<uint8_t>(lit +
                                 frame.GetVoxel(beside.x, beside.y, beside.z));
    }
  }
  return lit;
}

}  // namespace internal
}  // namespace ledcube
