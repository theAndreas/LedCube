// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
/*!
 * \file
 * \brief LangtonsAnt, Langton's ant on the faces of the cube.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_LANGTONSANT_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_LANGTONSANT_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of LangtonsAnt: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct LangtonsAntSettings {
  static constexpr uint16_t kMillisecondsPerStep{30u};
  // The steps the ant goes until the effect is done.
  static constexpr uint16_t kSteps{1000u};
};

/*
 * The ant: its voxel on a face of the cube, the way it looks, and the way out
 * of the cube from its face; ways as NextOn() takes them.
 */
struct Ant {
  Voxel voxel;
  uint8_t ahead;
  uint8_t outward;
};

// The way to the right of `ant`, seen from outside.
uint8_t RightOf(Ant const& ant);

// `ant` a voxel further ahead, over the edge onto the next face where its own
// ends.
Ant Crawled(Ant const& ant);

}  // namespace internal
/*! \endcond */

/*!
 * \brief Langton's ant, which crawls over the six faces of the cube by two
 *        rules and leaves a pattern behind.
 *
 * On a dark voxel it turns right, on a lit one left; it switches the voxel and
 * goes on to the next, over the edges from face to face. It sets out from a
 * place of chance, draws small patterns with a symmetry at first and then ever
 * wilder ones. Done after 30 s, a step each 30 ms. Its chance is from the
 * generator that SeedEffects() seeds. An animation for a Player. 73 bytes of
 * RAM.
 */
class LangtonsAnt {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 30 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit LangtonsAnt(uint16_t milliseconds_per_step =
                           internal::LangtonsAntSettings::kMillisecondsPerStep);

  /*!
   * \brief Moves the ant on by a voxel; at the first step, sets it on a face.
   */
  void Step();

  /*!
   * \brief Draws the effect on `frame`, whose voxels it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns whether the ant has gone its last step. */
  bool IsDone() const;

  /*! \brief Returns the time of a step, as it was made with. */
  uint16_t GetMillisecondsPerStep() const { return milliseconds_per_step_; }

 private:
  Frame pattern_;
  internal::Ant ant_{{0u, 0u, 0u}, 0u, 0u};
  uint16_t step_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_LANGTONSANT_H_
