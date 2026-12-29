// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Transition, how a Playlist passes from one entry's picture to the
 *        next's.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_ANIMATION_TRANSITION_H_
#define LEDCUBE_SRC_LEDCUBE_ANIMATION_TRANSITION_H_

#include <stdint.h>

namespace ledcube {

/*!
 * \brief How a Playlist passes into an entry, from the picture shown before
 *        into the first picture of the entry's animation.
 *
 * Each takes over every voxel exactly once.
 */
enum class Transition : uint8_t {
  kCut,        /*!< None: the animation at once. */
  kDissolve,   /*!< Voxel by voxel, in an order of chance. */
  kWipeDown,   /*!< Layer by layer from the top. */
  kWipeUp,     /*!< Layer by layer from the bottom. */
  kWipeAlongX, /*!< Plane by plane from x 0 to 7. */
  kWipeAlongY, /*!< Plane by plane from y 0 to 7. */
  kWipeAslant, /*!< Plane by plane from the corner 0, 0, 0 to its opposite. */
  kGrow,       /*!< Shell by shell, a ball that grows from the center. */
  kShrink,     /*!< Shell by shell from the corners to the center. */
  kSweep,      /*!< Sector by sector about the central axis, from x to y. */
  kBlocks,     /*!< In blocks of 2 x 2 x 2 voxels, here and there. */
  kPour        /*!< Down each column, which start one after another. */
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_ANIMATION_TRANSITION_H_
