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
 * Player. 32 bytes of RAM; in flash Sine() with its table of 65 bytes, unless
 * the sketch has it.
 */
class Fountain {
 public:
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

  /*! \brief Returns the time of a step, 20 ms. */
  static constexpr uint16_t GetMillisecondsPerStep() {
    return kMillisecondsPerStep;
  }

 private:
  static constexpr uint16_t kMillisecondsPerStep{20u};
  static constexpr uint8_t kDrops{8u};

  bool IsDueToStart(uint8_t index) const;

  utl::array<internal::FountainDrop, kDrops> drops_{};
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_FOUNTAIN_H_
