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
 *   // Whether it has come to its end, as Wordclock's kIdle.
 *   bool IsDone() const;
 *   // The time of a step, in milliseconds; 0 for a step at each Update()
 *   // but the first after its start, which makes none.
 *   uint16_t GetMillisecondsPerStep() const;
 * };
 * \endcode
 *
 * A Player calls Step() once the time of a step has passed, one step at an
 * Update() at most, as Wordclock's scheduler calls an animation's task: an
 * animation moves on by its own steps, not by the clock, so that one that
 * grows from what it was, as rain or a snake, needs no time of its own.
 * Draw() only draws, which is why it is `const`, on the frame it is given by
 * reference. The frame starts as a copy of the one shown, the last picture of
 * whatever was played before: an animation that draws only what moves calls
 * Frame::ClearVoxels() first. Its constructor is its start: a Player makes it
 * anew each time it starts it, with the arguments Start() is given. Once
 * IsDone(), the Player steps it no more and draws its last picture, and a
 * Playlist moves on, or starts it anew for its next run.
 *
 * An animation of more than one phase is a state machine, as Wordclock
 * writes its own: its phases in an `enum class`, Step() going to the
 * function of the phase it is in, and each change of phase a function with a
 * name, so that it reads as its phases do. The `switch` names each phase and
 * has no `default`, so that the compiler reports one added (coding-style.md
 * T-15); as the phase is private and holds a named one alone, the branch of
 * none named is excluded from the coverage, with that reason (testing.md
 * TS-4):
 *
 * \code{.cpp}
 * class Flash {
 *  public:
 *   void Step() {
 *     switch (phase_) {  // GCOVR_EXCL_BR_LINE: phase_ holds a named phase
 *       case Phase::kRising:
 *         StepRising();
 *         break;
 *       case Phase::kFalling:
 *         StepFalling();
 *         break;
 *       case Phase::kDone:
 *         break;  // stays at its end
 *     }
 *   }
 *   bool IsDone() const { return phase_ == Phase::kDone; }
 *   // ... Draw() and GetMillisecondsPerStep()
 *
 *  private:
 *   enum class Phase : uint8_t { kRising, kFalling, kDone };
 *
 *   void StepRising() {
 *     ++layer_;
 *     if (layer_ == ledcube::kLastCoordinate) {
 *       EnterFalling();
 *     }
 *   }
 *   void EnterFalling() { phase_ = Phase::kFalling; }
 *   // ... StepFalling(), which ends in EnterDone()
 *
 *   Phase phase_{Phase::kRising};
 *   uint8_t layer_{0u};
 * };
 * \endcode
 *
 * IsDone() and GetMillisecondsPerStep() may be `static`, as for an animation
 * that is never done or whose steps all take the same time. A Player
 * refuses, when compiling, a type without these four functions as they are
 * written here: a Draw() of a copy of the frame would draw on what
 * no one sees, and a Step() of the time would be one of an animation written
 * to another contract.
 */
#ifndef LEDCUBE_SRC_LEDCUBE_ANIMATION_ANIMATION_H_
#define LEDCUBE_SRC_LEDCUBE_ANIMATION_ANIMATION_H_

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/traits.h"

namespace ledcube {

/*! \cond */
namespace internal {

// Whether Type has Step(), Draw(), IsDone() and GetMillisecondsPerStep() as
// the file's block says: Step() and Draw() by their signatures, the other two,
// which may be static, by what a call of them on a const Type gives. The
// first Check() is taken only where each is so; it takes a uint8_t exactly,
// the second only by a conversion.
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
    return IsSame<IsDoneResult, bool>::kValue &&
           IsSame<StepTimeResult, uint16_t>::kValue;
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
