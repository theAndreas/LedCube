// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Traits of types, for the checks the library makes when compiling.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_ANIMATION_TRAITS_H_
#define LEDCUBE_SRC_LEDCUBE_ANIMATION_TRAITS_H_

#include <stdint.h>

namespace ledcube {

/*! \cond */
namespace internal {

// Whether Type can be made of nothing, by its default constructor, as
// std::is_default_constructible, which the AVR has not; Utl has its traits in
// a namespace of its own. Named in the style of this project, kValue for
// value. The first Check() is taken only where Type can be made so.
template <typename Type>
class IsDefaultConstructible {
 private:
  template <typename Candidate, typename Made = decltype(Candidate())>
  static constexpr bool Check(uint8_t /*preferred*/) {
    return true;
  }
  template <typename Candidate>
  static constexpr bool Check(uint16_t /*otherwise*/) {
    return false;
  }

 public:
  static constexpr bool kValue{Check<Type>(uint8_t{0u})};
};

// Whether First and Second are the same type, as std::is_same, which the AVR
// has not; Utl keeps its own in its namespace internal, no part of its API.
template <typename First, typename Second>
struct IsSame {
  static constexpr bool kValue{false};
};

template <typename Type>
struct IsSame<Type, Type> {
  static constexpr bool kValue{true};
};

// Whether Trait holds for each of Types, as std::conjunction of
// Trait<Types>..., from C++17; true for no type.
template <template <typename> class Trait, typename... Types>
struct AllOf;

template <template <typename> class Trait>
struct AllOf<Trait> {
  static constexpr bool kValue{true};
};

template <template <typename> class Trait, typename First, typename... Rest>
struct AllOf<Trait, First, Rest...> {
  static constexpr bool kValue{Trait<First>::kValue &&
                               AllOf<Trait, Rest...>::kValue};
};

}  // namespace internal
/*! \endcond */

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_ANIMATION_TRAITS_H_
