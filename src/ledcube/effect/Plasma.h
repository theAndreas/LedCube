// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Plasma, a surface that billows where four waves cancel.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_PLASMA_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_PLASMA_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of Plasma: a value is changed here, and the class's block
 * and docs/effects.md with it. A static_assert checks the bound of each value
 * that has one, beside it, or in the source file where the bound needs the
 * constants of that file.
 */
struct PlasmaSettings {
  static constexpr uint16_t kMillisecondsPerStep{40u};
  // The part of a round gone by each step, in 256ths.
  static constexpr uint8_t kPhasePerStep{1u};
  static_assert(kPhasePerStep > 0u, "a surface that moves");
  // The sum of the four waves, 127 the peak of each, below which either way a
  // voxel is lit: the larger, the thicker the surface.
  static constexpr uint8_t kThickness{50u};
  static_assert(kThickness > 0u, "a surface to be seen");
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief The plasma of the demoscene in three dimensions: a surface that
 *        billows, bends and tears.
 *
 * Four waves of different lengths run through the cube, one along each axis and
 * one along its diagonal, one of them against the others; a voxel is lit where
 * their sum is near 0. The waves are back where they started after a round of
 * 10.24 s. An animation for a Player. 3 bytes of RAM. In flash Sine() with its
 * table of 65 bytes, unless the sketch has it.
 */
class Plasma {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 40 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit Plasma(uint16_t milliseconds_per_step =
                      internal::PlasmaSettings::kMillisecondsPerStep);

  /*!
   * \brief Moves the waves on by a step.
   */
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
  // The part of a round gone by, in 256ths.
  uint8_t phase_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_PLASMA_H_
