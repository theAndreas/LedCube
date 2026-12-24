// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Lightning, a zigzag from the top to the bottom that flashes and goes
 *        out.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_LIGHTNING_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_LIGHTNING_H_

#include <Utl.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/limits.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of Lightning: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct LightningSettings {
  static constexpr uint16_t kMillisecondsPerStep{50u};
  // The steps until done, and those after which the bolt is lit: 1, 2 and 4,
  // a bit each.
  static constexpr uint8_t kSteps{10u};
  static_assert(kSteps < utl::numeric_limits<uint16_t>::digits,
                "a bit of kLitSteps for each step, the last among them");
  static constexpr uint16_t kLitSteps{0x16u};
  // The first point among x and y 2 to 5; each next one up to 2 aside.
  static constexpr uint32_t kStarts{4u};
  static_assert(kStarts > 0u, "a first point of chance at least");
  static constexpr uint8_t kFirstStart{2u};
  static_assert((kFirstStart + kStarts) <= kLedsPerSide,
                "a first point within the cube");
  static constexpr uint32_t kTurns{5u};
  static constexpr int_fast16_t kFarthestTurn{2};
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A bolt of lightning: a zigzag of four lines from the top layer to the
 *        bottom, which flashes for two steps, flickers out for one, flashes
 *        again and goes out.
 *
 * The bolt starts at x and y of 2 to 5 in the top layer and turns by up to
 * two voxels along x and y at each of its bends, at layers 5, 3 and 1, and at
 * its end in the bottom layer, kept within the cube; all by chance from the
 * generator that SeedEffects() seeds. Done dark after 10 steps, 0.5 s. An
 * animation for a Player. 13 bytes of RAM; in flash DrawLine().
 */
class Lightning {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 50 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit Lightning(uint16_t milliseconds_per_step =
                         internal::LightningSettings::kMillisecondsPerStep);

  /*!
   * \brief Strikes at the first step, then flashes on; once done, stays dark.
   */
  void Step();

  /*!
   * \brief Draws the bolt on `frame` while it flashes, which it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns whether it has flashed and gone out. */
  bool IsDone() const;

  /*! \brief Returns the time of a step, as it was made with. */
  uint16_t GetMillisecondsPerStep() const { return milliseconds_per_step_; }

 private:
  // The bolt's ends and bends.
  static constexpr uint8_t kPoints{5u};

  void Strike();

  // The x and y of each point, from the top down.
  utl::array<uint8_t, kPoints> xs_{};
  utl::array<uint8_t, kPoints> ys_{};
  // The steps made, 0 before it strikes.
  uint8_t steps_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_LIGHTNING_H_
