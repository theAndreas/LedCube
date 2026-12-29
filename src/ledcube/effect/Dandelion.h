// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Dandelion, a dandelion whose seeds the wind carries off.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_DANDELION_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_DANDELION_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of Dandelion: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct DandelionSettings {
  static constexpr uint16_t kMillisecondsPerStep{50u};
  // The steps before the wind takes the first seed, those from a seed to the
  // next, those a seed flies, and those the bare head stands at the end.
  static constexpr uint8_t kCalmSteps{25u};
  static constexpr uint8_t kStepsBetweenSeeds{5u};
  static constexpr uint8_t kFlightSteps{25u};
  static constexpr uint8_t kBareSteps{25u};
  // The steps in which a seed flies a voxel on, and those in which it rises
  // one.
  static constexpr uint8_t kStepsPerVoxel{3u};
  static constexpr uint8_t kStepsPerLayer{6u};
  static_assert(kStepsPerVoxel > 0u, "a seed that flies on");
  static_assert(kStepsPerLayer > 0u, "a seed that rises");
  static_assert((kFlightSteps / kStepsPerVoxel) >= kLedsPerSide,
                "a seed that has left the cube at the end of its flight");
};

constexpr uint8_t kSeeds{32u};
constexpr uint8_t kDandelionSteps{
    DandelionSettings::kCalmSteps +
    ((kSeeds - 1u) * DandelionSettings::kStepsBetweenSeeds) +
    DandelionSettings::kFlightSteps + DandelionSettings::kBareSteps};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A dandelion whose seeds the wind carries off, one by one.
 *
 * On a stem of four layers stands a ball of 32 seeds about a heart, one of them
 * hidden in the upper end of the stem until it flies. After 1.3 s the wind
 * takes a seed each quarter of a second, in an order of chance, and carries it
 * to the right, as seen from the front, and up out of the cube, until the heart
 * is bare. It is done after 11.5 s, a step each 50 ms. Its chance is from the
 * generator that SeedEffects() seeds. An animation for a Player. 4 bytes of
 * RAM.
 */
class Dandelion {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 50 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit Dandelion(uint16_t milliseconds_per_step =
                         internal::DandelionSettings::kMillisecondsPerStep);

  /*!
   * \brief Lets the seeds fly on by a step; the first draws their order by
   *        chance. Once done, changes nothing.
   */
  void Step();

  /*!
   * \brief Draws the effect on `frame`, whose voxels it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns whether the seeds are gone, and the bare head was seen. */
  bool IsDone() const { return step_ == internal::kDandelionSteps; }

  /*! \brief Returns the time of a step, as it was made with. */
  uint16_t GetMillisecondsPerStep() const { return milliseconds_per_step_; }

 private:
  uint8_t step_{0u};
  // The seed that goes first, by chance, and with it the order of the others.
  uint8_t first_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_DANDELION_H_
