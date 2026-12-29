// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief DrawWaves(), the surface of a water, for the effects that swim in it.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_WAVES_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_WAVES_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {
namespace internal {

// The layer the waves lie in, and how many voxels they have drifted toward x 0.
struct Waves {
  uint8_t z;
  uint8_t drift;
};

// The voxels from a wave to the next, after which they look as before.
constexpr uint8_t kVoxelsPerWave{4u};

/*
 * Lights the waves along both sides of the cube, at y 0 and 7: 3 voxels of each
 * 4, so that what swims between them is seen. Pre: the layer lies within the
 * cube.
 */
void DrawWaves(Frame& frame, Waves waves);

}  // namespace internal
}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_WAVES_H_
