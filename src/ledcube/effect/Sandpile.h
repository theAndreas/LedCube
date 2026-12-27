// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Sandpile, columns of sand that topple in avalanches.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_SANDPILE_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_SANDPILE_H_

#include <Utl.h>
#include <stdint.h>
#include <utl/array.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of Sandpile: a value is changed here, and the class's block
 * and docs/effects.md with it. A static_assert checks the bound of each value
 * that has one, beside it, or in the source file where the bound needs the
 * constants of that file.
 */
struct SandpileSettings {
  static constexpr uint16_t kMillisecondsPerStep{80u};
  // The grains of a column at the start, of chance: this many at least, and at
  // most.
  static constexpr uint8_t kFewestGrains{1u};
  static constexpr uint8_t kMostGrains{3u};
  static_assert(kFewestGrains <= kMostGrains, "a range to draw from");
};

// The grains of each column, by y and then by x.
using SandHeights = utl::array<utl::array<uint8_t, kLedsPerSide>, kLedsPerSide>;

/*
 * Lets each column of `heights` that has four grains or more hand one to each
 * of the four beside it, all at the same time, and returns whether one did.
 */
bool Topple(SandHeights& heights);

}  // namespace internal
/*! \endcond */

/*!
 * \brief The sandpile of Bak, Tang and Wiesenfeld: a grain falls after the
 *        other, and now and then one sets off an avalanche.
 *
 * It starts with a column of one to three grains, two voxels each, on each of
 * the 64 places of the ground. Grains fall onto the four in the middle, by
 * chance, a layer a step of 80 ms. A column of four topples: it stands as high
 * as the cube for a step and then hands a grain to each of the four beside it,
 * which may topple in turn, so that the avalanche runs outward; what falls over
 * the edge is gone. Most grains just lie, a few move half the cube. Its chance
 * is from the generator that SeedEffects() seeds. An animation for a Player.
 * 70 bytes of RAM, 64 of them the columns.
 */
class Sandpile {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 80 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit Sandpile(uint16_t milliseconds_per_step =
                        internal::SandpileSettings::kMillisecondsPerStep);

  /*!
   * \brief Lets the columns of four grains topple, or, where none is, the grain
   *        fall a layer; at the first step, puts the sand.
   */
  void Step();

  /*!
   * \brief Draws the sand and the grain that falls on `frame`, which it darkens
   *        first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns false: it runs on and on. */
  static constexpr bool IsDone() { return false; }

  /*! \brief Returns the time of a step, as it was made with. */
  uint16_t GetMillisecondsPerStep() const { return milliseconds_per_step_; }

 private:
  // Puts the sand of chance, and the first grain.
  void Begin();
  // Lets a grain start at the top, above one of the columns in the middle.
  void DropAGrain();

  internal::SandHeights heights_{};
  // The grain that falls.
  Voxel grain_{};
  // Whether the sand is put, at the first step.
  bool has_begun_{false};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_SANDPILE_H_
