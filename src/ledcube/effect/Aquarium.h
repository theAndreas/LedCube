// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Aquarium, fish that swim above swaying plants.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_AQUARIUM_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_AQUARIUM_H_

#include <Utl.h>
#include <stdint.h>
#include <utl/array.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/motion.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of Aquarium: a value is changed here, and the class's block
 * and docs/effects.md with it. A static_assert checks the bound of each value
 * that has one, beside it, or in the source file where the bound needs the
 * constants of that file.
 */
struct AquariumSettings {
  static constexpr uint16_t kMillisecondsPerStep{60u};
  // The part of a sway of the plants a step, in 256ths.
  static constexpr uint8_t kSwayPerStep{5u};
  // The steps a bubble takes to rise a layer.
  static constexpr uint8_t kStepsPerBubbleLayer{3u};
  static_assert(kStepsPerBubbleLayer > 0u, "a bubble that rises");
};

constexpr uint8_t kFish{2u};

// A fish: the way of its middle along x, which it looks along, and along y,
// both from the voxel at 1, and its layer.
struct Fish {
  Motion along;
  Motion across;
  uint8_t z;
};

// Their places and paces at the start, so that they are not alike.
constexpr utl::array<Fish, kFish> kFishAtTheStart{
    {{{0u, 2}, {4u, 1}, 6u}, {{20u, -1}, {16u, 1}, 3u}}};

// Lights `fish` on `frame`, its tail to one side or the other.
void DrawFish(Frame& frame, Fish const& fish, bool tail_to_the_left);

}  // namespace internal
/*! \endcond */

/*!
 * \brief An aquarium: two fish that swim to and fro above plants that sway,
 *        while bubbles rise.
 *
 * Each fish is three voxels long, with a fin on its back, and beats its tail
 * from side to side. It swims at a pace and in a layer of its own and turns
 * round at the glass. Three plants of two to three voxels sway on the ground,
 * and a bubble after the other rises from a place of chance. A step each 60 ms.
 * Its chance is from the generator that SeedEffects() seeds. An animation for a
 * Player. 17 bytes of RAM. In flash Sine() with its table of 65 bytes, unless
 * the sketch has it.
 */
class Aquarium {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 60 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit Aquarium(uint16_t milliseconds_per_step =
                        internal::AquariumSettings::kMillisecondsPerStep);

  /*!
   * \brief Moves the fish, the plants and the bubble on by a step.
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
  utl::array<internal::Fish, internal::kFish> fish_{internal::kFishAtTheStart};
  // The bubble; above the cube before the first step.
  Voxel bubble_{0u, 0u, kLedsPerSide};
  // The steps gone by since it came into its layer.
  uint8_t bubble_held_{0u};
  // The steps gone by, which wrap around with the sway of the plants.
  uint8_t step_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_AQUARIUM_H_
