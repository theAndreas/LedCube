// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Turned(), a point of a plane turned about its origin, without `float`.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_MATH_TURN_H_
#define LEDCUBE_SRC_LEDCUBE_MATH_TURN_H_

#include <stdint.h>

namespace ledcube {
namespace internal {

// A place in a plane, along two axes across each other.
struct PlanePoint {
  int16_t u;
  int16_t v;
};

/*
 * `point` turned about 0 by `angle`, from u toward v, truncated toward 0. Pre:
 * u and v are at most 128 either way, so that a product is at most 128 * 127
 * and the sum of two, 32512, within an int of 16 bits (T-19).
 */
PlanePoint Turned(PlanePoint point, uint8_t angle);

}  // namespace internal
}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_MATH_TURN_H_
