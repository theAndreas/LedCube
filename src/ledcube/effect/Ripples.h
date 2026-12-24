// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Ripples, drops that fall at places of chance and spread as rings.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_RIPPLES_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_RIPPLES_H_

#include <Utl.h>
#include <stdint.h>
#include <utl/array.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of Ripples: a value is changed here, and the class's block
 * and docs/effects.md with it. A static_assert checks the bound of each value
 * that has one, beside it, or in the source file where the bound needs the
 * constants of that file.
 */
struct RipplesSettings {
  static constexpr uint16_t kMillisecondsPerStep{60u};
};

/*
 * A drop, then its ring: the column it falls in, x + 8 * y, and the steps since
 * it came in at the top, below 0 while it waits for its first time.
 */
struct Ripple {
  uint8_t column;
  int8_t age;
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief Three drops that fall one after another at places of chance and spread
 *        as rings across the bottom layer.
 *
 * A drop falls a layer a step, then its ring widens by a voxel a step, four
 * times, cut off at the walls, where Splash has the central axis alone; then it
 * falls anew. The three are 4 steps apart. It starts dark. An animation for a
 * Player. 8 bytes of RAM.
 */
class Ripples {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 60 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit Ripples(uint16_t milliseconds_per_step =
                       internal::RipplesSettings::kMillisecondsPerStep);

  /*!
   * \brief Lets each drop fall, or its ring widen, by a step.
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
  static constexpr uint8_t kDrops{3u};

  // The steps a drop starts after the one before, a third of its time.
  static constexpr int8_t kStepsBetweenDrops{4};

  utl::array<internal::Ripple, kDrops> ripples_{
      {{0u, -1},
       {0u, -1 - kStepsBetweenDrops},
       {0u, -1 - (2 * kStepsBetweenDrops)}}};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_RIPPLES_H_
