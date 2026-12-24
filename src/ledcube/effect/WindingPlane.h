// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief WindingPlane, an upright plane whose layers start to turn one after
 *        another, stop so too, and turn back.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_WINDINGPLANE_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_WINDINGPLANE_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of WindingPlane: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct WindingPlaneSettings {
  static constexpr uint16_t kMillisecondsPerStep{30u};
  // The angle a layer turns on a step, in 256ths of a turn.
  static constexpr uint8_t kAnglePerStep{4u};
  // The steps a layer starts after the one below it.
  static constexpr uint8_t kStepsBetweenLayers{3u};
  // The steps the plane rests after each of its two turns.
  static constexpr uint8_t kRestSteps{6u};
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief An upright plane through the cube's central axis whose layers turn one
 *        after another, first one way and then the other.
 *
 * The bottom layer starts, and each layer 3 steps after the one below, so that
 * the plane winds up as a corkscrew; each turns once and stops where it
 * started, the top layer last. After a rest of 6 steps all turn back so. It is
 * done after 182 steps, 5.46 s. An animation for a Player. 3 bytes of RAM. In
 * flash Sine() with its table of 65 bytes, unless the sketch has it.
 */
class WindingPlane {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 30 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit WindingPlane(
      uint16_t milliseconds_per_step =
          internal::WindingPlaneSettings::kMillisecondsPerStep);

  /*!
   * \brief Turns on by a step the layers that have started and not yet stopped.
   */
  void Step();

  /*!
   * \brief Draws the effect on `frame`, whose voxels it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns whether the plane has turned there and back. */
  bool IsDone() const { return step_ == kSteps; }

  /*! \brief Returns the time of a step, as it was made with. */
  uint16_t GetMillisecondsPerStep() const { return milliseconds_per_step_; }

 private:
  using Settings = internal::WindingPlaneSettings;

  // A whole turn, in the 256ths an angle is given in.
  static constexpr uint16_t kTurn{256u};
  // The steps of a turn of a layer, of all of them, the last to start as well,
  // with the rest, and of both turns.
  static constexpr uint16_t kStepsPerTurn{kTurn / Settings::kAnglePerStep};
  static constexpr uint16_t kStepsPerWay{
      kStepsPerTurn + (kLastCoordinate * Settings::kStepsBetweenLayers) +
      Settings::kRestSteps};
  static constexpr uint16_t kSteps{2u * kStepsPerWay};
  static_assert((kTurn % Settings::kAnglePerStep) == 0u,
                "a layer stops where it started");
  static_assert(kSteps <= UINT8_MAX, "the steps fit into step_");

  uint8_t step_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_WINDINGPLANE_H_
