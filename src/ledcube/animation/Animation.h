// Copyright 2017 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief What an animation is: a type that a Player steps and draws.
 *
 * An animation is a class of its own, with no base, that has four functions:
 *
 * \code{.cpp}
 * class Rain {
 *  public:
 *   // Moves the drops on by one step.
 *   void Step();
 *   // Draws the drops where they are, on the frame to show next.
 *   void Draw(ledcube::Frame& frame) const;
 *   // Whether it has come to its end.
 *   bool IsDone() const;
 *   // The time of a step, in milliseconds; 0 for a step at each Update()
 *   // but the first after its start, which makes none.
 *   uint16_t GetMillisecondsPerStep() const;
 * };
 * \endcode
 *
 * A Player calls Step() once the time of a step has passed, one step at an
 * Update() at most: an animation moves on by its own steps, not by the clock,
 * so that one that grows from what it was, as rain or a snake, needs no time
 * of its own. The frame Draw() is given starts as a copy of the one shown, so
 * an animation that draws only what moves calls Frame::ClearVoxels() first.
 * Its constructor is its start: a Player makes it anew each time it starts
 * it, with the arguments Start() is given. Once IsDone(), the Player steps it
 * no more and draws its last picture. IsDone() and GetMillisecondsPerStep()
 * may be `static`, for an animation that is never done or whose steps all
 * take the same time.
 *
 * An animation that draws at levels has a fifth function, with which a Player
 * draws it where the cube shows a Picture, as with BamTimer:
 *
 * \code{.cpp}
 *   // Draws the drops at a level each, on the picture to show next.
 *   void Draw(ledcube::Picture& picture) const;
 * \endcode
 *
 * The picture starts as a copy of the one shown, as the frame does. Where the
 * cube shows a Frame, the Player draws it by Draw() of a frame; one without a
 * Draw() of a picture is laid at the full level where the cube shows a
 * Picture.
 *
 * An animation of more than one phase is a state machine: its phases in an
 * `enum class`, Step() going to the function of the phase it is in, and each
 * change of phase a function with a name, as BouncingPlane does.
 */
#ifndef LEDCUBE_SRC_LEDCUBE_ANIMATION_ANIMATION_H_
#define LEDCUBE_SRC_LEDCUBE_ANIMATION_ANIMATION_H_

#include <Utl.h>
#include <stdint.h>
#include <utl/type_traits.h>

#include "ledcube/Frame.h"
#include "ledcube/picture/Picture.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * Whether Type has Step(), Draw(), IsDone() and GetMillisecondsPerStep() as
 * the file's block says: Step() and Draw() by their signatures, the other two,
 * which may be static, by what a call of them on a const Type gives. The
 * first Check() is taken only where each is so; it takes a uint8_t exactly,
 * the second only by a conversion.
 */
template <typename Type>
class IsAnimation {
 private:
  // The members as the contract names them.
  template <typename Candidate>
  using StepMember = void (Candidate::*)();
  template <typename Candidate>
  using DrawMember = void (Candidate::*)(Frame&) const;

  // A const Candidate, for an unevaluated operand alone, as std::declval.
  template <typename Candidate>
  static Candidate const& Constant();

  template <typename Candidate,
            typename StepSignature =
                decltype(static_cast<StepMember<Candidate>>(&Candidate::Step)),
            typename DrawSignature =
                decltype(static_cast<DrawMember<Candidate>>(&Candidate::Draw)),
            typename IsDoneResult = decltype(Constant<Candidate>().IsDone()),
            typename StepTimeResult =
                decltype(Constant<Candidate>().GetMillisecondsPerStep())>
  static constexpr bool Check(uint8_t /*preferred*/) {
    return utl::is_same<IsDoneResult, bool>::value &&
           utl::is_same<StepTimeResult, uint16_t>::value;
  }
  template <typename Candidate>
  static constexpr bool Check(uint16_t /*otherwise*/) {
    return false;
  }

 public:
  // Named as the standard's traits name it, for utl::conjunction (N-4).
  // NOLINTNEXTLINE(readability-identifier-naming)
  static constexpr bool value{Check<Type>(uint8_t{0u})};
};

// Whether Type has Draw(Picture&) const, with which a Player draws it at
// levels; the first Check() is taken only where it has.
template <typename Type>
class HasPictureDraw {
 private:
  template <typename Candidate>
  using PictureDrawMember = void (Candidate::*)(Picture&) const;

  template <
      typename Candidate,
      typename PictureDrawSignature =
          decltype(static_cast<PictureDrawMember<Candidate>>(&Candidate::Draw))>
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

}  // namespace internal
/*! \endcond */

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_ANIMATION_ANIMATION_H_
