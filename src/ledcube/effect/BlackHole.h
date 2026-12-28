// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief BlackHole, a disc of matter that whirls into a black hole.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_BLACKHOLE_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_BLACKHOLE_H_

#include <Utl.h>
#include <stdint.h>
#include <utl/array.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of BlackHole: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct BlackHoleSettings {
  static constexpr uint16_t kMillisecondsPerStep{40u};
  static constexpr uint8_t kParticles{40u};
  // How fast the disc whirls: the part of a turn a particle runs a step, in
  // 256ths, is this over its distance, so that it is faster further in.
  static constexpr uint16_t kSwirl{900u};
  // The part of a turn by which the disc's lean turns a step, in 256ths.
  static constexpr uint8_t kLeanPerStep{1u};
};

/*
 * A particle: its angle about the hole, and its distance, which counts down
 * from step to step. From kRim to kHole it is the diameter of its circle in
 * 32nds of a voxel; below, the steps left of its flight in the jets; 0 before
 * the first step.
 */
struct Particle {
  uint8_t angle;
  uint8_t distance;
};

constexpr uint8_t kDistancePerVoxel{32u};
constexpr uint8_t kRim{kLastCoordinate * kDistancePerVoxel};
constexpr uint8_t kHole{3u * kDistancePerVoxel};
// The layers of a jet, each a step of the flight.
constexpr uint8_t kJetLayers{kLedsPerSide / 2u};

// `particle` a step later: further on and in, out of the hole in the jets, or
// new at the rim, at an angle of chance.
Particle Whirled(Particle particle);

}  // namespace internal
/*! \endcond */

/*!
 * \brief A black hole that draws a disc of matter in and shoots it out in two
 *        jets.
 *
 * 40 particles circle about the dark hole in the middle of the cube, the faster
 * the further in, and fall toward it ever faster, from the rim in some 3 s. One
 * that reaches the hole shoots out of it upward and downward at once, a layer a
 * step of 40 ms, and another comes in at the rim, at an angle of chance. The
 * disc leans, and its lean turns once each 10.24 s. Its chance is from the
 * generator that SeedEffects() seeds. An animation for a Player. 84 bytes of
 * RAM. In flash Sine() with its table of 65 bytes, unless the sketch has it.
 */
class BlackHole {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 40 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit BlackHole(uint16_t milliseconds_per_step =
                         internal::BlackHoleSettings::kMillisecondsPerStep);

  /*!
   * \brief Moves the particles and the lean of the disc on by a step; at the
   *        first step, puts the particles.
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
  utl::array<internal::Particle, internal::BlackHoleSettings::kParticles>
      particles_{};
  // Where the disc is highest, in 256ths of a turn.
  uint8_t lean_{0u};
  // Whether the particles are put, at the first step.
  bool has_begun_{false};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_BLACKHOLE_H_
