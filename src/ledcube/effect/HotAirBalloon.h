// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief HotAirBalloon, a balloon that flies over hills.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_HOTAIRBALLOON_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_HOTAIRBALLOON_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of HotAirBalloon: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct HotAirBalloonSettings {
  static constexpr uint16_t kMillisecondsPerStep{40u};
  // In 256ths of a round: how far it rises or sinks on a step.
  static constexpr uint8_t kAnglePerStep{1u};
  // The steps in which it flies a voxel on.
  static constexpr uint8_t kStepsPerVoxel{8u};
  static_assert(kStepsPerVoxel > 0u, "a balloon that flies");
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A hot-air balloon with its basket, which rises and sinks slowly while
 *        hills pass under it.
 *
 * Its burner flares between the basket and the balloon while it rises. It rises
 * and sinks once in 10.24 s, and the hills run by a voxel each 0.32 s along x,
 * a step each 40 ms. An animation for a Player. 4 bytes of RAM. In flash
 * DrawBox() and Sine() with its table of 65 bytes, unless the sketch has them.
 */
class HotAirBalloon {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 40 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit HotAirBalloon(
      uint16_t milliseconds_per_step =
          internal::HotAirBalloonSettings::kMillisecondsPerStep);

  /*! \brief Lets the balloon rise or sink, and the hills run by. */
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
  uint8_t phase_{0u};
  // The steps flown, of the kStepsPerVoxel * 8 until the hills repeat.
  uint8_t flown_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_HOTAIRBALLOON_H_
