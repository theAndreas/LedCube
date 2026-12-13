// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief The brightness of the cube: its levels, and the share of a layer's
 *        time each lights it, by the lightness of CIE 1931.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_HARDWARE_BRIGHTNESS_H_
#define LEDCUBE_SRC_LEDCUBE_HARDWARE_BRIGHTNESS_H_

#include <stdint.h>

namespace ledcube {

/*!
 * \brief The full brightness of a cube that dims through Atmega328pTimer1; 0 is
 *        dark.
 *
 * 16 levels, so that a step looks as large as the one before it, as the
 * lightness of CIE 1931 has it: the middle level, 8, lights a layer a fifth of
 * its time, not half, which the eye would take for nearly the full. With
 * Atmega328pTimer1Oe the full is kMaxFineBrightness, and this level nearly
 * dark; the timer's own `kMaxBrightness` is the full with either.
 */
constexpr uint8_t kMaxBrightness{15u};

/*!
 * \brief The full brightness of a cube that dims through OE, as with
 *        Atmega328pTimer1Oe; 0 is dark.
 *
 * 256 levels, each 17th of them as bright as one of the 16: 17 times a level of
 * those is the same brightness here.
 */
constexpr uint8_t kMaxFineBrightness{255u};

namespace internal {

/*!
 * \brief Returns the share of a layer's time `level` lights it, in 65536ths.
 *
 * From a table of 16 entries in flash, 32 bytes. 0 at level 0, 65535 at the
 * full level; the darkest level, 1, is 484, 0.74% of the time.
 *
 * \param[in] level The level, 0 to kMaxBrightness.
 * \pre `level` is at most kMaxBrightness; beyond, it reads past the table.
 */
uint16_t ToLitFraction(uint8_t level);

/*!
 * \brief Returns the share of a layer's time `level` of 256 lights it, in
 *        65536ths.
 *
 * On a straight line between the two nearest levels of ToLitFraction(), so that
 * it takes no table of its own. 0 at level 0, 65535 at the full level; the
 * darkest level, 1, is 28, 0.04% of the time.
 *
 * \param[in] level The level, 0 to kMaxFineBrightness.
 */
uint16_t ToFineLitFraction(uint8_t level);

}  // namespace internal
}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_HARDWARE_BRIGHTNESS_H_
