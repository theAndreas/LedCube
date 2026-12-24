// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Bubbles, small cubes that rise from the bottom and wobble aside on the
 *        way.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_BUBBLES_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_BUBBLES_H_

#include <Utl.h>
#include <stdint.h>
#include <utl/array.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * A bubble of 2 x 2 x 2 voxels: the column of its lowest corner, x + 8 * y
 * with x and y 0 to 6, and the layer of its lower half, from -9 to 7. Below
 * -1 it waits below the cube; at -1 its upper half shows in the bottom
 * layer, at 7 its lower half in the top layer.
 */
struct Bubble {
  uint8_t corner;
  int8_t layer;
};

// The way a bubble wobbles aside as it rises a layer, if at all.
enum class Wobble : uint8_t { kNone, kPlusX, kMinusX, kPlusY, kMinusY };

// A bubble anew below a corner of chance, hidden for 1 to 8 steps before its
// upper half shows; its chance from the generator SeedEffects() seeds.
Bubble NewBubble();

// A wobble of chance: none at two steps in three, else one of the four ways.
Wobble WobbleOfChance();

/*
 * `bubble` a step later: a layer higher, and a voxel aside by `wobble` where
 * it stays within the cube; anew below the cube once it has risen out of it.
 */
Bubble Risen(Bubble bubble, Wobble wobble);

// Draws the voxels of `bubble` that lie within the cube on `frame`.
void DrawBubble(Bubble bubble, Frame& frame);

/*
 * The configuration of Bubbles: a value is changed here, and the class's block
 * and docs/effects.md with it. A static_assert checks the bound of each value
 * that has one, beside it, or in the source file where the bound needs the
 * constants of that file.
 */
struct BubblesSettings {
  static constexpr uint16_t kMillisecondsPerStep{100u};
  static constexpr uint8_t kBubbles{4u};
  // The steps more a bubble waits once anew, 0 to 7, so that it shows 1 to 8
  // steps later.
  static constexpr uint32_t kWaits{8u};
  // A bubble wobbles at one step in three.
  static constexpr uint32_t kWobblesOneIn{3u};
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief Bubbles: four small cubes that rise from the bottom and wobble aside
 *        on the way, on and on.
 *
 * Each bubble is 2 x 2 x 2 voxels. It comes up through the bottom below a
 * place of chance, rises a layer each 100 ms and at one step in three
 * wobbles a voxel aside in a direction of chance, unless a wall is in the
 * way; once it has risen out at the top, it comes up anew after 1 to 8
 * steps. It draws its chance from the generator that SeedEffects() seeds. An
 * animation for a Player. 11 bytes of RAM.
 */
class Bubbles {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 100 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit Bubbles(uint16_t milliseconds_per_step =
                       internal::BubblesSettings::kMillisecondsPerStep);

  /*!
   * \brief Lets each bubble rise a layer, and wobble aside by chance; at the
   *        first step, puts each below a place of chance first, so that an
   *        effect that holds them is made when compiling (M-5).
   */
  void Step();

  /*!
   * \brief Draws the bubbles on `frame`, which it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns false: the bubbles rise on and on. */
  static constexpr bool IsDone() { return false; }

  /*! \brief Returns the time of a step, as it was made with. */
  uint16_t GetMillisecondsPerStep() const { return milliseconds_per_step_; }

 private:
  utl::array<internal::Bubble, internal::BubblesSettings::kBubbles> bubbles_{};
  // Whether the first step has put the bubbles below their places.
  bool started_{false};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_BUBBLES_H_
