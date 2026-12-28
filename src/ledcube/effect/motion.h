// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief A motion along one axis in quarters of a voxel, which bounces off the
 *        faces, for the effects whose things fly through the cube.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_MOTION_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_MOTION_H_

#include <stdint.h>

namespace ledcube {

/*! \cond */
namespace internal {

constexpr uint8_t kQuartersPerVoxel{4u};

/*
 * Along one axis: where a thing is, in quarters of a voxel from 0, and the
 * quarters it moves a step, below 0 toward 0.
 */
struct Motion {
  uint8_t quarters;
  int8_t speed;
};

/*
 * Moves `motion` a step on, between 0 and `most` quarters: a bound passed is
 * passed as far back, and the speed turns, as a ball bounces off a wall. Pre:
 * the speed is at most `most` either way, so that it turns back within them.
 */
void MoveAndBounce(Motion& motion, uint8_t most);

// The voxel of a place in quarters, rounded to the nearest, a half up.
uint8_t ToVoxel(uint8_t quarters);

// The coordinate a voxel nearer to `to` than `from` is, or `from` where it is
// there.
uint8_t Nearer(uint8_t from, uint8_t to);

}  // namespace internal
/*! \endcond */

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_MOTION_H_
