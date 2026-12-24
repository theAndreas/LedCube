// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief FillingBox, a solid box that grows from a corner, an edge or a side
 *        until it fills the cube, and shrinks into another.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_FILLINGBOX_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_FILLINGBOX_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of FillingBox: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct FillingBoxSettings {
  static constexpr uint16_t kMillisecondsPerStep{100u};
};

/*
 * Where a box grows from: a corner by its number, and the axes along which it
 * is as wide as the cube from the start, a bit each, 1 for x, 2 for y, 4 for
 * z; never all three.
 */
struct BoxPlace {
  uint8_t corner;
  uint8_t whole;
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A solid box that grows until it fills the cube and shrinks into
 *        another place.
 *
 * GrowingBox with its inside lit, and by chance as wide as the cube along one
 * axis or two, so that it grows from a whole edge or a side as well as from a
 * corner; it shrinks toward the corner opposite. It starts dark, is a voxel
 * thick at the first step and full at the eighth, and is done a voxel thick
 * after 15 steps, 1.5 s. An animation for a Player. 7 bytes of RAM.
 */
class FillingBox {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 100 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit FillingBox(uint16_t milliseconds_per_step =
                          internal::FillingBoxSettings::kMillisecondsPerStep);

  /*!
   * \brief Grows or shrinks the box by a voxel; the first step draws its places
   *        by chance.
   */
  void Step();

  /*!
   * \brief Draws the effect on `frame`, whose voxels it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns whether the box has shrunk. */
  bool IsDone() const { return step_ == kLastStep; }

  /*! \brief Returns the time of a step, as it was made with. */
  uint16_t GetMillisecondsPerStep() const { return milliseconds_per_step_; }

 private:
  // Steps 1 to 8 grow it to the cube, 9 to 15 shrink it.
  static constexpr uint8_t kLastStep{(2u * kLedsPerSide) - 1u};

  uint8_t step_{0u};
  internal::BoxPlace from_{0u, 0u};
  internal::BoxPlace into_{0u, 0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_FILLINGBOX_H_
