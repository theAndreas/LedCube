// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Places along an axis from the center of the cube, in parts of half a
 *        voxel, for the effects that turn what they draw about it.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_FROM_CENTER_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_FROM_CENTER_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {
namespace internal {

// Places are in eighths of half a voxel, fine enough to turn them.
constexpr int16_t kPartsPerHalfVoxel{8};
// How far a face of the cube is from its center.
constexpr int16_t kFaceFromCenter{kLedsPerSide * kPartsPerHalfVoxel};

// The voxel's coordinate at `place` from the center. Pre: `place` is at least
// -kFaceFromCenter and below kFaceFromCenter, and so within the cube.
constexpr uint8_t ToVoxelAt(int16_t place) {
  return static_cast<uint8_t>((place + kFaceFromCenter) /
                              (2 * kPartsPerHalfVoxel));
}

}  // namespace internal
}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_FROM_CENTER_H_
