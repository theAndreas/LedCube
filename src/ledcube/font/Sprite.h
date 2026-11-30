// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef LEDCUBE_SRC_LEDCUBE_FONT_SPRITE_H_
#define LEDCUBE_SRC_LEDCUBE_FONT_SPRITE_H_

/*!
 * \file
 * \brief kSpriteTable, a proportional font from the space on.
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
 * \brief A proportional font: a sprite for each character from the space, 0x20,
 *        to 0x7E, then the umlauts Ae, Oe, Ue, ae, oe and ue.
 *
 * A sprite is its width in columns, at most 5, its height, 8, and its 5
 * columns from left to right, a column one byte whose least significant bit
 * is the top pixel; the columns beyond its width are 0. The table lies in
 * flash, so a byte is read with `pgm_read_byte(&kSpriteTable[index][byte])`.
 */
// A declaration: its definition in the .cpp is constexpr, so it is
// initialized at compile time (M-4).
// NOLINTNEXTLINE(bugprone-dynamic-static-initializers)
extern etl::array<etl::array<uint8_t, 7>, 101> const kSpriteTable;

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_FONT_SPRITE_H_
