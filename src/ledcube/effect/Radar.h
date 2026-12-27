// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Radar, a beam that turns and lets the points it hits glow.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_RADAR_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_RADAR_H_

#include <Utl.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/limits.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of Radar: a value is changed here, and the class's block
 * and docs/effects.md with it. A static_assert checks the bound of each value
 * that has one, beside it, or in the source file where the bound needs the
 * constants of that file.
 */
struct RadarSettings {
  static constexpr uint16_t kMillisecondsPerStep{40u};
  // The part of a turn the beam moves on a step, in 256ths.
  static constexpr uint8_t kAnglePerStep{4u};
  static_assert(kAnglePerStep > 0u, "a beam that turns");
  static constexpr uint8_t kTargets{10u};
  // The part of a turn a target glows after the beam has hit it, in 256ths.
  static constexpr uint8_t kGlow{96u};
  static_assert((kGlow + kAnglePerStep) <= utl::numeric_limits<uint8_t>::Max(),
                "a target goes out before the beam comes round again");
};

// A target: its angle about the central axis, in 256ths of a turn, the diameter
// of its circle, in voxels, and its layer.
struct RadarTarget {
  uint8_t angle;
  uint8_t diameter;
  uint8_t z;
};

// Whether `target` glows with the beam at `beam`: hit there, or up to kGlow
// before.
bool IsGlowing(RadarTarget target, uint8_t beam);

// Whether `target` went out in the step that brought the beam to `beam`.
bool HasGoneOut(RadarTarget target, uint8_t beam);

// A target of chance that the beam at `beam` has yet to hit.
RadarTarget TargetAheadOf(uint8_t beam);

}  // namespace internal
/*! \endcond */

/*!
 * \brief A radar: an upright beam that turns about the central axis, and ten
 *        targets that glow for a while once it has hit them.
 *
 * The beam reaches from the axis to a circle as wide as the cube, through every
 * layer, and turns once each 2.56 s. A target is a voxel, dark until the beam
 * hits it; it glows for 0.96 s and then gives way to another at a place of
 * chance, from the generator that SeedEffects() seeds. An animation for a
 * Player. 34 bytes of RAM, 3 a target. In flash Sine() with its table of 65
 * bytes, unless the sketch has it.
 */
class Radar {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 40 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit Radar(uint16_t milliseconds_per_step =
                     internal::RadarSettings::kMillisecondsPerStep);

  /*!
   * \brief Turns the beam by a step and puts another target for each that went
   *        out; at the first step, puts all of them first.
   */
  void Step();

  /*!
   * \brief Draws the beam and the targets that glow on `frame`, which it
   *        darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns false: it runs on and on. */
  static constexpr bool IsDone() { return false; }

  /*! \brief Returns the time of a step, as it was made with. */
  uint16_t GetMillisecondsPerStep() const { return milliseconds_per_step_; }

 private:
  utl::array<internal::RadarTarget, internal::RadarSettings::kTargets>
      targets_{};
  // Whether the first step has put the targets.
  bool started_{false};
  // The angle of the beam, in 256ths of a turn.
  uint8_t beam_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_RADAR_H_
