// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Fountain, drops that shoot up from the middle of the bottom and fall
 *        back on parabolas.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_FOUNTAIN_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_FOUNTAIN_H_

#include <Utl.h>
#include <stdint.h>
#include <utl/array.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * A drop of a fountain, as it was shot up, and the steps since. A voxel is 64
 * parts, and gravity slows it by a part a step each step, as BouncingBall
 * falls. A rise of 0 is a drop not yet shot up.
 */
struct FountainDrop {
  // The direction it flies outward, in 256ths of a turn.
  uint8_t angle;
  // Its speed upward when shot up, 24 to 31 parts a step, and outward, 1 to 3.
  uint8_t rise;
  uint8_t spread;
  // The steps since it was shot up, until it is back on the bottom.
  uint8_t age;
};

// The steps after which `drop` is back on the bottom: its height is 0 again a
// step before, and below the bottom at this one.
uint8_t StepsOfFlight(FountainDrop drop);

/*
 * The voxel of `drop` at its age, which is below StepsOfFlight(): from the
 * voxel of the middle of the bottom on its side of the central axis, outward
 * along its angle and up and down on a parabola.
 */
Voxel PositionOf(FountainDrop drop);

/*
 * A drop shot up anew, its chance from the generator SeedEffects() seeds: in
 * a direction of chance, at 24 to 31 parts a step upward and 1 to 3 outward.
 */
FountainDrop ShotUp();

// `drop` a step later: a step older, or shot up anew once back on the bottom.
FountainDrop Flown(FountainDrop drop);

/*
 * The configuration of Fountain: a value is changed here, and the class's block
 * and docs/effects.md with it. A static_assert checks the bound of each value
 * that has one, beside it, or in the source file where the bound needs the
 * constants of that file.
 */
struct FountainSettings {
  static constexpr uint16_t kMillisecondsPerStep{20u};
  static constexpr uint8_t kDrops{8u};
  /*
   * The speeds of chance a drop is shot up at, in parts of a voxel a step:
   * upward 24 to 31, so that it rises 276 to 465 parts, to layer 4 to 7, as
   * one of speed v rises v * (v - 1) / 2; outward 1 to 3, so that it lands at
   * most 32 + 3 * 61 parts from the axis, 215 of the 256 to the wall.
   */
  static constexpr uint8_t kSlowestRise{24u};
  static_assert(kSlowestRise > 0u,
                "a rise above 0, as 0 marks a drop not yet shot up");
  static constexpr uint32_t kRises{8u};
  static_assert(kRises > 0u, "a rise of chance at least");
  static constexpr uint8_t kNarrowestSpread{1u};
  static constexpr uint32_t kSpreads{3u};
  static_assert(kSpreads > 0u, "a spread of chance at least");
  // The steps the drop before flies before the next is first shot up, 140 ms.
  static constexpr uint8_t kStagger{7u};
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A fountain: eight drops that shoot up from the middle of the bottom,
 *        fly outward on parabolas and fall back, on and on.
 *
 * Each drop is shot up in a direction of chance, at a speed of chance, so that
 * it rises to layer 4 to 7 and lands 1.2 to 3.4 voxels from the central axis,
 * after 0.96 to 1.24 s; once back on the bottom it is shot up anew. At the
 * start they are shot up one after another, 140 ms apart, and then drift
 * apart by their flights of chance. Gravity is that of BouncingBall. It draws
 * its chance from the generator that SeedEffects() seeds. An animation for a
 * Player. 34 bytes of RAM; in flash Sine() with its table of 65 bytes, unless
 * the sketch has it.
 */
class Fountain {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 20 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit Fountain(uint16_t milliseconds_per_step =
                        internal::FountainSettings::kMillisecondsPerStep);

  /*! \brief Moves each drop a step on its flight, and shoots up those due. */
  void Step();

  /*!
   * \brief Draws the drops on `frame`, which it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns false: the fountain plays on and on. */
  static constexpr bool IsDone() { return false; }

  /*! \brief Returns the time of a step, as it was made with. */
  uint16_t GetMillisecondsPerStep() const { return milliseconds_per_step_; }

 private:
  bool IsDueToStart(uint8_t index) const;

  utl::array<internal::FountainDrop, internal::FountainSettings::kDrops>
      drops_{};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_FOUNTAIN_H_
