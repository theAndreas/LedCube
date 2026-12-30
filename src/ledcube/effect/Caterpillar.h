// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Caterpillar, a caterpillar that spins itself a cocoon, out of which a
 *        butterfly comes.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_CATERPILLAR_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_CATERPILLAR_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of Caterpillar: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct CaterpillarSettings {
  static constexpr uint16_t kMillisecondsPerStep{60u};
  // The steps in which the caterpillar creeps by a voxel, and those in which it
  // spins a layer of the cocoon.
  static constexpr uint8_t kStepsPerVoxel{10u};
  static constexpr uint8_t kStepsPerLayer{8u};
  // The steps the cocoon hangs still, and those in which it stirs.
  static constexpr uint8_t kStillSteps{32u};
  static constexpr uint8_t kStirSteps{24u};
  /*
   * The steps the butterfly rests; those it holds a pose of its wings
   * meanwhile; those in which it flies by a voxel; and those the twig is bare.
   */
  static constexpr uint8_t kRestSteps{32u};
  static constexpr uint8_t kStepsPerSlowBeat{4u};
  static constexpr uint8_t kStepsPerFlownVoxel{4u};
  static constexpr uint8_t kEmptySteps{8u};
  static_assert((kStepsPerVoxel > 0u) && (kStepsPerLayer > 0u) &&
                    (kStepsPerSlowBeat > 0u) && (kStepsPerFlownVoxel > 0u),
                "a caterpillar and a butterfly that take time");
  // The steps from a stir of the cocoon to the next.
  static constexpr uint8_t kStepsPerStir{4u};
  static_assert(kStepsPerStir > 0u, "a cocoon that stirs");
  // The steps of a round: as many as their counter counts, which begins anew.
  static constexpr uint16_t kStepsPerRound{256u};
  static_assert(kStepsPerRound == (UINT8_MAX + 1u),
                "a round as long as the counter of its steps");
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A caterpillar: it creeps along a twig, hangs itself from its end and
 *        spins a cocoon, out of which a butterfly comes and flies away.
 *
 * It creeps for 4.8 s, a voxel each 0.6 s, and spins for 2.4 s. The cocoon
 * hangs still for 1.9 s and stirs for 1.4 s; the butterfly rests for 1.9 s and
 * flies up out of the cube within 2.4 s, 15.4 s in all with a pause. An
 * animation for a Player, a step each 60 ms. 3 bytes of RAM and a byte of
 * padding on a processor of 32 bits. In flash DrawBox(), ShiftUpward() and the
 * wings of Butterfly, unless the sketch has them.
 */
class Caterpillar {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 60 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit Caterpillar(uint16_t milliseconds_per_step =
                           internal::CaterpillarSettings::kMillisecondsPerStep);

  /*! \brief Lets the caterpillar, the cocoon or the butterfly go on. */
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
  uint8_t step_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_CATERPILLAR_H_
