// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief MeltingCrystal, a crystal that melts and boils away, and freezes
 *        again.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_MELTINGCRYSTAL_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_MELTINGCRYSTAL_H_

#include <Utl.h>
#include <stdint.h>
#include <utl/array.h>

#include "ledcube/Frame.h"
#include "ledcube/graphics/point.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of MeltingCrystal: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct MeltingCrystalSettings {
  static constexpr uint16_t kMillisecondsPerStep{50u};
  // The steps the crystal is still, and those in which it trembles more and
  // more, until it melts.
  static constexpr uint8_t kStillSteps{24u};
  static constexpr uint8_t kWarmSteps{40u};
  // The steps it is all liquid, on the way up and on the way down, all gas, and
  // a crystal again before the next round.
  static constexpr uint8_t kLiquidSteps{32u};
  static constexpr uint8_t kGasSteps{48u};
  static constexpr uint8_t kFrozenSteps{16u};
  // The chance in 256ths that an atom of the crystal is out of its place grows
  // by as much in a step.
  static constexpr uint8_t kTremblePerStep{2u};
  // The layers of the liquid.
  static constexpr uint8_t kLiquidLayers{2u};
  static_assert((kLiquidLayers > 0u) && (kLiquidLayers <= kLedsPerSide),
                "a liquid within the cube");
};

// The atoms along x and along y, and the layers of the crystal, a voxel free
// between each and the next.
constexpr uint8_t kAtomsPerRow{4u};
constexpr uint8_t kCrystalLayers{3u};
constexpr uint8_t kAtoms{kAtomsPerRow * kAtomsPerRow * kCrystalLayers};

// An atom: its voxel, and the axes along which it flies up as a gas, bit 0 for
// x, bit 1 for y and bit 2 for z.
struct Atom {
  Point place;
  uint8_t heading;
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A crystal of 48 atoms that is heated until it melts and boils away,
 *        and cooled until it is a crystal again.
 *
 * The crystal is still for 1.2 s and trembles more and more for 2 s. Then its
 * atoms leave it one by one from the top and drift about in the two lowest
 * layers, and later fly through the cube as a gas, each on a way of its own.
 * Cooled, they fall back, and take their places again from the floor up: 19.2 s
 * in all. It is dark until the first step. Its chance is from the generator
 * that SeedEffects() seeds. An animation for a Player, a step each 50 ms. 196
 * bytes of RAM.
 */
class MeltingCrystal {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 50 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit MeltingCrystal(
      uint16_t milliseconds_per_step =
          internal::MeltingCrystalSettings::kMillisecondsPerStep);

  /*! \brief Moves each atom on, as warm as it is. */
  void Step();

  /*!
   * \brief Draws the effect on `frame`, whose voxels it darkens first.
   *
   * Two atoms may be in the same voxel.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns false: it runs on and on. */
  static constexpr bool IsDone() { return false; }

  /*! \brief Returns the time of a step, as it was made with. */
  uint16_t GetMillisecondsPerStep() const { return milliseconds_per_step_; }

 private:
  utl::array<internal::Atom, internal::kAtoms> atoms_{};
  // The steps since the round began, 0 before the first.
  uint16_t step_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_MELTINGCRYSTAL_H_
