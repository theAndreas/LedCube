// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Dice, a die of the cube's size that tumbles and comes to rest with a
 *        number of chance on top.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_DICE_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_DICE_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * Draws the pips of `number`, 1 to 6, on `face`, a plane at 0 or 7 across its
 * axis: each pip 2 x 2 voxels, in a grid of 3 x 3 within the face's edges,
 * as the pips of a die lie. They follow from the number, so that no table
 * takes flash or a read of it.
 */
void DrawPips(Frame& frame, Plane face, uint8_t number);

/*
 * The die as it lies at the start: the cube's twelve edges, and the pips of
 * each face, 1 on top, 2 at the front and 3 on the right, so that they meet
 * at a corner counterclockwise, as on a Western die; the face opposite each
 * holds the rest to 7.
 */
Frame NewDie();

// The quarter turns of a throw, from the fewest to the most, by chance.
uint8_t TurnsOfChance();

// Turns `die` a quarter about x or y, of chance, in a direction of chance, so
// that another face comes on top.
void TumbleOfChance(Frame& die);

/*
 * The configuration of Dice: a value is changed here, and the class's block and
 * docs/effects.md with it. A static_assert checks the bound of each value that
 * has one, beside it, or in the source file where the bound needs the constants
 * of that file.
 */
struct DiceSettings {
  static constexpr uint16_t kMillisecondsPerStep{50u};
  // The quarter turns of a throw, the fewest and the most.
  static constexpr uint8_t kFewestTurns{8u};
  static constexpr uint8_t kMostTurns{12u};
  static_assert((kFewestTurns > 0u) && (kFewestTurns <= kMostTurns),
                "a throw of a turn or more, the fewest not above the most");
  // The steps before the first turn; each pause after it is a step longer.
  static constexpr uint8_t kFirstPauseSteps{2u};
  static_assert(kFirstPauseSteps > 0u, "a step or more before each turn");
  // The longest pause, before the last turn of the most, and the one counted
  // on after it, within a byte.
  static_assert((kFirstPauseSteps + kMostTurns) <= UINT8_MAX,
                "the pauses counted in a byte");
  // The steps the die rests after the last turn, with its number on top.
  static constexpr uint8_t kRestSteps{60u};
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief Dice: a die of the cube's size that tumbles by quarter turns, ever
 *        slower, and comes to rest with a number of chance on top.
 *
 * The cube's twelve edges are the die, and each face holds its pips, 2 x 2
 * voxels each, the faces opposite each other adding up to 7. It turns a
 * quarter about x or y 8 to 12 times, by chance, the first after 100 ms and
 * each after a pause 50 ms longer than the one before, then rests 3 s and is
 * done: after 5.25 to 7.55 s. Each number comes up about as often. It draws
 * its chance from the generator that SeedEffects() seeds. An animation for a
 * Player. 70 bytes of RAM.
 */
class Dice {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 50 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit Dice(uint16_t milliseconds_per_step =
                    internal::DiceSettings::kMillisecondsPerStep);

  /*!
   * \brief Counts down to the next turn and turns the die, or rests; at the
   *        first step, sets the die down and draws its turns, so that an effect
   *        that holds it is made when compiling (M-5).
   */
  void Step();

  /*!
   * \brief Draws the die on `frame`, in place of what it showed; dark before
   *        the first step.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns whether the die has rested 3 s after its last turn. */
  bool IsDone() const;

  /*! \brief Returns the time of a step, as it was made with. */
  uint16_t GetMillisecondsPerStep() const { return milliseconds_per_step_; }

 private:
  Frame die_{};
  // The turns still to come.
  uint8_t turns_left_{0u};
  // The steps of the pause before the next turn.
  uint8_t pause_{0u};
  // The steps until the next turn, or after the last until the rest is over.
  uint8_t wait_{0u};
  // Whether the first step has set the die down.
  bool started_{false};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_DICE_H_
