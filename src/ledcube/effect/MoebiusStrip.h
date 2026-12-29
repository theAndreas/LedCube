// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief MoebiusStrip, a ribbon that runs along a Moebius strip.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_MOEBIUSSTRIP_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_MOEBIUSSTRIP_H_

#include <Utl.h>
#include <stdint.h>
#include <utl/limits.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of MoebiusStrip: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct MoebiusStripSettings {
  static constexpr uint16_t kMillisecondsPerStep{40u};
  // The part of a round it runs on a step, in 256ths.
  static constexpr uint8_t kTurnPerStep{2u};
  // The ribbon is drawn as lines across it, as far apart as it runs on a step,
  // so that each voxel stays lit until the ribbon has passed and none flickers.
  static constexpr uint8_t kLines{85u};
  static_assert(kLines > 0u, "a ribbon that is seen");
  static_assert((kLines * kTurnPerStep) <= utl::numeric_limits<uint8_t>::Max(),
                "a gap between its ends");
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A ribbon that runs along a Moebius strip about the central axis.
 *
 * On its way round it turns over by half a turn: it stands upright on one side
 * of the cube and lies flat on the other, and comes back upside down, so that
 * only after two rounds each of its edges is where it was. It covers two thirds
 * of the strip. A round takes 5.1 s, a step 40 ms. An animation for a Player. 3
 * bytes of RAM. In flash Sine() with its table of 65 bytes, unless the sketch
 * has it.
 */
class MoebiusStrip {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 40 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit MoebiusStrip(
      uint16_t milliseconds_per_step =
          internal::MoebiusStripSettings::kMillisecondsPerStep);

  /*!
   * \brief Moves the ribbon on along the strip.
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
  // Where the front end of the ribbon is, in 256ths of a round.
  uint8_t angle_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_MOEBIUSSTRIP_H_
