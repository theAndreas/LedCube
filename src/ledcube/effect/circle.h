// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief OnTheCircle(), the voxel on a circle about the central axis.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_CIRCLE_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_CIRCLE_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {
namespace internal {

// The voxel of layer `z` on the circle of radius 3.5 about the central axis,
// at `angle`, in 256ths of a turn counterclockwise from x towards y: where
// Cosine() and Sine() place it, by ToCoordinate(), for the effects that turn
// about the axis.
Voxel OnTheCircle(uint8_t angle, uint8_t z);

}  // namespace internal
}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_CIRCLE_H_
