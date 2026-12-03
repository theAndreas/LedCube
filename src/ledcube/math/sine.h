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

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_MATH_SINE_H_
