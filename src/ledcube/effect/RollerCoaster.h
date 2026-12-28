// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief RollerCoaster, a train that runs through a loop, faster downhill.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_ROLLERCOASTER_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_ROLLERCOASTER_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of RollerCoaster: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct RollerCoasterSettings {
  static constexpr uint16_t kMillisecondsPerStep{50u};
  // The cars of the train, a voxel each.
  static constexpr uint8_t kCars{6u};
  static_assert(kCars > 0u, "a train to be seen");
  // The speed on the chain and over the crest, in 16ths of a voxel a step.
  static constexpr uint8_t kChainSpeed{4u};
  static_assert(kChainSpeed > 0u, "a train that reaches the crest");
  // What a layer further down adds to the square of the speed.
  static constexpr uint8_t kGainPerLayer{55u};
  // A voxel of the track is lit at one place in so many, so that the train
  // stands out.
  static constexpr uint8_t kPlacesPerSleeper{3u};
  static_assert(kPlacesPerSleeper > 0u, "a track to be seen");
};

// The places of the track, a voxel each.
constexpr uint8_t kCoasterPlaces{42u};

// The voxel of the track at `place`, below kCoasterPlaces.
Voxel OnTheCoaster(uint8_t place);

// How far the train moves in a step with its head at `place`, in 16ths of a
// voxel: slowly up the chain, and then by how far it is below the crest.
uint8_t CoasterSpeedAt(uint8_t place);

}  // namespace internal
/*! \endcond */

/*!
 * \brief A roller coaster: a train that is drawn up a hill, races down, through
 *        a loop and over a hump, and round again.
 *
 * The chain draws the train up along the front face, slowly; from the crest on
 * its speed follows from its height alone, as that of a train without friction,
 * so that it slows down at the top of the loop. The train is six voxels long;
 * of the track every third voxel is lit. A lap takes some 3 s, a step 50 ms. An
 * animation for a Player. 4 bytes of RAM and a table of 126 bytes in flash.
 */
class RollerCoaster {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 50 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit RollerCoaster(
      uint16_t milliseconds_per_step =
          internal::RollerCoasterSettings::kMillisecondsPerStep);

  /*!
   * \brief Moves the train on, as far as its height has it.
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
  // Where the head of the train is, in 16ths of a voxel from the foot of the
  // chain.
  uint16_t head_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_ROLLERCOASTER_H_
