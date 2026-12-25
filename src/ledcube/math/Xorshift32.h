// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Xorshift32, Utl's generator of pseudo-random numbers.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_MATH_XORSHIFT32_H_
#define LEDCUBE_SRC_LEDCUBE_MATH_XORSHIFT32_H_

#include <Utl.h>
#include <utl/xorshift32.h>

namespace ledcube {

/*!
 * \brief The generator of pseudo-random numbers that the random effects and a
 *        shuffled Playlist draw from: Utl's, 4 bytes of RAM.
 *
 * \code{.cpp}
 * ledcube::Xorshift32 generator{static_cast<uint32_t>(analogRead(A0))};
 * uint32_t const column{generator.Below(8u)};  // 0 to 7
 * \endcode
 */
// An alias, not a using-declaration, which Doxygen passes over: the type is
// documented here (S-1).
// NOLINTNEXTLINE(readability-redundant-qualified-alias)
using Xorshift32 = utl::Xorshift32;

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_MATH_XORSHIFT32_H_
