// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief SquaredDistanceToCenter(), the distance of a voxel to the center of
 *        the cube, squared, without a square root.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_MATH_DISTANCE_H_
#define LEDCUBE_SRC_LEDCUBE_MATH_DISTANCE_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

// The coordinate's distance to the center in half voxels, signed: the center
// lies between the voxels 3 and 4, so that 2 * coordinate - 7 is a whole
// number, -7 to 7.
constexpr int8_t HalfVoxelsFromCenter(uint8_t coordinate) {
  return static_cast<int8_t>((2 * static_cast<int16_t>(coordinate)) -
                             (kLedsPerSide - 1));
}

// At most 128 * 128 within the int of 16 bits, whatever the coordinate.
constexpr uint8_t Squared(int8_t value) {
  return static_cast<uint8_t>(value * value);
}

constexpr uint8_t SquaredHalfVoxelsFromCenter(uint8_t coordinate) {
  return Squared(HalfVoxelsFromCenter(coordinate));
}

}  // namespace internal
/*! \endcond */

/*!
 * \brief Returns the squared distance of the voxel at `x`, `y`, `z` to the
 *        center of the cube, in half voxels.
 *
 * In half voxels, as the center lies between two voxels on each axis: so the
 * distance along each is a whole number, 1, 3, 5 or 7, and its square fits
 * into a byte. The sum of three odd squares is 3 more than a multiple of 8, so
 * the result takes the values 3, 11, 19 and so on. A sphere about the center
 * holds the voxels up to its radius squared, with no square root:
 *
 * \code{.cpp}
 * bool const inside{ledcube::SquaredDistanceToCenter(x, y, z) <= (5 * 5)};
 * \endcode
 *
 * \param[in] x The voxel's x.
 * \param[in] y The voxel's y.
 * \param[in] z The voxel's z.
 * \return 3 next to the center to 147 at a corner.
 * \pre Each coordinate is below kLedsPerSide; beyond, the result means nothing.
 */
constexpr uint8_t SquaredDistanceToCenter(uint8_t x, uint8_t y, uint8_t z) {
  return static_cast<uint8_t>(internal::SquaredHalfVoxelsFromCenter(x) +
                              internal::SquaredHalfVoxelsFromCenter(y) +
                              internal::SquaredHalfVoxelsFromCenter(z));
}

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_MATH_DISTANCE_H_
