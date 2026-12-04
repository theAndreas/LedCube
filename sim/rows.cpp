// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "sim/rows.h"

#include <stddef.h>
#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube::sim {

Rows ToRows(Frame const& frame) {
  Rows rows{};
  for (uint8_t z{0u}; z < kLedsPerSide; z++) {
    for (uint8_t y{0u}; y < kLedsPerSide; y++) {
      size_t const index{(static_cast<size_t>(z) * kLedsPerSide) + y};
      rows[index] = frame.GetVoxelsXFast(y, z);
    }
  }
  return rows;
}

}  // namespace ledcube::sim
