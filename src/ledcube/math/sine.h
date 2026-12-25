// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Sine() and Cosine() of an angle in 256ths of a turn, without `float`,
 *        and ToCoordinate() and ToCoordinateOnACircle(), which turn their value
 *        into a coordinate.
 *
 * An angle is a `uint8_t`: 64 is a quarter turn, 128 a half, and 256 wraps
 * around to 0 by itself, so that a sketch turns on by adding to it. In their
 * results, 127, not 128, stands for 1.
 *
 * \code{.cpp}
 * uint8_t phase{0};
 * // A height from 0 to 7 that rises and falls once each 64 calls.
 * uint8_t const z{static_cast<uint8_t>((ledcube::Sine(phase) + 127) / 32)};
 * phase = static_cast<uint8_t>(phase + 4);
 * \endcode
 */

#ifndef LEDCUBE_SRC_LEDCUBE_MATH_SINE_H_
#define LEDCUBE_SRC_LEDCUBE_MATH_SINE_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \brief A quarter turn, in 256ths of a turn. */
constexpr uint8_t kQuarterTurn{64u};
/*! \brief Half a turn, in 256ths of a turn. */
constexpr uint8_t kHalfTurn{2u * kQuarterTurn};

/*!
 * \brief Returns the sine of `angle` times 127, rounded.
 *
 * Reads a table of a quarter wave, 65 bytes of flash, and takes the other
 * quarters from it by symmetry.
 *
 * \param[in] angle The angle, in 256ths of a turn.
 * \return -127 to 127: 0 at 0, 127 at a quarter turn, -127 at three quarters.
 */
int8_t Sine(uint8_t angle);

/*!
 * \brief Returns the cosine of `angle` times 127, rounded.
 *
 * \param[in] angle The angle, in 256ths of a turn.
 * \return -127 to 127: 127 at 0, 0 at a quarter turn, -127 at a half.
 */
int8_t Cosine(uint8_t angle);

/*! \cond */
namespace internal {

// The greatest value of Sine() and Cosine(), and the range of their values.
constexpr int16_t kWavePeak{127};
constexpr int16_t kWaveRange{2 * kWavePeak};
// The middle of the cube, 3.5, in 254ths of a voxel, as Sine() gives them.
constexpr int16_t kMiddleInWaveParts{kWavePeak * kLastCoordinate};

/*
 * `wave` on a circle of `diameter` voxels, in 254ths of a voxel from the
 * cube's edge, half a step added, so that the division by the range rounds:
 * 120 to 889 + 889 + 127, 1905, within an int of 16 bits (T-19).
 */
constexpr int_fast16_t ScaledToRound(int8_t wave, uint8_t diameter) {
  return static_cast<int_fast16_t>(kMiddleInWaveParts + (diameter * wave) +
                                   kWavePeak);
}

/*
 * `middle` and `reach` times `wave`, 1 for 127, rounded: a sum of `middle`
 * first keeps it positive, so that the division rounds down. Pre: `reach` is
 * at most `middle`, and their sum at most 257, so that the parts stay within an
 * int of 16 bits (T-19).
 */
constexpr int_fast16_t Swung(uint8_t middle, uint8_t reach, int8_t wave) {
  return static_cast<int_fast16_t>(
      ((middle * kWavePeak) + (reach * wave) + (kWavePeak / 2)) / kWavePeak);
}

}  // namespace internal
/*! \endcond */

/*!
 * \brief Returns `wave`, a value of Sine() or Cosine(), as a coordinate on a
 *        circle of `diameter` voxels about the middle of the cube, rounded.
 *
 * A diameter of 7 gives ToCoordinate(), across the whole cube; a smaller one
 * keeps to the voxels about the middle, 3.5, as 3 gives 2 to 5 and 0 gives 4.
 *
 * \code{.cpp}
 * // A voxel on a circle of 3 voxels about the central axis, at `angle`.
 * uint8_t const x{ledcube::ToCoordinateOnACircle(ledcube::Cosine(angle), 3u)};
 * uint8_t const y{ledcube::ToCoordinateOnACircle(ledcube::Sine(angle), 3u)};
 * \endcode
 *
 * \pre `diameter` is at most 7, the cube's width less one; beyond, the result
 *      is undefined.
 * \param[in] wave The value, -127 to 127; -128, which no Sine() gives, still
 *                 within the cube.
 * \param[in] diameter The diameter of the circle, in voxels.
 * \return 3.5 + (diameter / 2) * (wave / 127), rounded.
 */
constexpr uint8_t ToCoordinateOnACircle(int8_t wave, uint8_t diameter) {
  return static_cast<uint8_t>(internal::ScaledToRound(wave, diameter) /
                              internal::kWaveRange);
}

/*!
 * \brief Returns `wave`, a value of Sine() or Cosine(), as a coordinate of the
 *        cube, 0 to 7, rounded.
 *
 * It gives 0 for -127, 7 for 127, and 4 for 0, as the middle, 3.5, rounds up.
 *
 * \code{.cpp}
 * // A voxel on a circle about the central axis, at `angle`.
 * uint8_t const x{ledcube::ToCoordinate(ledcube::Cosine(angle))};
 * uint8_t const y{ledcube::ToCoordinate(ledcube::Sine(angle))};
 * \endcode
 *
 * \param[in] wave The value, -127 to 127; -128, which no Sine() gives, is 0.
 * \return (wave + 127) * 7 / 254, rounded.
 */
constexpr uint8_t ToCoordinate(int8_t wave) {
  return ToCoordinateOnACircle(wave, kLastCoordinate);
}

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_MATH_SINE_H_
