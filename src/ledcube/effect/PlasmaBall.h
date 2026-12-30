// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief PlasmaBall, a ball with bolts that crackle from its middle to its
 *        hull.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_PLASMABALL_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_PLASMABALL_H_

#include <Utl.h>
#include <stdint.h>
#include <utl/array.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of PlasmaBall: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct PlasmaBallSettings {
  static constexpr uint16_t kMillisecondsPerStep{60u};
  static constexpr uint8_t kBolts{4u};
  static_assert(kBolts > 0u, "a bolt at least");
  // The farthest a bolt wanders about the axis in a step, in 256ths of a turn.
  static constexpr uint8_t kFarthestTurn{12u};
  static_assert(((2u * kFarthestTurn) + 1u) <= UINT8_MAX,
                "a turn either way within a byte");
  // One in as many steps it climbs or sinks by a layer, and one in as many it
  // goes out and strikes elsewhere.
  static constexpr uint8_t kClimbsOneIn{4u};
  static constexpr uint8_t kStrikesOneIn{40u};
  static_assert((kClimbsOneIn > 0u) && (kStrikesOneIn > 0u),
                "a chance of one in 1 at least");
  // How far its glow on the hull reaches to each side, in 256ths of a turn.
  static constexpr uint8_t kGlow{16u};
};

// A bolt: where it meets the hull, by the angle about the axis, in 256ths of a
// turn, and the layer; and where it bends on its way there.
struct Bolt {
  uint8_t angle;
  uint8_t z;
  Voxel bend;
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A plasma ball: four bolts crackle from its core to its hull and wander
 *        along it.
 *
 * Each bolt bends anew at every step, and glows where it meets the hull, which
 * is not drawn itself. Now and then one goes out and strikes elsewhere, after
 * 2.4 s in the mean. The core alone is lit until the first step. Its chance is
 * from the generator that SeedEffects() seeds. An animation for a Player, a
 * step each 60 ms. 23 bytes of RAM and a byte of padding on a processor of 32
 * bits.
 */
class PlasmaBall {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 60 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit PlasmaBall(uint16_t milliseconds_per_step =
                          internal::PlasmaBallSettings::kMillisecondsPerStep);

  /*! \brief Lets each bolt wander on, or strike elsewhere. */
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
  utl::array<internal::Bolt, internal::PlasmaBallSettings::kBolts> bolts_{};
  // Whether the bolts have struck, which they do at the first step.
  bool has_struck_{false};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_PLASMABALL_H_
