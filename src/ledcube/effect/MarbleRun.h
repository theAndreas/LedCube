// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief MarbleRun, marbles that roll down a winding track and are lifted up
 *        again.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_MARBLERUN_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_MARBLERUN_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of MarbleRun: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct MarbleRunSettings {
  static constexpr uint16_t kMillisecondsPerStep{60u};
  // The marbles, as far apart as each other.
  static constexpr uint8_t kMarbles{4u};
  static_assert(kMarbles > 0u, "a marble to roll");
};

// The places of a marble's way: the columns of two rounds of the track along
// the side faces, and the layers of the lift.
constexpr uint8_t kTrackPlaces{56u};
constexpr uint8_t kMarblePlaces{kTrackPlaces + kLedsPerSide};

// The voxel of a marble at `place` of its way, below kMarblePlaces.
Voxel MarbleAt(uint8_t place);

}  // namespace internal
/*! \endcond */

/*!
 * \brief A marble run: marbles that roll down a track which winds twice round
 *        the cube, and are lifted to its top again.
 *
 * The track runs along the four side faces and falls by a layer each eight
 * voxels, from layer 6 to the bottom. Four marbles roll on it, a voxel a step;
 * at its end each drops into the lift beside it, which carries it from the
 * bottom to the top, where it rolls on. A marble is round again after 64 steps,
 * 3.84 s. An animation for a Player. 3 bytes of RAM.
 */
class MarbleRun {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 60 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit MarbleRun(uint16_t milliseconds_per_step =
                         internal::MarbleRunSettings::kMillisecondsPerStep);

  /*!
   * \brief Moves each marble on by a voxel.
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
  // How far the first marble is on its way.
  uint8_t place_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_MARBLERUN_H_
