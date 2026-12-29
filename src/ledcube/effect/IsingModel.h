// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief IsingModel, a fog of voxels that condenses and evaporates.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_ISINGMODEL_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_ISINGMODEL_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of IsingModel: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct IsingModelSettings {
  static constexpr uint16_t kMillisecondsPerStep{30u};
  // The voxels lit, which stay as many.
  static constexpr uint8_t kLitVoxels{90u};
  static_assert(kLitVoxels > 0u, "voxels that are seen");
  // The pairs of voxels beside each other that are tried in a step.
  static constexpr uint16_t kTriesPerStep{256u};
  // A voxel that would lose neighbours by its move stays while it is cold, but
  // for one time in so many for each neighbour it would lose.
  static constexpr uint8_t kMovesOneIn{5u};
  static_assert(kMovesOneIn > 1u, "voxels that keep together");
  // The steps it is cold, and then hot.
  static constexpr uint16_t kColdSteps{400u};
  static constexpr uint16_t kHotSteps{60u};
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief The Ising model: a fog of voxels that condenses to islands, which
 *        merge, and that falls apart again when heated.
 *
 * 90 voxels move about by chance. While it is cold, 12 s, one seldom leaves a
 * place where it has more neighbours: they stick together, and the larger
 * islands take the smaller ones up. Then it is hot for 1.8 s, and they move as
 * they like. None is lost and none added. A step each 30 ms. Its chance is
 * from the generator that SeedEffects() seeds. An animation for a Player. 68
 * bytes of RAM.
 */
class IsingModel {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 30 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit IsingModel(uint16_t milliseconds_per_step =
                          internal::IsingModelSettings::kMillisecondsPerStep);

  /*!
   * \brief Lets voxels move to a place beside them; at the first step, spreads
   *        them over the cube.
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
  Frame voxels_{};
  // The step of the round of cold and hot, from 1; 0 before the first.
  uint16_t step_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_ISINGMODEL_H_
