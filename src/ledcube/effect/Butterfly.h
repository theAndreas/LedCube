// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
/*!
 * \file
 * \brief Butterfly, a butterfly that flies from flower to flower.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_BUTTERFLY_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_BUTTERFLY_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of Butterfly: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct ButterflySettings {
  static constexpr uint16_t kMillisecondsPerStep{60u};
  // The steps it takes to fly a voxel, and to beat its wings on once it sits.
  static constexpr uint8_t kStepsPerVoxel{2u};
  static_assert(kStepsPerVoxel > 0u, "a butterfly that flies");
  static constexpr uint8_t kStepsPerSlowBeat{4u};
  static_assert(kStepsPerSlowBeat > 0u, "wings that beat");
  // The steps it sits on a flower.
  static constexpr uint8_t kSittingSteps{32u};
  static_assert(kSittingSteps > 0u, "a butterfly that sets out from a flower");
  // The places in the air it flies to on its way to the next flower.
  static constexpr uint8_t kPlacesInTheAir{3u};
  static_assert(kPlacesInTheAir > 0u, "a way that leads through the air");
};

constexpr uint8_t kFlowers{3u};

// The poses of the wings in a beat: raised, half, spread, and half again.
constexpr uint8_t kWingPoses{4u};

// Where the butterfly sits on the first flower, where it starts.
constexpr Voxel SeatOnTheFirst() { return Voxel{2u, 1u, 2u}; }

// Where the butterfly sits on the flower `flower`, below kFlowers: over the
// middle of its blossom.
Voxel SeatOn(uint8_t flower);

// Lights the butterfly with its tail at `tail`, its wings in the pose `pose`,
// below kWingPoses. Pre: x is 2 to 5, y 6 and z 5 at most.
void DrawButterfly(Frame& frame, Voxel tail, uint8_t pose);

}  // namespace internal
/*! \endcond */

/*!
 * \brief A butterfly that flutters over three flowers and settles on one after
 *        another.
 *
 * It sits on a flower for 1.92 s and moves its wings slowly; then it flies by
 * three places of chance in the air to one of the other two flowers, a voxel
 * each 120 ms, and beats its wings four times a second. A step each 60 ms. Its
 * chance is from the generator that SeedEffects() seeds. An animation for a
 * Player. 13 bytes of RAM.
 */
class Butterfly {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 60 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit Butterfly(uint16_t milliseconds_per_step =
                         internal::ButterflySettings::kMillisecondsPerStep);

  /*!
   * \brief Flies on, or sits on, and moves the wings.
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
  void Arrive();

  Voxel tail_{internal::SeatOnTheFirst()};
  // Where it flies to.
  Voxel target_{internal::SeatOnTheFirst()};
  uint8_t flower_{0u};
  // The places in the air still to come; at 0 it flies to the flower.
  uint8_t in_the_air_{0u};
  // The steps it still sits.
  uint8_t sitting_{internal::ButterflySettings::kSittingSteps};
  uint8_t pose_{0u};
  // The steps since it flew a voxel.
  uint8_t hovered_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_BUTTERFLY_H_
