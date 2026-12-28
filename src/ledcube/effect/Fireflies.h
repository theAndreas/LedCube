// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Fireflies, fireflies that come to flash all at once.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_FIREFLIES_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_FIREFLIES_H_

#include <Utl.h>
#include <stdint.h>
#include <utl/array.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of Fireflies: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct FirefliesSettings {
  static constexpr uint16_t kMillisecondsPerStep{40u};
  static constexpr uint8_t kCount{24u};
  static_assert(kCount > 0u, "a firefly to be seen");
  // The steps from a flash of a firefly to its next, seen by none, and those a
  // flash is lit.
  static constexpr uint8_t kStepsPerFlash{48u};
  static constexpr uint8_t kLitSteps{4u};
  static_assert(kLitSteps < kStepsPerFlash, "a flash that ends");
  // A flash seen brings a firefly on by one part of its phase in so many, by
  // chance from the least on: the more, the longer until all flash at once.
  static constexpr uint8_t kLeastPartsToFollow{16u};
  static constexpr uint8_t kMorePartsToFollow{32u};
  static_assert(kLeastPartsToFollow > 0u, "a part to follow by");
  static_assert(kMorePartsToFollow > 0u, "a part drawn by chance");
  // The flashes all at once before they lose the beat.
  static constexpr uint8_t kFlashesTogether{5u};
  static_assert(kFlashesTogether > 0u, "a flash all at once");
};

// A firefly: where it is, and how far it is in its time, from 0, its flash, to
// kFlashPhase, its next one.
struct Firefly {
  Voxel place;
  uint8_t phase;
};

// How far the phase moves on in a step, so that a flash seen can move it on by
// less than a step.
constexpr uint8_t kPhasePerStep{5u};
constexpr uint8_t kFlashPhase{FirefliesSettings::kStepsPerFlash *
                              kPhasePerStep};

// The phase of a firefly at `phase` that sees `flashes` at once, each of which
// brings it on by one of `parts`: kFlashPhase at most. Pre: `parts` is not 0.
uint8_t Followed(uint8_t phase, uint8_t flashes, uint8_t parts);

}  // namespace internal
/*! \endcond */

/*!
 * \brief 24 fireflies that flash each in its own time at first, and in the end
 *        all at once.
 *
 * Each flashes once in 1.9 s for 0.2 s, at places a voxel apart. The ones that
 * see others flash hurry on a little, the more, the nearer they are to their
 * own flash; so more and more flash together, until all do, mostly after some
 * 7 to 14 s. After five flashes all at once they lose the beat, and it starts
 * over. A step each 40 ms. Their chance is from the generator that
 * SeedEffects() seeds. An animation for a Player. 100 bytes of RAM, 4 a
 * firefly.
 */
class Fireflies {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 40 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit Fireflies(uint16_t milliseconds_per_step =
                         internal::FirefliesSettings::kMillisecondsPerStep);

  /*!
   * \brief Moves each firefly on by a step in its time; the first step gives
   *        each a place and a time of chance.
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
  using Swarm =
      utl::array<internal::Firefly, internal::FirefliesSettings::kCount>;

  void Settle();
  // Gives each firefly a time of chance, at which it is dark.
  void LoseTheBeat();
  bool IsTaken(Voxel place) const;
  // Lets `firefly` flash, a voxel from where it flashed last.
  void Flash(internal::Firefly& firefly);

  Swarm fireflies_{};
  bool settled_{false};
  // The flashes all at once so far.
  uint8_t together_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_FIREFLIES_H_
