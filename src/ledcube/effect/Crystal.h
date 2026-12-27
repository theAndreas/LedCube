// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Crystal, a crystal that grows out of points that wander.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_CRYSTAL_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_CRYSTAL_H_

#include <Utl.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/limits.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/Wanderer.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of Crystal: a value is changed here, and the class's block
 * and docs/effects.md with it. A static_assert checks the bound of each value
 * that has one, beside it, or in the source file where the bound needs the
 * constants of that file.
 */
struct CrystalSettings {
  static constexpr uint16_t kMillisecondsPerStep{50u};
  // The points that wander at a time.
  static constexpr uint8_t kPoints{10u};
  static_assert(kPoints > 0u, "a point to stick");
  // The voxels at which the crystal is grown; a few more may stick in the same
  // step.
  static constexpr uint8_t kVoxels{64u};
  static_assert(kVoxels > 1u, "a crystal that grows from its seed");
  static_assert((kVoxels + kPoints) <= utl::numeric_limits<uint8_t>::Max(),
                "counted in a byte");
  // The steps it rests before it is done.
  static constexpr uint8_t kRestSteps{20u};
  static_assert(kRestSteps > 0u, "a rest, which the steps are counted of");
};

// A voxel of chance on a face of the cube, where a point comes in.
Voxel VoxelOnAFace();

}  // namespace internal
/*! \endcond */

/*!
 * \brief A crystal that grows by diffusion-limited aggregation: points wander
 *        in from the faces and stick where they touch it.
 *
 * It starts with a voxel in the middle as the seed. Ten points wander through
 * the cube by chance, a voxel a step of 50 ms; one that comes beside the
 * crystal stays and is a part of it, and another comes in at a face for it. So
 * the crystal branches out, as an arm catches the points before they get
 * between the arms. Grown to 64 voxels it rests, the points gone, and is done a
 * second later, after 4 to 16 s, mostly some 8 s, as chance has it. Its chance
 * is from the generator that SeedEffects() seeds. An animation for a Player.
 * 118 bytes of RAM, 64 of them the crystal and 5 a point.
 */
class Crystal {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 50 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit Crystal(uint16_t milliseconds_per_step =
                       internal::CrystalSettings::kMillisecondsPerStep);

  /*!
   * \brief Moves each point a voxel on, and lets it stick where it touches the
   *        crystal; at the first step, puts the seed and the points. Once done,
   *        changes nothing.
   */
  void Step();

  /*!
   * \brief Draws the crystal, and the points while it grows, on `frame`, which
   *        it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns whether the crystal is grown and has rested. */
  bool IsDone() const {
    return rested_ == internal::CrystalSettings::kRestSteps;
  }

  /*! \brief Returns the time of a step, as it was made with. */
  uint16_t GetMillisecondsPerStep() const { return milliseconds_per_step_; }

 private:
  // Puts the seed and the points.
  void Begin();
  // Moves the point a voxel on, and has it stick where it touches the crystal.
  void MoveOn(internal::Wanderer& point);

  Frame crystal_{};
  utl::array<internal::Wanderer, internal::CrystalSettings::kPoints> points_{};
  // The voxels of the crystal: 0 before the first step.
  uint8_t voxels_{0u};
  // The steps since it was grown.
  uint8_t rested_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_CRYSTAL_H_
