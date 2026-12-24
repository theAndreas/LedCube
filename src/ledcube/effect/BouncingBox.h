// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief BouncingBox, a small box that flies through the cube and bounces off
 *        its faces.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_BOUNCINGBOX_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_BOUNCINGBOX_H_

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/motion.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of BouncingBox: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct BouncingBoxSettings {
  static constexpr uint16_t kMillisecondsPerStep{50u};
  // The steps until done.
  static constexpr uint8_t kSteps{100u};
  // The box's side, in voxels.
  static constexpr uint8_t kBoxSide{3u};
  static_assert((kBoxSide > 0u) && (kBoxSide < kLedsPerSide),
                "a box with room to move");
  // The slowest of its speeds, in quarters of a voxel a step; the other two
  // are one and two more.
  static constexpr uint8_t kSlowest{2u};
  static_assert(kSlowest > 0u, "a box that moves along each axis");
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief The edges of a box of 3 x 3 x 3 voxels that flies through the cube
 *        from the corner at 0, 0, 0 and bounces off each face it meets.
 *
 * Along each axis it moves at its own speed, half a voxel, three quarters or
 * a whole a step, so that its path does not close soon; which axis takes
 * which is of chance, drawn from what SeedEffects() seeds. Done after 100
 * steps, 5 s, where it is then. An animation for a Player. 9 bytes of RAM; it
 * draws by DrawBox().
 */
class BouncingBox {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 50 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit BouncingBox(uint16_t milliseconds_per_step =
                           internal::BouncingBoxSettings::kMillisecondsPerStep);

  /*!
   * \brief Moves the box on, turning it back along an axis where it would pass
   *        a face; once done, it stays where it is.
   */
  void Step();

  /*!
   * \brief Draws the box on `frame`, which it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns whether it has flown its 100 steps. */
  bool IsDone() const {
    return steps_ == internal::BouncingBoxSettings::kSteps;
  }

  /*! \brief Returns the time of a step, as it was made with. */
  uint16_t GetMillisecondsPerStep() const { return milliseconds_per_step_; }

 private:
  void StartMoving();

  // Along each axis, the box's lowest coordinate; a speed of 0 is a box not
  // yet started.
  internal::Motion x_{};
  internal::Motion y_{};
  internal::Motion z_{};
  uint8_t steps_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_BOUNCINGBOX_H_
