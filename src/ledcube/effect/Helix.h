// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Helix, a double helix that turns about the central axis.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_HELIX_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_HELIX_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of Helix: a value is changed here, and the class's block
 * and docs/effects.md with it. A static_assert checks the bound of each value
 * that has one, beside it, or in the source file where the bound needs the
 * constants of that file.
 */
struct HelixSettings {
  static constexpr uint16_t kMillisecondsPerStep{30u};
  // The angle the helix turns on a step, in 256ths of a turn.
  static constexpr uint8_t kAnglePerStep{4u};
  // A turn over the cube's 8 layers.
  static constexpr uint8_t kAnglePerLayer{32u};
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A double helix about the cube's central axis: two strands opposite
 *        each other, which twist a quarter turn each two layers, a turn over
 *        the cube's height, and turn about the axis.
 *
 * A voxel of each strand in each layer, where Cosine() and Sine() place it on
 * a circle. It turns once each 1.9 s. An animation for a Player. 3 bytes of
 * RAM; in flash Sine() with its table of 65 bytes, unless the sketch has it.
 */
class Helix {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 30 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit Helix(uint16_t milliseconds_per_step =
                     internal::HelixSettings::kMillisecondsPerStep);

  /*! \brief Turns the helix by 4 of the 256ths of a turn. */
  void Step();

  /*!
   * \brief Draws the helix on `frame`, which it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns false: the helix turns on and on. */
  static constexpr bool IsDone() { return false; }

  /*! \brief Returns the time of a step, as it was made with. */
  uint16_t GetMillisecondsPerStep() const { return milliseconds_per_step_; }

 private:
  // The angle of the first strand in the bottom layer, in 256ths of a turn.
  uint8_t phase_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_HELIX_H_
