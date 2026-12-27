// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Beside(), the coordinates a cell of the Game of Life counts its
 *        neighbours at, for the effects that play it.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_LIFE_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_LIFE_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {
namespace internal {

// A cell's coordinate and the one on each side of it.
constexpr uint8_t kAcross{3u};

// The coordinate `offset` - 1 from `coordinate`, wrapping around the edges.
constexpr uint8_t Beside(uint8_t coordinate, uint_fast8_t offset) {
  return static_cast<uint8_t>((coordinate + kLastCoordinate + offset) %
                              kLedsPerSide);
}

}  // namespace internal
}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_LIFE_H_
