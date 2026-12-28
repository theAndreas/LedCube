// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Dominoes, a row of dominoes that topples and stands up again.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_DOMINOES_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_DOMINOES_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of Dominoes: a value is changed here, and the class's block
 * and docs/effects.md with it. A static_assert checks the bound of each value
 * that has one, beside it, or in the source file where the bound needs the
 * constants of that file.
 */
struct DominoesSettings {
  static constexpr uint16_t kMillisecondsPerStep{40u};
  // The steps from the fall of a domino to that of the next.
  static constexpr uint8_t kStepsBetween{3u};
  // The steps they lie, and those they stand once they are up again.
  static constexpr uint8_t kLyingSteps{15u};
  static constexpr uint8_t kStandingSteps{9u};
};

// The steps a domino falls for, and as many tilts beside the upright one.
constexpr uint8_t kTilts{4u};

// A domino: its foot, on the ring of columns along the side faces, and its
// tilt, from 0, upright, to kTilts, flat.
struct Domino {
  uint8_t foot;
  uint8_t tilt;
};

// Lights `domino` on `frame`.
void DrawDomino(Frame& frame, Domino domino);

}  // namespace internal
/*! \endcond */

/*!
 * \brief A row of dominoes round the cube, of which each knocks the next one
 *        over; then they stand up again, the last one first.
 *
 * Fourteen dominoes, five voxels high, stand two voxels apart along the four
 * side faces. One falls after the other, each onto the next, until all lie as a
 * ring on the ground; there they rest for 0.6 s and rise in the reverse order.
 * Done after 4.4 s, a step each 40 ms. An animation for a Player. 3 bytes of
 * RAM.
 */
class Dominoes {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 40 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit Dominoes(uint16_t milliseconds_per_step =
                        internal::DominoesSettings::kMillisecondsPerStep);

  /*!
   * \brief Tilts the dominoes on; nothing once it is done.
   */
  void Step();

  /*!
   * \brief Draws the effect on `frame`, whose voxels it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns whether all stand again and have rested. */
  bool IsDone() const;

  /*! \brief Returns the time of a step, as it was made with. */
  uint16_t GetMillisecondsPerStep() const { return milliseconds_per_step_; }

 private:
  uint8_t step_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_DOMINOES_H_
