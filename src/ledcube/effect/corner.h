// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief The corners of the cube by their numbers, and the box that reaches
 *        inward from one.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_CORNER_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_CORNER_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {
namespace internal {

constexpr uint8_t kCorners{8u};

// The voxel of the corner of number `corner`, 0 to 7: bit 0 is set where it
// lies at 7 along x, bit 1 along y and bit 2 along z.
Voxel CornerVoxel(uint8_t corner);

/*
 * The corner opposite `corner` of the box in it that reaches `reach` voxels
 * inward along each axis, 0 for a box one voxel thick. Pre: `corner` is one
 * of the cube's, and each reach at most 7.
 */
Voxel Opposite(Voxel corner, Voxel reach);

}  // namespace internal
}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_CORNER_H_
