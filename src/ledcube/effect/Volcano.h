// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Volcano, a volcano that rumbles, erupts and cools down.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_VOLCANO_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_VOLCANO_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of Volcano: a value is changed here, and the class's block
 * and docs/effects.md with it. A static_assert checks the bound of each value
 * that has one, beside it, or in the source file where the bound needs the
 * constants of that file.
 */
struct VolcanoSettings {
  static constexpr uint16_t kMillisecondsPerStep{50u};
  // The steps it rumbles, those lava comes out of its crater, and those it
  // takes to cool down.
  static constexpr uint8_t kRumbleSteps{40u};
  static constexpr uint8_t kEruptionSteps{100u};
  static constexpr uint8_t kCoolingSteps{50u};
  // The steps from a bomb of lava to the next.
  static constexpr uint8_t kStepsBetweenBombs{2u};
  static_assert(kStepsBetweenBombs > 0u, "a bomb after the other");
  // The steps a stream of lava takes to run down a layer.
  static constexpr uint8_t kStepsPerLayer{5u};
  static_assert(kStepsPerLayer > 0u, "a stream that runs");
};

constexpr uint8_t kVolcanoSteps{VolcanoSettings::kRumbleSteps +
                                VolcanoSettings::kEruptionSteps +
                                VolcanoSettings::kCoolingSteps};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A volcano that rumbles, throws out bombs of lava while streams of it
 *        run down its slopes, and cools down.
 *
 * The crater and the ridges of a cone of three layers are lit all the time. For
 * 2 s smoke puffs out of the crater, and at last the mountain quakes. For 5 s
 * bombs then fly up and outward from the crater, each on a parabola, while the
 * streams run down one after another until the slopes are covered; then these
 * go dark from the top down. It is done after 9.5 s, a step each 50 ms. Its
 * chance is from the generator that SeedEffects() seeds. An animation for a
 * Player. 4 bytes of RAM. In flash Sine() with its table of 65 bytes, unless
 * the sketch has it.
 */
class Volcano {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 50 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit Volcano(uint16_t milliseconds_per_step =
                       internal::VolcanoSettings::kMillisecondsPerStep);

  /*!
   * \brief Moves it on by a step; the first draws by chance how it erupts. Once
   *        done, changes nothing.
   */
  void Step();

  /*!
   * \brief Draws the effect on `frame`, whose voxels it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns whether it has cooled down. */
  bool IsDone() const { return step_ == internal::kVolcanoSteps; }

  /*! \brief Returns the time of a step, as it was made with. */
  uint16_t GetMillisecondsPerStep() const { return milliseconds_per_step_; }

 private:
  uint8_t step_{0u};
  // The angle of the first bomb, by chance, and with it of all the others.
  uint8_t turn_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_VOLCANO_H_
