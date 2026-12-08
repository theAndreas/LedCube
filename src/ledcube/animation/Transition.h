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
 * \brief How a Playlist passes into an entry: the picture shown before turns,
 *        voxel by voxel or plane by plane, into the first picture of the
 *        entry's animation, which starts to move once the transition is over.
 *
 * Each takes over every voxel exactly once, in the time the entry gives it.
 */
enum class Transition : uint8_t {
  kCut,        /*!< None: the animation at once, as without a transition. */
  kDissolve,   /*!< Voxel by voxel, in an order of chance. */
  kWipeDown,   /*!< Layer by layer from the top. */
  kWipeUp,     /*!< Layer by layer from the bottom. */
  kWipeAlongX, /*!< Plane by plane from x 0 to 7. */
  kWipeAlongY  /*!< Plane by plane from y 0 to 7. */
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_ANIMATION_TRANSITION_H_
