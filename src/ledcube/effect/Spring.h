// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Spring, a coil spring that is squeezed and let go.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_SPRING_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_SPRING_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of Spring: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct SpringSettings {
  static constexpr uint16_t kMillisecondsPerStep{30u};
  // The steps it swings after it is let go, ever less, and those it is squeezed
  // anew.
  static constexpr uint8_t kSwingSteps{160u};
  static constexpr uint8_t kSqueezeSteps{32u};
  static_assert((kSwingSteps > 0u) && (kSqueezeSteps > 0u),
                "a spring that moves");
  // How far it swings on a step, in 256ths of a swing.
  static constexpr uint8_t kAnglePerStep{8u};
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A coil spring of three turns that is squeezed and let go, so that it
 *        swings up and down ever less.
 *
 * It swings five times within 4.8 s, up to the height of the cube at first, is
 * squeezed again within 0.96 s, and so on, a step each 30 ms. An animation for
 * a Player. 3 bytes of RAM and a byte of padding on a processor of 32 bits. In
 * flash Sine() with its table of 65 bytes, unless the sketch has it.
 */
class Spring {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 30 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit Spring(uint16_t milliseconds_per_step =
                      internal::SpringSettings::kMillisecondsPerStep);

  /*! \brief Swings the spring on, or squeezes it. */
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

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_SPRING_H_
