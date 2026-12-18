// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief The levels of a voxel's brightness, and the bit planes that show them.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_PICTURE_LEVEL_H_
#define LEDCUBE_SRC_LEDCUBE_PICTURE_LEVEL_H_

#include <stdint.h>

namespace ledcube {

/*!
 * \brief The bit planes of a Picture, each a Frame.
 *
 * A voxel's level is a code of as many bits, one in each plane: plane n lights
 * the voxel for 2^n fifteenths of its layer's time, so that the code is the
 * time lit in fifteenths.
 */
constexpr uint8_t kBitPlanes{4u};

/*!
 * \brief The full level of a voxel in a Picture; 0 is dark.
 *
 * 11 levels, each visibly brighter than the one below: the 16 levels of
 * kMaxBrightness, as the eye sees them, rounded to the nearest code of
 * kBitPlanes bits, those that come out alike taken once. The codes are 0, 1,
 * 2, 3, 4, 5, 7, 9, 10, 13 and 15: level 1 lights a voxel a fifteenth of the
 * time, level 5 a third.
 */
constexpr uint8_t kMaxLevel{10u};

namespace internal {

/*!
 * \brief Returns the code of `level`, its bit n lit in bit plane n.
 *
 * From a table of 11 bytes in flash.
 *
 * \param[in] level The level.
 * \pre `level` is at most kMaxLevel; beyond, it reads past the table.
 */
uint8_t ToCode(uint8_t level);

/*!
 * \brief Returns the level whose code is `code`.
 *
 * For a code no level has, the least level whose code lies above it, and
 * kMaxLevel above the code of kMaxLevel.
 *
 * \param[in] code The code, a bit of each bit plane.
 */
uint8_t ToLevel(uint8_t code);

}  // namespace internal
}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_PICTURE_LEVEL_H_
