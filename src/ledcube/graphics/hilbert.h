// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief VoxelOnHilbertCurve(), a path through every voxel of the cube.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_GRAPHICS_HILBERT_H_
#define LEDCUBE_SRC_LEDCUBE_GRAPHICS_HILBERT_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {
namespace internal {

constexpr uint16_t kVoxelsOnHilbertCurve{512u};

/*
 * The voxel at `index` of the Hilbert curve of the third order, which passes
 * each of the 512 voxels once, each a neighbour of the one before at a face,
 * from 0, 0, 0 to a corner beside it. By Skilling's transformation of the
 * index, "Programming the Hilbert curve", 2004, with no table. Pre: `index` is
 * below kVoxelsOnHilbertCurve.
 */
Voxel VoxelOnHilbertCurve(uint16_t index);

}  // namespace internal
}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_GRAPHICS_HILBERT_H_
