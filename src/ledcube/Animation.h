// Copyright 2017 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief What an animation is: a type that a Player ticks and draws.
 *
 * An animation is a class of its own, with no base, that has two functions:
 *
 * \code{.cpp}
 * class Rain {
 *  public:
 *   // Moves the drops on to where they are `elapsed` ms after the start.
 *   void Tick(uint32_t elapsed);
 *   // Draws the drops where they are, on the frame to show next.
 *   void Draw(ledcube::Frame& frame) const;
 * };
 * \endcode
 *
 * Tick() is given the time since the animation started, in milliseconds, as
 * a `uint32_t`, and changes what the animation holds; Draw() only draws it,
 * which is why it is `const`, on the frame it is given by reference. Apart,
 * a test on the host ticks it with a time of its own choosing and looks at
 * the frame it draws. The frame starts as a copy of the one shown, the last
 * picture of whatever was played before: an animation that draws only what
 * moves calls Frame::ClearVoxels() first. Its constructor is its start: a
 * Player makes it anew each time it starts it, with the arguments Start() is
 * given.
 *
 * A Player refuses, when compiling, a type without these two functions as
 * they are written here: a Tick() of a `uint16_t` would wrap after 65 s, and
 * a Draw() of a copy of the frame would draw on what no one sees.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_ANIMATION_H_
#define LEDCUBE_SRC_LEDCUBE_ANIMATION_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

// Whether Type has Tick() and Draw() as the file's block says, by their
// signatures: the first Check() is taken only where Type has a member of each
// that is, or as a template becomes, the one named; it takes a uint8_t
// exactly, the second only by a conversion.
template <typename Type>
class IsAnimation {
 private:
  // The members as the contract names them.
  template <typename Candidate>
  using TickMember = void (Candidate::*)(uint32_t);
  template <typename Candidate>
  using DrawMember = void (Candidate::*)(Frame&) const;

  template <typename Candidate,
            typename TickSignature =
                decltype(static_cast<TickMember<Candidate>>(&Candidate::Tick)),
            typename DrawSignature =
                decltype(static_cast<DrawMember<Candidate>>(&Candidate::Draw))>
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

// Whether each of Types is an animation.
template <typename... Types>
struct AreAnimations;

template <>
struct AreAnimations<> {
  static constexpr bool kValue{true};
};

template <typename First, typename... Rest>
struct AreAnimations<First, Rest...> {
  static constexpr bool kValue{IsAnimation<First>::kValue &&
                               AreAnimations<Rest...>::kValue};
};

}  // namespace internal
/*! \endcond */

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_ANIMATION_H_
