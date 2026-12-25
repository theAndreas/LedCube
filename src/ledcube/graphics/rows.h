// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief WriteRows(), every row of a frame written, and RowWhere(), a row of
 *        the voxels a condition lights.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_GRAPHICS_ROWS_H_
#define LEDCUBE_SRC_LEDCUBE_GRAPHICS_ROWS_H_

#include <Utl.h>
#include <stdint.h>
#include <utl/bit.h>

#include "ledcube/Frame.h"

namespace ledcube {
namespace internal {

// The row along x, as Frame::SetVoxelsX() takes it, of the voxels at each x
// for which `lights(x)` returns true; asked from x 0 on.
template <typename Lights>
uint8_t RowWhere(Lights lights) {
  uint8_t row{0u};
  for (uint_fast8_t i{0u}; i < kLedsPerSide; i++) {
    auto const x{static_cast<uint8_t>(i)};
    row = utl::Bit<uint8_t>::WriteBit(row, x, lights(x));
  }
  return row;
}

// Writes `row_from(start)` into each row along x of `frame`, given by its voxel
// at x 0, layer by layer; as each is written, what the frame held is gone.
template <typename RowFrom>
void WriteRows(Frame& frame, RowFrom row_from) {
  for (uint_fast8_t z{0u}; z < kLedsPerSide; z++) {
    for (uint_fast8_t y{0u}; y < kLedsPerSide; y++) {
      Voxel const start{0u, static_cast<uint8_t>(y), static_cast<uint8_t>(z)};
      frame.SetVoxelsX(start.y, start.z, row_from(start));
    }
  }
}

}  // namespace internal
}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_GRAPHICS_ROWS_H_
