// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Mushroom, a mushroom that grows, opens its cap and sheds its spores.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_MUSHROOM_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_MUSHROOM_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of Mushroom: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct MushroomSettings {
  static constexpr uint16_t kMillisecondsPerStep{50u};
  // The steps in which the mushroom grows up, opens its cap and withers.
  static constexpr uint8_t kGrowSteps{64u};
  static constexpr uint8_t kOpenSteps{32u};
  static constexpr uint8_t kWitherSteps{40u};
  // The steps it is as small as at first before it grows again.
  static constexpr uint8_t kSproutSteps{8u};
  // The steps from a spore to the next; in which one falls by a layer; and in
  // which it lies on the ground.
  static constexpr uint8_t kStepsPerSpore{6u};
  static constexpr uint8_t kStepsPerLayer{6u};
  static constexpr uint8_t kLieSteps{40u};
  static_assert((kGrowSteps > 0u) && (kOpenSteps > 0u) && (kWitherSteps > 0u) &&
                    (kStepsPerLayer > 0u),
                "a mushroom and spores that take time");
  // How far a spore drifts round the stalk in a step of its fall, in 256ths of
  // a turn.
  static constexpr uint8_t kDriftPerStep{3u};
  // The steps of a round: as many as their counter counts, which begins anew.
  static constexpr uint16_t kStepsPerRound{256u};
  static_assert(kStepsPerRound == (UINT8_MAX + 1u),
                "a round as long as the counter of its steps");
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A mushroom: it grows out of the ground, opens its cap, sheds its
 *        spores and withers.
 *
 * It grows within 3.2 s, and its cap opens within 1.6 s to the cube's width.
 * 12 spores fall from it, one each 0.3 s, drift round the stalk on their way of
 * 1.2 s and lie on the ground for 2 s. Then it withers within 2 s and grows
 * anew after 0.4 s, 12.8 s in all. An animation for a Player, a step each 50
 * ms. 3 bytes of RAM and a byte of padding on a processor of 32 bits. In flash
 * DrawCircle(), DrawBox() and the table of Sine(), unless the sketch has them.
 */
class Mushroom {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 50 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit Mushroom(uint16_t milliseconds_per_step =
                        internal::MushroomSettings::kMillisecondsPerStep);

  /*! \brief Lets the mushroom grow or wither, or its spores fall on. */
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

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_MUSHROOM_H_
