// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Tesseract, a cube of four dimensions that turns through itself.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_TESSERACT_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_TESSERACT_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of Tesseract: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct TesseractSettings {
  static constexpr uint16_t kMillisecondsPerStep{40u};
  // The steps of a quarter turn, and those it rests after it.
  static constexpr uint8_t kTurnSteps{64u};
  static_assert(kTurnSteps > 0u, "a turn that moves");
  static constexpr uint8_t kRestSteps{12u};
};

/*
 * A turn of the tesseract by `angle`, in 256ths, in the plane of the axis of
 * index `axis`, 0 to 2 as Axis numbers them, and the fourth one.
 */
struct TesseractTurn {
  uint8_t axis;
  uint8_t angle;
};

// Draws the edges of the tesseract on `frame`, turned by `turn`.
void DrawTesseract(Frame& frame, TesseractTurn turn);

}  // namespace internal
/*! \endcond */

/*!
 * \brief A tesseract, the cube of four dimensions, that turns through itself.
 *
 * At rest it is seen as a cube within a cube, their corners joined: the inner
 * one is the farther away in the fourth dimension. As it turns, the inner cube
 * moves out through a face of the outer one and grows, while the outer one
 * folds in through the opposite face, until it looks as it did. Each quarter
 * turn takes 2.56 s, a step each 40 ms, and rests for half a second; along x,
 * then y, then z. An animation for a Player. 4 bytes of RAM. In flash Sine()
 * with its table of 65 bytes, unless the sketch has it.
 */
class Tesseract {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 40 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit Tesseract(uint16_t milliseconds_per_step =
                         internal::TesseractSettings::kMillisecondsPerStep);

  /*!
   * \brief Turns it on by a step, or lets it rest.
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
  // The index of the axis it turns along.
  uint8_t axis_{0u};
  // The steps of the quarter turn and its rest gone by.
  uint8_t step_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_TESSERACT_H_
