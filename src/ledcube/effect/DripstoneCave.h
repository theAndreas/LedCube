// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief DripstoneCave, stones that grow from the ceiling and the floor until
 *        they meet.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_DRIPSTONECAVE_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_DRIPSTONECAVE_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of DripstoneCave: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct DripstoneCaveSettings {
  static constexpr uint16_t kMillisecondsPerStep{60u};
  // The steps from a drop to the next at the first place, and how many more
  // they are at each place after it.
  static constexpr uint8_t kStepsPerDrop{19u};
  static constexpr uint8_t kSlower{3u};
  // The steps in which a drop falls by a layer.
  static constexpr uint8_t kStepsPerLayer{2u};
  static_assert(kStepsPerLayer > 0u, "drops that take time");
  // The steps in which a layer of the stones is washed away at the end.
  static constexpr uint8_t kWashSteps{3u};
  static_assert(kWashSteps > 0u, "stones that stay for a while");
  // The steps of a round: as many as their counter counts, which begins anew.
  static constexpr uint16_t kStepsPerRound{256u};
  static_assert(kStepsPerRound == (UINT8_MAX + 1u),
                "a round as long as the counter of its steps");
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A dripstone cave: drops fall from the ceiling, and where they fall the
 *        stones grow from the floor and from the ceiling, until they meet.
 *
 * There are four places, each 2 x 2 voxels, where 8 drops make a column of the
 * height of the cube; one drops each 1.14 s and the slowest each 1.68 s. The
 * last columns meet after 13.4 s; then all are washed away from the top within
 * 1.4 s, and the round of 15.4 s begins anew. An animation for a Player, a step
 * each 60 ms. 3 bytes of RAM and a byte of padding on a processor of 32 bits.
 * In flash DrawBox(), unless the sketch has it.
 */
class DripstoneCave {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 60 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit DripstoneCave(
      uint16_t milliseconds_per_step =
          internal::DripstoneCaveSettings::kMillisecondsPerStep);

  /*! \brief Lets the drops fall on. */
  void Step();

  /*!
   * \brief Draws the effect on `frame`, whose voxels it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns false: it runs on and on. */
  static constexpr bool IsDone() { return false; }

  /*! \brief Returns the time of a step, as it was made with. */
  uint16_t GetMillisecondsPerStep() const { return milliseconds_per_step_; }

 private:
  uint8_t step_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_DRIPSTONECAVE_H_
