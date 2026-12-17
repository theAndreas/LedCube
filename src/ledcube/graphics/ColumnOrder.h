// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief ColumnOrder, the 64 columns of the cube in an order that a key picks.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_GRAPHICS_COLUMNORDER_H_
#define LEDCUBE_SRC_LEDCUBE_GRAPHICS_COLUMNORDER_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {
namespace internal {

/*
 * The 64 columns of the cube in an order that a key picks, each column's
 * place in it at hand without going through those before: what lets columns
 * start one by one in an order of chance with no table of 64 in RAM; where
 * the voxels are taken in turn, VoxelOrder does. 2 bytes of RAM; the shuffle
 * of a round, 8 bytes, in flash.
 */
class ColumnOrder {
 public:
  // The order that the lowest 12 bits of `key` pick; its higher bits are not
  // read.
  explicit constexpr ColumnOrder(uint16_t key) : key_{key} {}

  // Returns the place, 0 to 63, of the column at the x and y of `column`;
  // its z is not read.
  uint8_t PlaceOf(Voxel column) const;

 private:
  uint16_t key_;
};

}  // namespace internal
}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_GRAPHICS_COLUMNORDER_H_
