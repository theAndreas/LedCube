// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief SquareRoot() of an integer, without `float`.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_MATH_SQUARE_ROOT_H_
#define LEDCUBE_SRC_LEDCUBE_MATH_SQUARE_ROOT_H_

#include <stdint.h>

namespace ledcube {
namespace internal {

// The square root of `value`, at most 65535, rounded down. It takes a turn of a
// loop of additions for each 1 of the result, so it is for small values.
uint8_t SquareRoot(uint_fast16_t value);

}  // namespace internal
}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_MATH_SQUARE_ROOT_H_
