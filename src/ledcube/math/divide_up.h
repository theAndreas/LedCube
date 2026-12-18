// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief DivideUp(), a division of whole numbers rounded up.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_MATH_DIVIDE_UP_H_
#define LEDCUBE_SRC_LEDCUBE_MATH_DIVIDE_UP_H_

#include <stdint.h>

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * `dividend` by `divisor`, rounded up: the least whole number that, times
 * `divisor`, is at least `dividend`. Pre: `divisor` is above 0, and the sum of
 * both stays within 32 bits.
 */
constexpr uint32_t DivideUp(uint32_t dividend, uint32_t divisor) {
  return (dividend + divisor - 1u) / divisor;
}

}  // namespace internal
/*! \endcond */

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_MATH_DIVIDE_UP_H_
