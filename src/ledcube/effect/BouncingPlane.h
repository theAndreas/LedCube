// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief BouncingPlane, a plane that moves back and forth along each axis.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_BOUNCINGPLANE_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_BOUNCINGPLANE_H_

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/BackAndForth.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of BouncingPlane: a value is changed here, and the class's
 * block and the README with it. A static_assert checks the bound of each value
 * that has one, beside it, or in the source file where the bound needs the
 * constants of that file.
 */
struct BouncingPlaneSettings {
  static constexpr uint16_t kMillisecondsPerStep{60u};
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A plane that moves through the cube and back, along z, then x, then y,
 *        a voxel a step.
 *
 * Along each axis it starts at 0, the first time as the bottom layer, and it
 * is done once back at y 0: 44 steps, 2.6 s. An animation for a Player. 7
 * bytes of RAM.
 */
class BouncingPlane {
 public:
  /*! \brief Makes the effect, which steps each 60 ms. */
  BouncingPlane() = default;

  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit BouncingPlane(uint16_t milliseconds_per_step);

  /*!
   * \brief Moves the plane a voxel on, or turns it to the next axis once back
   *        at 0; once done, it stays at its end.
   */
  void Step();

  /*!
   * \brief Draws the plane on `frame`, which it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns whether it has bounced along each axis. */
  bool IsDone() const { return phase_ == Phase::kDone; }

  /*! \brief Returns the time of a step, as it was made with. */
  uint16_t GetMillisecondsPerStep() const { return milliseconds_per_step_; }

 private:
  enum class Phase : uint8_t {
    kBouncing,  // Up along the axis and back
    kTurning,   // Back at 0, to the next axis at the next step
    kDone       // Back at 0 along y
  };

  void StepBouncing();
  void StepTurning();

  Phase phase_{Phase::kBouncing};
  Axis axis_{Axis::kZ};
  internal::BackAndForth bounce_{kLastCoordinate};
  uint16_t milliseconds_per_step_{
      internal::BouncingPlaneSettings::kMillisecondsPerStep};
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_BOUNCINGPLANE_H_
