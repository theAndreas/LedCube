// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Tornado, a funnel that widens upward and turns about the central axis.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_TORNADO_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_TORNADO_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of Tornado: a value is changed here, and the class's block
 * and docs/effects.md with it. A static_assert checks the bound of each value
 * that has one, beside it, or in the source file where the bound needs the
 * constants of that file.
 */
struct TornadoSettings {
  static constexpr uint16_t kMillisecondsPerStep{30u};
  // The angle the funnel turns on a step, in 256ths of a turn.
  static constexpr uint8_t kAnglePerStep{8u};
  /*
   * Half a turn over the cube's 8 layers. An eighth, a turn over them, would
   * put each voxel halfway between two strands of the layer below, a lattice
   * rather than a spiral.
   */
  static constexpr uint8_t kAnglePerLayer{16u};
  // The strands, evenly apart about the funnel.
  static constexpr uint8_t kStrands{4u};
  static_assert(kStrands > 0u, "a strand at least");
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A funnel about the cube's central axis, a voxel at the bottom and the
 *        cube's width at the top, of four strands that twist upward and turn
 *        about the axis.
 *
 * Each layer has a voxel of each strand, a quarter turn apart, on a circle of
 * a diameter as many voxels as the layer's number, where Cosine() and Sine()
 * place it. The strands twist a sixteenth of a turn a layer, half a turn over
 * the cube's height, and turn once each 0.96 s. An animation for a Player. 3
 * bytes of RAM; in flash Sine() with its table of 65 bytes, unless the sketch
 * has it.
 */
class Tornado {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 30 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit Tornado(uint16_t milliseconds_per_step =
                       internal::TornadoSettings::kMillisecondsPerStep);

  /*! \brief Turns the funnel by 8 of the 256ths of a turn. */
  void Step();

  /*!
   * \brief Draws the funnel on `frame`, which it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns false: the funnel turns on and on. */
  static constexpr bool IsDone() { return false; }

  /*! \brief Returns the time of a step, as it was made with. */
  uint16_t GetMillisecondsPerStep() const { return milliseconds_per_step_; }

 private:
  // The angle of the first strand in the bottom layer, in 256ths of a turn.
  uint8_t phase_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_TORNADO_H_
