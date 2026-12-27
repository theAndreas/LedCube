// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Flower, a flower that grows, opens and sheds its petals.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_FLOWER_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_FLOWER_H_

#include <Utl.h>
#include <stdint.h>
#include <utl/limits.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of Flower: a value is changed here, and the class's block
 * and docs/effects.md with it. A static_assert checks the bound of each value
 * that has one, beside it, or in the source file where the bound needs the
 * constants of that file.
 */
struct FlowerSettings {
  static constexpr uint16_t kMillisecondsPerStep{50u};
  // The steps the stem grows a layer in, and a petal a voxel.
  static constexpr uint8_t kStepsPerVoxel{8u};
  static_assert(kStepsPerVoxel > 0u, "a flower that grows");
  // The steps the blossom takes to open.
  static constexpr uint8_t kOpeningSteps{32u};
  static_assert(kOpeningSteps > 0u, "a blossom that opens");
  // The steps it blooms before the first petal comes off.
  static constexpr uint8_t kBloomSteps{24u};
  // The steps from one petal that comes off to the next.
  static constexpr uint8_t kStepsBetweenPetals{8u};
  // The steps a petal falls a layer in.
  static constexpr uint8_t kStepsPerLayerFallen{4u};
  static_assert(kStepsPerLayerFallen > 0u, "a petal that falls");
  // The steps the bare stem rests before it is done.
  static constexpr uint8_t kRestSteps{24u};
};

// The layers of its stem, the voxels of a petal and the petals.
constexpr uint8_t kStemLayers{5u};
constexpr uint8_t kPetalLength{3u};
constexpr uint8_t kPetals{8u};

// The step at which its stem is grown, its bud, its blossom open, the first
// petal comes off, the last one lies on the ground, and it is done.
constexpr uint16_t kStemGrown{kStemLayers * FlowerSettings::kStepsPerVoxel};
constexpr uint16_t kBudGrown{kStemGrown +
                             (kPetalLength * FlowerSettings::kStepsPerVoxel)};
constexpr uint16_t kOpen{kBudGrown + FlowerSettings::kOpeningSteps};
constexpr uint16_t kShedding{kOpen + FlowerSettings::kBloomSteps};
constexpr uint16_t kShed{
    kShedding + ((kPetals - 1u) * FlowerSettings::kStepsBetweenPetals) +
    ((kStemLayers - 1u) * FlowerSettings::kStepsPerLayerFallen)};
constexpr uint16_t kFlowerSteps{kShed + FlowerSettings::kRestSteps};
static_assert(kFlowerSteps <= utl::numeric_limits<uint8_t>::Max(),
              "counted in a byte");

}  // namespace internal
/*! \endcond */

/*!
 * \brief A flower that grows out of the ground, opens its blossom and sheds its
 *        petals.
 *
 * A twisted stem grows to five layers in 2 s, a bud on it to the top of the
 * cube in 1.2 s, and its eight petals open in 1.6 s to a blossom as wide as the
 * cube. After 1.2 s of bloom the petals come off one after another, each
 * turning as it falls, and lie on the ground about the bare stem. Done after
 * 10.8 s. An animation for a Player. 3 bytes of RAM. In flash Sine() with its
 * table of 65 bytes, unless the sketch has it.
 */
class Flower {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 50 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit Flower(uint16_t milliseconds_per_step =
                      internal::FlowerSettings::kMillisecondsPerStep);

  /*!
   * \brief Lets it grow, open or shed by a step; once done, changes nothing.
   */
  void Step();

  /*!
   * \brief Draws the effect on `frame`, whose voxels it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns whether it has shed its petals and rested. */
  bool IsDone() const { return step_ == internal::kFlowerSteps; }

  /*! \brief Returns the time of a step, as it was made with. */
  uint16_t GetMillisecondsPerStep() const { return milliseconds_per_step_; }

 private:
  // The steps gone by.
  uint8_t step_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_FLOWER_H_
