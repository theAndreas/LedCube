// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef LEDCUBE_SRC_LEDCUBE_TEXT_UTF8_H_
#define LEDCUBE_SRC_LEDCUBE_TEXT_UTF8_H_

/*!
 * \file
 * \brief DecodeUtf8(), which reads a code point of a UTF-8 text in flash or in
 *        RAM.
 */

#include <stddef.h>
#include <stdint.h>
#include <utl/flash_string_view.h>
#include <utl/string_view.h>

namespace ledcube {
/*! \cond */
namespace internal {

// What DecodeUtf8() gives for bytes that are no UTF-8, U+FFFD, as Unicode
// names it; no font has a glyph for it.
constexpr uint32_t kReplacementCharacter{0xFFFDu};

/*
 * Decodes the code point that starts at `*position` of `text` and moves
 * `*position` past it. Bytes that are no UTF-8, as a continuation without its
 * lead, a sequence the view cuts, an overlong form, a surrogate or one beyond
 * U+10FFFF, give kReplacementCharacter and move on by one byte, so that the
 * next is read on its own. `*position` lies below `text.size()`.
 */
uint32_t DecodeUtf8(utl::flash_string_view text, size_t* position);
// The same for a text in RAM.
uint32_t DecodeUtf8(utl::string_view text, size_t* position);

}  // namespace internal
/*! \endcond */
}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_TEXT_UTF8_H_
