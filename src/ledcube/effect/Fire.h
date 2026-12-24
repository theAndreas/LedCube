// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Fire, embers that flicker on the bottom and sparks that rise.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_FIRE_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_FIRE_H_

#include <Utl.h>
#include <stdint.h>
#include <utl/array.h>

#include "ledcube/Frame.h"
#include "ledcube/picture/Picture.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of Fire: a value is changed here, and the class's block and
 * docs/effects.md with it. A static_assert checks the bound of each value that
 * has one, beside it, or in the source file where the bound needs the constants
 * of that file.
 */
struct FireSettings {
  static constexpr uint16_t kMillisecondsPerStep{80u};
  static constexpr uint8_t kSparks{6u};
  // A spark that is out comes in again with a chance of 1 in 4 a step.
  static constexpr uint32_t kChanceToComeIn{4u};
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief A fire: embers on the bottom layer, each lit by chance anew at each
 *        step, and six sparks that rise from them, a layer a step, and go out
 *        the sooner the higher they get.
 *
 * At each layer a spark goes out with a chance of its height in eighths, so
 * that most go out in the lower half and few reach the top; one that is out
 * comes in again above a column of chance with a chance of a quarter a step.
 * Half the embers are lit, on the average, each at a level of chance, 1 to
 * kMaxLevel, which a picture shows and a frame does not; on a picture a spark
 * also dims a level a layer as it rises, from the full level at layer 1. It
 * draws its chance from the generator that SeedEffects() seeds. An animation
 * for a Player. 52 bytes of RAM.
 */
class Fire {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 80 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit Fire(uint16_t milliseconds_per_step =
                    internal::FireSettings::kMillisecondsPerStep);

  /*!
   * \brief Lights the embers anew, lets each spark rise a layer or go out, and
   *        lets a spark that is out come in again.
   */
  void Step();

  /*!
   * \brief Draws the embers and the sparks on `frame`, which it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*!
   * \brief Draws the embers and the sparks on `picture`, which it darkens
   *        first, each at its level.
   *
   * \param[in,out] picture The picture to draw on.
   */
  void Draw(Picture& picture) const;

  /*! \brief Returns false: the fire burns on and on. */
  static constexpr bool IsDone() { return false; }

  /*! \brief Returns the time of a step, as it was made with. */
  uint16_t GetMillisecondsPerStep() const { return milliseconds_per_step_; }

 private:
  // Two embers to a byte, a level of 4 bits each.
  static constexpr uint8_t kEmbersPerByte{2u};
  static constexpr uint8_t kEmberBytesPerRow{kLedsPerSide / kEmbersPerByte};

  void LightEmbers();
  uint8_t EmberAt(uint8_t x, uint8_t y) const;

  // The level of each ember of the bottom layer, 0 for one not lit: by rows
  // along x, of each y, the ember of the even x in the low half of a byte.
  utl::array<uint8_t, kEmberBytesPerRow * kLedsPerSide> embers_{};
  // Each spark at its x, y and layer, 1 to 7; at layer 0 while it is out.
  utl::array<Voxel, internal::FireSettings::kSparks> sparks_{};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_FIRE_H_
