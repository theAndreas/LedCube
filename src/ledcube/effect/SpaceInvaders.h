// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief SpaceInvaders, invaders that sink toward a cannon which shoots them.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_SPACEINVADERS_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_SPACEINVADERS_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of SpaceInvaders: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct SpaceInvadersSettings {
  static constexpr uint16_t kMillisecondsPerStep{50u};
  // The steps the invaders stand between two moves.
  static constexpr uint8_t kStepsPerMove{6u};
  static_assert(kStepsPerMove > 0u, "invaders that move, so that it ends");
  // The steps the cannon loads before it takes aim.
  static constexpr uint8_t kStepsToLoad{6u};
  static_assert(kStepsToLoad > 0u, "a cannon that takes aim once it is loaded");
  // The flashes at the end, and the steps of each half of one.
  static constexpr uint8_t kFlashes{3u};
  static constexpr uint8_t kStepsPerFlashHalf{3u};
  static_assert(kStepsPerFlashHalf > 0u, "a flash to be seen");
  static_assert((2u * kFlashes * kStepsPerFlashHalf) <= UINT8_MAX,
                "the steps of the flashes counted in a byte");
};

// Two layers of two by two invaders.
constexpr uint8_t kInvaders{8u};

/*
 * The invaders: which are alive, a bit each, the lower layer first; how far
 * they are to the right, 0 to 3, and which way they go; and the layers they
 * have sunk.
 */
struct Invaders {
  uint8_t alive;
  uint8_t offset;
  bool to_the_right;
  uint8_t sunk;
};

// Whether the invader `index` of `invaders` is alive.
bool IsAlive(Invaders const& invaders, uint8_t index);

// The voxel of the invader `index` nearest x 0 and y 0, of its 2 x 2. Pre: it
// is alive.
Voxel CornerOf(Invaders const& invaders, uint8_t index);

// The invader alive that covers `voxel`, or kInvaders where none does.
uint8_t InvaderAt(Invaders const& invaders, Voxel voxel);

// Moves `invaders` a voxel sideways, or, at the wall, a layer down and turns
// them round.
void MoveOn(Invaders& invaders);

// Whether one alive has come down to the layer above the cannon.
bool HaveLanded(Invaders const& invaders);

}  // namespace internal
/*! \endcond */

/*!
 * \brief Space Invaders that plays itself: eight invaders sink toward a cannon,
 *        which shoots them one after another.
 *
 * The invaders, 2 x 2 voxels each in two layers of four, move to the right and
 * back as one, a voxel each 0.3 s, and sink by a layer at each wall.
 * The cannon on the ground moves under one of chance and shoots, and now and
 * then misses. Once all are shot, the cannon flashes three times; once one has
 * come down to the cannon, all that is left does. Then it is done, by chance
 * after some 4 to 7 s, a step each 50 ms. It draws its chance from the
 * generator that SeedEffects() seeds. An animation for a Player. 19 bytes of
 * RAM.
 */
class SpaceInvaders {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 50 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit SpaceInvaders(
      uint16_t milliseconds_per_step =
          internal::SpaceInvadersSettings::kMillisecondsPerStep);

  /*!
   * \brief Moves the invaders, the shot and the cannon on, or flashes at the
   *        end.
   */
  void Step();

  /*!
   * \brief Draws the invaders, the cannon and its shot on `frame`, whose voxels
   *        it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*!
   * \brief Returns whether the invaders are shot or have landed, and the
   *        flashes are over.
   */
  bool IsDone() const;

  /*! \brief Returns the time of a step, as it was made with. */
  uint16_t GetMillisecondsPerStep() const { return milliseconds_per_step_; }

 private:
  void Shoot();
  void MoveShot();
  void MoveCannon();
  void TakeAim();

  internal::Invaders invaders_{UINT8_MAX, 0u, true, 0u};
  // The steps since the invaders moved.
  uint8_t stood_{0u};
  // The foot of the cannon, under its barrel.
  Voxel cannon_{kLedsPerSide / 2u, kLedsPerSide / 2u, 0u};
  // The steps until it is loaded.
  uint8_t loading_{internal::SpaceInvadersSettings::kStepsToLoad};
  // The invader it aims at, and the voxel of it, from its corner.
  uint8_t target_{0u};
  uint8_t aim_x_{0u};
  uint8_t aim_y_{0u};
  // The shot; above the cube while none flies.
  Voxel shot_{0u, 0u, kLedsPerSide};
  // The steps of the flashes still to come, once it is over.
  uint8_t flash_{0u};
  bool over_{false};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_SPACEINVADERS_H_
