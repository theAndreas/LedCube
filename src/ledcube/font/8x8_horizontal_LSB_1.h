// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef LEDCUBE_SRC_LEDCUBE_FONT_8X8_HORIZONTAL_LSB_1_H_
#define LEDCUBE_SRC_LEDCUBE_FONT_8X8_HORIZONTAL_LSB_1_H_

/*!
 * \file
 * \brief kFont, a font of 8x8 pixels for every character code.
 */

// The AVR has no standard library, so the ETL is told so before its first
// header; a sketch that includes the ETL itself before this header defines it.
#ifndef ETL_NO_STL
#define ETL_NO_STL
#endif

#include <Embedded_Template_Library.h>
#include <etl/array.h>
#include <stdint.h>

namespace ledcube {

/*!
 * \brief A font of 8x8 pixels: a glyph for each of the 256 character codes.
 *
 * A glyph is 8 rows from top to bottom, a row one byte whose least
 * significant bit is the leftmost pixel. The table lies in flash, so a row is
 * read with `pgm_read_byte(&kFont[code][row])`.
 */
// A declaration: its definition in the .cpp is constexpr, so it is
// initialized at compile time (M-4).
// NOLINTNEXTLINE(bugprone-dynamic-static-initializers)
extern etl::array<etl::array<uint8_t, 8>, 256> const kFont;

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_FONT_8X8_HORIZONTAL_LSB_1_H_
