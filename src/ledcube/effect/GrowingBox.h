// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief GrowingBox, the edges of a box that grows from a corner and shrinks
 *        into another.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_GROWINGBOX_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_GROWINGBOX_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of GrowingBox: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct GrowingBoxSettings {
  static constexpr uint16_t kMillisecondsPerStep{100u};
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief The edges of a box that grows from a corner of the cube, a voxel a
 *        step, to the edges of the cube, and shrinks into another corner.
 *
 * Both corners are of chance, the second another than the first, drawn from
 * what SeedEffects() seeds. It starts dark and is done as a voxel in the
 * second corner: 15 steps, 1.5 s. An animation for a Player. 5 bytes of RAM;
 * it draws by DrawBox().
 */
class GrowingBox {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 100 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit GrowingBox(uint16_t milliseconds_per_step =
                          internal::GrowingBoxSettings::kMillisecondsPerStep);

  /*!
   * \brief Grows or shrinks the box by a voxel; once done, it stays a voxel in
   *        its corner.
   */
  void Step();

  /*!
   * \brief Draws the box on `frame`, which it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns whether it has shrunk into its second corner. */
  bool IsDone() const { return step_ == kLastStep; }

  /*! \brief Returns the time of a step, as it was made with. */
  uint16_t GetMillisecondsPerStep() const { return milliseconds_per_step_; }

 private:
  // Steps 1 to 8 grow it from a voxel to the cube, 9 to 15 shrink it back.
  static constexpr uint8_t kLastStep{(2u * kLedsPerSide) - 1u};

  uint8_t step_{0u};
  // The corners it grows from and shrinks into, a bit for each axis where the
  // corner lies at 7: 1 for x, 2 for y, 4 for z.
  uint8_t from_{0u};
  uint8_t into_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_GROWINGBOX_H_
