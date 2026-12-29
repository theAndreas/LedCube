// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Carousel, a carousel whose horses rise and sink.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_CAROUSEL_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_CAROUSEL_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of Carousel: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct CarouselSettings {
  static constexpr uint16_t kMillisecondsPerStep{30u};
  // In 256ths of a turn: how far it turns on a step.
  static constexpr uint8_t kAnglePerStep{1u};
  // How often a horse rises and sinks on a round.
  static constexpr uint8_t kLeapsPerRound{4u};
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A carousel: four horses that circle about its mast under a roof, and
 *        rise and sink on the way.
 *
 * Two horses opposite each other rise while the two between them sink, by 3
 * voxels, four times a round, which takes 7.7 s, a step each 30 ms. An
 * animation for a Player. 3 bytes of RAM and a byte of padding on a processor
 * of 32 bits. In flash DrawBox(), DrawCircle() and Sine() with its table of 65
 * bytes, unless the sketch has them.
 */
class Carousel {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 30 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit Carousel(uint16_t milliseconds_per_step =
                        internal::CarouselSettings::kMillisecondsPerStep);

  /*! \brief Turns the carousel on. */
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
  uint8_t angle_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_CAROUSEL_H_
