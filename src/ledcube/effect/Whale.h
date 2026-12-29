// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Whale, a whale that comes up, blows and dives.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_WHALE_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_WHALE_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of Whale: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct WhaleSettings {
  static constexpr uint16_t kMillisecondsPerStep{50u};
  // The steps in which it is out of sight before it comes up, and after it has
  // dived; in which it rises; blows; turns its head down; and sinks.
  static constexpr uint8_t kGoneSteps{32u};
  static constexpr uint8_t kRiseSteps{40u};
  static constexpr uint8_t kBlowSteps{64u};
  static constexpr uint8_t kTurnSteps{48u};
  static constexpr uint8_t kSinkSteps{40u};
  static_assert((kRiseSteps > 0u) && (kTurnSteps > 0u) && (kSinkSteps > 0u),
                "a whale that takes time to move");
  // The steps of a round: as many as their counter counts, which begins anew.
  static constexpr uint16_t kStepsPerRound{256u};
  static_assert(((2u * kGoneSteps) + kRiseSteps + kBlowSteps + kTurnSteps +
                 kSinkSteps) == kStepsPerRound,
                "a round as long as the counter of its steps");
  // The steps in which its blow rises by a voxel, and in which the drops at the
  // top of it are high, or low.
  static constexpr uint8_t kSpoutSteps{4u};
  // The steps in which the waves drift by a voxel.
  static constexpr uint8_t kDriftSteps{8u};
  static_assert((kSpoutSteps > 0u) && (kDriftSteps > 0u),
                "a blow and a water that move");
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A whale that comes up to the waves, blows, and dives with its head
 *        down, so that its fluke is seen last.
 *
 * It rises within 2 s, blows for 3.2 s, turns its head down within 2.4 s and
 * sinks within 2 s; then the waves are alone for 3.2 s: 12.8 s in all, a step
 * each 50 ms. An animation for a Player. 3 bytes of RAM and a byte of padding
 * on a processor of 32 bits. In flash Sine() with its table of 65 bytes, unless
 * the sketch has it.
 */
class Whale {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 50 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit Whale(uint16_t milliseconds_per_step =
                     internal::WhaleSettings::kMillisecondsPerStep);

  /*! \brief Lets the whale and the waves move on. */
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

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_WHALE_H_
