// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief VoxelOrder, every voxel of the cube once, in an order of chance.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_GRAPHICS_VOXELORDER_H_
#define LEDCUBE_SRC_LEDCUBE_GRAPHICS_VOXELORDER_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {
namespace internal {

constexpr uint16_t kVoxelsInOrder{kLedsPerSide * kLedsPerSide * kLedsPerSide};

/*
 * Every voxel of the cube once, in an order of chance: the states of an LFSR
 * of 9 bits, every one but 0, from the one it starts at, each the number of a
 * voxel, x in its lowest 3 bits, then y, then z; the voxel 0, which it never
 * gives, last. What a dissolve and a random fill take over in turn. 4 bytes
 * of RAM.
 */
class VoxelOrder {
 public:
  // Starts at the state `start`. Pre: `start` is 1 to 511.
  explicit constexpr VoxelOrder(uint16_t start) : state_{start} {}

  // Returns the next voxel of the order. Pre: called 512 times at most.
  Voxel Next();

 private:
  uint16_t state_;
  // The voxels given so far, of the 512 of a round.
  uint16_t given_{0u};
};

}  // namespace internal
}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_GRAPHICS_VOXELORDER_H_
