// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Seasons, a tree through the seasons of the year.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_SEASONS_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_SEASONS_H_

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/graphics/VoxelOrder.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of Seasons: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct SeasonsSettings {
  static constexpr uint16_t kMillisecondsPerStep{60u};
  // The step of the year at which the leaves begin to fall, and the steps of a
  // year. They come, and fall, in 64 steps each.
  static constexpr uint8_t kAutumnStart{112u};
  static constexpr uint8_t kStepsPerYear{224u};
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A tree through the seasons: in spring its leaves come out, in autumn
 *        they fall to the ground, and in winter it is bare.
 *
 * The leaves come out one by one in an order of chance, and fall in another. A
 * year takes 13.4 s, a step each 60 ms. Its chance is from the generator that
 * SeedEffects() seeds. An animation for a Player. 135 bytes of RAM and a byte
 * of padding on a processor of 32 bits. In flash DrawBox() and DrawLine(),
 * unless the sketch has them.
 */
class Seasons {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 60 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit Seasons(uint16_t milliseconds_per_step =
                       internal::SeasonsSettings::kMillisecondsPerStep);

  /*! \brief Lets the year go on: leaves come out, or fall. */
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
  void ComeOut(Voxel voxel);
  void Drop(Voxel voxel);

  // The leaves on the tree, and those that fall or lie on the ground.
  Frame leaves_{};
  Frame fallen_{};
  // The order in which the leaves come out or fall.
  internal::VoxelOrder order_{1u};
  uint8_t step_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_SEASONS_H_
