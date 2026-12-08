// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Sine() and Cosine() of an angle in 256ths of a turn, without `float`.
 *
 * An angle is a `uint8_t`: 64 is a quarter turn, 128 a half, and 256 wraps
 * around to 0 by itself, so that a sketch turns on by adding to it. The
 * result is the sine times 127, rounded: 127, not 128, stands for 1.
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

namespace ledcube {

/*! \brief A quarter turn, in 256ths of a turn. */
constexpr uint8_t kQuarterTurn{64u};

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
 * The sine of the angle a quarter turn further.
 *
 * \param[in] angle The angle, in 256ths of a turn.
 * \return -127 to 127: 127 at 0, 0 at a quarter turn, -127 at a half.
 */
int8_t Cosine(uint8_t angle);

/*! \cond */
namespace internal {

// The greatest value of Sine() and Cosine(), the range of their values, and
// the greatest coordinate of the cube, as kLastCoordinate of Frame.h, which
// this header of arithmetic does not include.
constexpr int16_t kWavePeak{127};
constexpr int16_t kWaveRange{2 * kWavePeak};
constexpr int16_t kTopCoordinate{7};

}  // namespace internal
/*! \endcond */

/*!
 * \brief Returns `wave`, a value of Sine() or Cosine(), as a coordinate of the
 *        cube, 0 to 7, rounded: -127 at 0, 127 at 7, and 0 at 4, as the middle,
 *        3.5, rounds up.
 *
 * \code{.cpp}
 * // A voxel on a circle about the central axis, at `angle`.
 * uint8_t const x{ledcube::ToCoordinate(ledcube::Cosine(angle))};
 * uint8_t const y{ledcube::ToCoordinate(ledcube::Sine(angle))};
 * \endcode
 *
 * \param[in] wave The value, -127 to 127.
 * \return (wave + 127) * 7 / 254, rounded.
 */
constexpr uint8_t ToCoordinate(int8_t wave) {
  // At most 254 * 7 + 127, 1905, within an int of 16 bits (T-19); half the
  // range added before the division rounds it.
  return static_cast<uint8_t>(
      (((wave + internal::kWavePeak) * internal::kTopCoordinate) +
       internal::kWavePeak) /
      internal::kWaveRange);
}

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_MATH_SINE_H_
