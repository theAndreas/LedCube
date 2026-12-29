// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief VibratingPlate, a plate that vibrates in one figure after another.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_VIBRATINGPLATE_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_VIBRATINGPLATE_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of VibratingPlate: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct VibratingPlateSettings {
  static constexpr uint16_t kMillisecondsPerStep{30u};
  // The times it swings up and down in a figure.
  static constexpr uint8_t kSwingsPerFigure{4u};
  static_assert(kSwingsPerFigure > 0u, "a plate that swings");
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A plate that vibrates as those of Chladni, in one figure after
 *        another.
 *
 * A voxel a column. The plate swings between hills and valleys that stay where
 * they are, about lines that stay still: it swells up from flat, swings four
 * times, dies down, and takes the next of five figures. A figure takes 3.8 s, a
 * step 30 ms. An animation for a Player. 4 bytes of RAM. In flash Sine() with
 * its table of 65 bytes, unless the sketch has it.
 */
class VibratingPlate {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 30 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit VibratingPlate(
      uint16_t milliseconds_per_step =
          internal::VibratingPlateSettings::kMillisecondsPerStep);

  /*!
   * \brief Swings the plate on, and takes the next figure once one has died
   *        down.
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
  uint8_t figure_{0u};
  // The step of the figure, 0 to 127.
  uint8_t step_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_VIBRATINGPLATE_H_
