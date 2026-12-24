// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief DrawSmallCube(), a cube of 2 x 2 x 2 voxels.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_SMALL_CUBE_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_SMALL_CUBE_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {
namespace internal {

// The last place of a small cube's corner along an axis, as it is 2 wide.
constexpr uint8_t kLastSmallCube{kLastCoordinate - 1u};

// Lights the 2 x 2 x 2 voxels from `corner` on. Pre: each coordinate of
// `corner` is at most kLastSmallCube.
void DrawSmallCube(Frame& frame, Voxel corner);

}  // namespace internal
}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_SMALL_CUBE_H_
