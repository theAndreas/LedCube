// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Fireworks, a rocket that rises and bursts into sparks.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_FIREWORKS_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_FIREWORKS_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

// A rocket, as chance launched it.
struct Rocket {
  // Where it bursts: it rises along x and y from the bottom to the layer z.
  Voxel burst;
  // How far its sparks are turned about its way, in 256ths of a turn.
  uint8_t turn;
};

/*
 * A rocket launched anew, its chance from the generator SeedEffects() seeds:
 * it bursts at x and y of 2 to 5, in layer 4 or 5.
 */
Rocket Launched();

/*
 * Lights on `frame` what `rocket` shows `step` steps after its launch: from 1
 * on the rocket, a layer each 2 steps, with a voxel of its tail below, and
 * from the step after it reached its layer on the sparks; none before its
 * launch, at 0, nor once the last spark is out.
 */
void DrawRocket(Frame& frame, Rocket rocket, uint8_t step);

/*
 * The configuration of Fireworks: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct FireworksSettings {
  static constexpr uint16_t kMillisecondsPerStep{40u};
  // The steps until done, the last of them dark.
  static constexpr uint8_t kSteps{36u};
  static constexpr uint8_t kStepsPerLayer{2u};
  static_assert(kStepsPerLayer > 0u, "a rocket that rises");
  // Where a rocket bursts: x and y of 2 to 5, z of 4 or 5.
  static constexpr uint8_t kFirstPlace{2u};
  static constexpr uint32_t kPlaces{4u};
  static_assert(kPlaces > 0u, "a place of chance at least");
  static_assert((kFirstPlace + kPlaces) <= kLedsPerSide,
                "a rocket within the cube");
  static constexpr uint8_t kLowestBurst{4u};
  static constexpr uint32_t kBursts{2u};
  static_assert(kBursts > 0u, "a layer of chance at least");
  // The steps a spark burns, 12 to 20, by its number.
  static constexpr uint8_t kShortestBurn{12u};
  static constexpr uint8_t kBurns{9u};
  static_assert(kBurns > 0u, "a time to burn at least");
  // In 64ths of a voxel: the speed a spark flies off at, a part a step slower
  // each step, and the share of a part it falls faster each step, a third.
  static constexpr int16_t kBurstSpeed{21};
  static constexpr int16_t kFallOf{6};
  static_assert(kFallOf > 0, "a fall that is a share of its steps");
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A firework: a rocket that rises from the bottom and bursts into 20
 *        sparks, which fly apart as a sphere, slow down, sink and go out one
 *        after another.
 *
 * The rocket rises at x and y of 2 to 5, a layer each 80 ms, and bursts in
 * layer 4 or 5; its place, its height and how the sparks are turned are of
 * chance, from the generator that SeedEffects() seeds. The sparks fly up to 3
 * voxels wide and burn for 0.48 to 0.8 s; those that leave the cube at a side
 * are not seen. Done dark after 36 steps, 1.44 s: a playlist that gives it
 * several runs launches a rocket in each. An animation for a Player. 7 bytes
 * of RAM; in flash Sine() with its table of 65 bytes, unless the sketch has
 * it.
 */
class Fireworks {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 40 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit Fireworks(uint16_t milliseconds_per_step =
                         internal::FireworksSettings::kMillisecondsPerStep);

  /*!
   * \brief Launches the rocket at the first step, then moves it and its sparks
   *        on; once done, stays dark.
   */
  void Step();

  /*!
   * \brief Draws the rocket or its sparks on `frame`, which it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns whether the dark after the last spark is over. */
  bool IsDone() const;

  /*! \brief Returns the time of a step, as it was made with. */
  uint16_t GetMillisecondsPerStep() const { return milliseconds_per_step_; }

 private:
  internal::Rocket rocket_{};
  // The steps made, 0 before the launch.
  uint8_t steps_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_FIREWORKS_H_
