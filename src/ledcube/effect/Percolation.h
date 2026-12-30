// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Percolation, voxels that open by chance until water finds a way
 *        through.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_PERCOLATION_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_PERCOLATION_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of Percolation: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct PercolationSettings {
  static constexpr uint16_t kMillisecondsPerStep{60u};
  // The voxels that open in a step.
  static constexpr uint8_t kOpenedPerStep{2u};
  static_assert(kOpenedPerStep > 0u, "a way through that opens");
  // One in as many of the open voxels without water glimmers, another at each
  // step.
  static constexpr uint8_t kGlimmersOneIn{8u};
  static_assert(kGlimmersOneIn > 0u, "a share of the voxels");
  // The steps the water stands once it is through, and those in which it sinks
  // by a layer then.
  static constexpr uint8_t kStandSteps{32u};
  static_assert(kStandSteps > 0u, "water that is seen to be through");
  static constexpr uint8_t kSinkSteps{2u};
  static_assert(kSinkSteps > 0u, "water that takes time");
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief Percolation: voxels open by chance, one here and one there, and water
 *        from above fills those it reaches, until it finds a way to the floor.
 *
 * The open voxels glimmer until the water comes, which goes on by a voxel or
 * more in a step. Once it is through, it stands for 1.92 s and runs out through
 * the floor, a layer each 0.12 s; then all is closed again. It is through when
 * some 7 in 20 voxels are open, after some 6.6 s. A step each 60 ms. Its chance
 * is from the generator that SeedEffects() seeds. An animation for a Player.
 * 132 bytes of RAM.
 */
class Percolation {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 60 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit Percolation(uint16_t milliseconds_per_step =
                           internal::PercolationSettings::kMillisecondsPerStep);

  /*! \brief Opens voxels and lets the water flow on. */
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
  // Lets the water flow into the open voxels beside it.
  void Flow();
  void Open();

  // The voxels that are open, and those the water has reached.
  Frame open_{};
  Frame water_{};
  uint8_t step_{0u};
  // The steps since the water was through, 0 before.
  uint8_t through_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_PERCOLATION_H_
