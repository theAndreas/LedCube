// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Atom, a nucleus with three electrons on orbits across the axes.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_ATOM_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_ATOM_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of Atom: a value is changed here, and the class's block and
 * docs/effects.md with it. A static_assert checks the bound of each value that
 * has one, beside it, or in the source file where the bound needs the constants
 * of that file.
 */
struct AtomSettings {
  static constexpr uint16_t kMillisecondsPerStep{30u};
  // The angle it turns on a step, in 256ths of a turn.
  static constexpr uint8_t kAnglePerStep{4u};
  // The angle its tail lies behind an electron.
  static constexpr uint8_t kTail{16u};
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A nucleus of 2 x 2 x 2 voxels in the center and three electrons about
 *        it, each on a circle across an axis of its own.
 *
 * An electron is a voxel with one behind it as a tail, and goes round once each
 * 1.9 s, a third of a turn after the other. An animation for a Player. 3 bytes
 * of RAM. In flash Sine() with its table of 65 bytes, unless the sketch has it.
 */
class Atom {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 30 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit Atom(uint16_t milliseconds_per_step =
                    internal::AtomSettings::kMillisecondsPerStep);

  /*!
   * \brief Moves the electrons on by 4 of the 256ths of a turn.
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
  // The angle it has turned, in 256ths of a turn.
  uint8_t angle_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_ATOM_H_
