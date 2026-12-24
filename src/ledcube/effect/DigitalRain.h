// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief DigitalRain, streaks that fall through the cube with a tail.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_DIGITALRAIN_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_DIGITALRAIN_H_

#include <Utl.h>
#include <stdint.h>
#include <utl/limits.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/Drops.h"
#include "ledcube/picture/Picture.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of DigitalRain: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct DigitalRainSettings {
  static constexpr uint16_t kMillisecondsPerStep{50u};
  // The voxels of a streak on a frame: its head and the two of its tail above
  // it.
  static constexpr uint8_t kLength{3u};
  static_assert(kLength > 0u, "a streak of its head at least");
  static_assert((kLastCoordinate + kLength - 1u) <=
                    utl::numeric_limits<uint8_t>::Max(),
                "a tail whose layers a byte counts");
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief Rain of streaks, as in the film "The Matrix": the drops of Rain, each
 *        with a tail above it.
 *
 * On a frame the tail is two voxels long, for a length in place of a
 * brightness; on a picture, four voxels that fade, at levels 6, 3, 2 and 1
 * below the head's full level. Its chance from the generator that
 * SeedEffects() seeds. An animation for a Player. 27 bytes of RAM.
 */
class DigitalRain {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 50 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit DigitalRain(uint16_t milliseconds_per_step =
                           internal::DigitalRainSettings::kMillisecondsPerStep);

  /*!
   * \brief Lets each streak fall a layer, or come in again after the bottom.
   */
  void Step();

  /*!
   * \brief Draws the streaks on `frame`, which it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*!
   * \brief Draws the streaks on `picture`, which it darkens first, with tails
   *        that fade.
   *
   * Where two streaks fall in a column, a voxel of both keeps the brighter
   * level.
   *
   * \param[in,out] picture The picture to draw on.
   */
  void Draw(Picture& picture) const;

  /*! \brief Returns false: digital rain falls on and on. */
  static constexpr bool IsDone() { return false; }

  /*! \brief Returns the time of a step, as it was made with. */
  uint16_t GetMillisecondsPerStep() const { return milliseconds_per_step_; }

 private:
  internal::Drops drops_{};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_DIGITALRAIN_H_
