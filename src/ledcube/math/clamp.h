// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Clamp(), a value kept within a range, as std::clamp().
 */

#ifndef LEDCUBE_SRC_LEDCUBE_MATH_CLAMP_H_
#define LEDCUBE_SRC_LEDCUBE_MATH_CLAMP_H_

#include <Utl.h>
#include <utl/min_max.h>

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * `value` kept within `least` and `most`: `least` where it lies below, `most`
 * where above, else itself, as std::clamp() of C++17, which C++11 lacks, and
 * by value, as utl::Min() and utl::Max(). Pre: `least` is not above `most`.
 */
template <typename Value>
constexpr Value Clamp(Value const& value, Value const& least,
                      Value const& most) {
  return utl::Min(utl::Max(value, least), most);
}

}  // namespace internal
/*! \endcond */

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_MATH_CLAMP_H_
