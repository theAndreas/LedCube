// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Error, the codes of the library's group of Utl's errors.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_ERROR_H_
#define LEDCUBE_SRC_LEDCUBE_ERROR_H_

#include <Utl.h>
#include <avr/pgmspace.h>
#include <stdint.h>
#include <utl/error_group.h>

namespace ledcube {

/*!
 * \brief What went wrong in a call of the library: the codes of its group,
 *        `ledcube`.
 *
 * A call that can fail returns a `utl::Status`, or a `utl::Result` where it
 * has a value to give, which holds one of these when it fails. A code
 * converts to a `utl::Error`, a `utl::Status` and a `utl::Result` by itself,
 * so a sketch compares with it as it is:
 *
 * \code{.cpp}
 * utl::Status const drawn{cube.Draw(DrawTheFrame)};
 * if (drawn == ledcube::Error::kWrongState) {
 *   // The frame drawn before waits to be shown: draw on the next call.
 * }
 * \endcode
 *
 * The group has no texts: an error prints as its code, `ledcube: 1`.
 */
enum class Error : uint8_t {
  kOutOfRange, /*!< A coordinate, circle, axis or direction out of range. */
  kWrongState, /*!< The state forbids the call, as Start() before Begin(). */
  kCount       /*!< No code: the number of codes, for utl::ErrorTable. */
};

/*!
 * \brief The name of the group, `"ledcube"`, in flash; its address is the
 *        group.
 */
// A declaration of a text in a C array, as coding-style.md T-20 keeps one,
// defined once in Error.cpp, as utl::ErrorGroup asks; there it is constexpr, so
// it is initialized at compile time (M-4).
// NOLINTNEXTLINE(modernize-avoid-c-arrays,bugprone-dynamic-static-initializers)
extern char const kErrorGroup[] PROGMEM;

/*!
 * \brief The entries of the codes, in flash: 3 bytes each on the Uno, and one
 *        for kCount.
 */
// A declaration: its definition in Error.cpp is constexpr, so it is
// initialized at compile time (M-4).
// NOLINTNEXTLINE(bugprone-dynamic-static-initializers)
extern utl::ErrorTable<Error> const kErrors PROGMEM;

/*!
 * \brief Returns the table of the codes, for the argument-dependent lookup by
 *        which a code converts to a `utl::Error`.
 */
constexpr utl::ErrorTable<Error> const& GetErrorTable(Error /*code*/) {
  return kErrors;
}

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_ERROR_H_
