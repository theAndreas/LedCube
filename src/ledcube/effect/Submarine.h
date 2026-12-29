// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Submarine, a submarine that dives and looks out by its periscope.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_SUBMARINE_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_SUBMARINE_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of Submarine: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct SubmarineSettings {
  static constexpr uint16_t kMillisecondsPerStep{60u};
  /*
   * The steps in which it lies at the surface; in which it sinks by a voxel, or
   * rises by one; in which it runs near the ground; in which its periscope goes
   * out by a voxel, or in by one; and in which that looks one way of four.
   */
  static constexpr uint8_t kSurfacedSteps{64u};
  static constexpr uint8_t kStepsPerVoxel{12u};
  static constexpr uint8_t kDeepSteps{40u};
  static constexpr uint8_t kPeriscopeSteps{4u};
  static constexpr uint8_t kLookSteps{8u};
  static_assert((kStepsPerVoxel > 0u) && (kPeriscopeSteps > 0u) &&
                    (kLookSteps > 0u),
                "a dive, a periscope and a look that take time");
  // The steps in which the water drifts by a voxel, and in which the screw
  // makes a quarter turn.
  static constexpr uint8_t kDriftSteps{4u};
  static constexpr uint8_t kScrewSteps{2u};
  static_assert((kDriftSteps > 0u) && (kScrewSteps > 0u),
                "a water and a screw that move");
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A submarine that dives, runs near the ground, comes up to look round
 *        by its periscope, and surfaces.
 *
 * The water is the line of waves along both sides of the cube, which drifts
 * past. The submarine lies at the surface for 3.84 s, sinks by 4 voxels within
 * 2.88 s and runs near the ground for 2.4 s. It rises by 2, puts out its
 * periscope, looks each of the four ways for 0.48 s and draws it in, and rises
 * by 2 again: 15.36 s in all, a step each 60 ms. An animation for a Player. 3
 * bytes of RAM and a byte of padding on a processor of 32 bits. In flash
 * DrawBox(), unless the sketch has it.
 */
class Submarine {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 60 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit Submarine(uint16_t milliseconds_per_step =
                         internal::SubmarineSettings::kMillisecondsPerStep);

  /*! \brief Drives on, sinks, rises or looks round. */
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
  uint8_t step_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_SUBMARINE_H_
