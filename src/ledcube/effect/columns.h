// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief ForEachColumn(), a visit to each column of the cube, XOf() and YOf()
 *        of a column by its number, and LowestLayers(), a column filled up to a
 *        height.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_COLUMNS_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_COLUMNS_H_

#include <Utl.h>
#include <stdint.h>
#include <utl/bit.h>

#include "ledcube/Frame.h"

namespace ledcube {
namespace internal {

// Calls `visit(column)` for each column along z, given by its voxel of the
// bottom layer: row by row along x, for the effects that give each a height.
template <typename Visit>
void ForEachColumn(Visit visit) {
  for (uint_fast8_t y{0u}; y < kLedsPerSide; y++) {
    for (uint_fast8_t x{0u}; x < kLedsPerSide; x++) {
      visit(Voxel{static_cast<uint8_t>(x), static_cast<uint8_t>(y), 0u});
    }
  }
}

// Where the column of number `column` stands, 0 to 63, row by row along x.
constexpr uint8_t XOf(uint8_t column) {
  return static_cast<uint8_t>(column % kLedsPerSide);
}

constexpr uint8_t YOf(uint8_t column) {
  return static_cast<uint8_t>(column / kLedsPerSide);
}

// The lowest `height` voxels of a column, 0 to 8, as Frame::SetVoxelsZ() takes
// them: the bit above them less one, in 16 bits for a height of 8.
constexpr uint8_t LowestLayers(uint8_t height) {
  return static_cast<uint8_t>(utl::Bit<uint16_t>::ToMask(height) - 1u);
}

}  // namespace internal
}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_COLUMNS_H_
