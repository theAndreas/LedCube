// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Dna, a double helix that unzips and closes again.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_DNA_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_DNA_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of Dna: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct DnaSettings {
  static constexpr uint16_t kMillisecondsPerStep{40u};
  // How long it stays closed, opens from the top to the bottom, stays open and
  // closes again, one after another.
  static constexpr uint8_t kClosedSteps{96u};
  static constexpr uint8_t kMovingSteps{64u};
  static constexpr uint8_t kOpenSteps{32u};
  static constexpr uint16_t kStepsPerRound{256u};
  static_assert((kClosedSteps + (2u * kMovingSteps) + kOpenSteps) ==
                    kStepsPerRound,
                "a round as long as the counter of its steps");
  static_assert(kMovingSteps > 0u, "a helix that opens");
  // In 256ths of a turn: how far it turns on a step, a whole number of turns a
  // round, and how far the strands wind from one layer to the next.
  static constexpr uint8_t kAnglePerStep{2u};
  static constexpr uint8_t kAnglePerLayer{22u};
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A strand of DNA: a double helix with rungs that opens from the top as
 *        a zip does, and closes again.
 *
 * Where it is open, the strands stand upright and apart, each with its halves
 * of the rungs. It stays closed for 3.84 s, opens within 2.56 s, stays open for
 * 1.28 s and closes within 2.56 s, while it turns about the axis once in 5.12
 * s, a step each 40 ms. An animation for a Player. 3 bytes of RAM and a byte of
 * padding on a processor of 32 bits. In flash DrawLine() and Sine() with its
 * table of 65 bytes, unless the sketch has them.
 */
class Dna {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 40 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit Dna(uint16_t milliseconds_per_step =
                   internal::DnaSettings::kMillisecondsPerStep);

  /*! \brief Turns the helix on, and the fork at which it opens along it. */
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

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_DNA_H_
