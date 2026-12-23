// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief TurningWireframe, the edges of a cube and then of an octahedron, each
 *        turning freely in space.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_TURNINGWIREFRAME_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_TURNINGWIREFRAME_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of TurningWireframe: a value is changed here, and the
 * class's block and the README with it. A static_assert checks the bound of
 * each value that has one, beside it, or in the source file where the bound
 * needs the constants of that file.
 */
struct TurningWireframeSettings {
  static constexpr uint16_t kMillisecondsPerStep{40u};
  // The 256ths of a turn about x and about z of a step: 3 and 2 turns in a
  // round of 256 steps, so that the body tumbles rather than spins.
  static constexpr uint8_t kTiltPerStep{3u};
  static constexpr uint8_t kTurnPerStep{2u};
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief The edges of a cube, then of an octahedron, each tumbling about its
 *        center for a round.
 *
 * Each body starts square to the axes and turns about z and about x at once,
 * twice about the one and three times about the other in a round of 256
 * steps of 40 ms, 10.24 s, so that it shows ever other sides and stands
 * square again at the end. Its corners lie 3.5 voxels from the center, so
 * that it stays within the cube however it lies: the cube's edges are 6
 * voxels long while square to the axes, the octahedron's corners touch the
 * middle of each face. Done and dark after both rounds, 20.48 s. An animation
 * for a Player. 4 bytes of RAM; in flash Sine() with its table of 65 bytes
 * and DrawLine(), unless the sketch has them.
 */
class TurningWireframe {
 public:
  /*! \brief Makes the effect, which steps each 40 ms. */
  TurningWireframe() = default;

  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit TurningWireframe(uint16_t milliseconds_per_step);

  /*!
   * \brief Turns the body on by a step, or on to the next body after its round.
   */
  void Step();

  /*!
   * \brief Draws the body's edges on `frame`, which it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns whether both bodies have made their round. */
  bool IsDone() const { return body_ == kBodies; }

  /*! \brief Returns the time of a step, as it was made with. */
  uint16_t GetMillisecondsPerStep() const { return milliseconds_per_step_; }

 private:
  static constexpr uint8_t kBodies{2u};

  // The body it turns, the cube before the octahedron, kBodies once done.
  uint8_t body_{0u};
  // The steps made in the body's round, back to 0 after 256.
  uint8_t step_{0u};
  uint16_t milliseconds_per_step_{
      internal::TurningWireframeSettings::kMillisecondsPerStep};
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_TURNINGWIREFRAME_H_
