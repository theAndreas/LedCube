// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief UnitOf(), the order in which a transition takes the voxels over.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_ANIMATION_TRANSITION_ORDER_H_
#define LEDCUBE_SRC_LEDCUBE_ANIMATION_TRANSITION_ORDER_H_

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Transition.h"

namespace ledcube {
namespace internal {

/*
 * The units `transition` takes over one after another, each in the same time: a
 * voxel each for a dissolve, and for the others what UnitOf() puts together. 0
 * for a cut.
 */
uint16_t UnitsOf(Transition transition);

/*
 * The unit of `transition`, from 0 on, with which it takes over `voxel`. 0 for
 * a cut and for a dissolve, whose order is a VoxelOrder. Pre: `voxel` lies
 * within the cube.
 */
uint8_t UnitOf(Transition transition, Voxel voxel);

}  // namespace internal
}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_ANIMATION_TRANSITION_ORDER_H_
