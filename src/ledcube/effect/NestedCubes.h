// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief NestedCubes, the edges of four cubes one in another, which light up
 *        from the inside out.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_NESTEDCUBES_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_NESTEDCUBES_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of NestedCubes: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct NestedCubesSettings {
  static constexpr uint16_t kMillisecondsPerStep{80u};
  // The steps each cube is lit.
  static constexpr uint8_t kStepsLit{4u};
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief The edges of four cubes about the center, of 2, 4, 6 and 8 voxels a
 *        side, each lit for 4 steps a step after the one inside it, as a pulse
 *        that runs outward.
 *
 * It starts as the innermost alone; at step 3 all four are lit; then they go
 * out from the inside, and it is done dark at step 7, 0.56 s. An animation
 * for a Player. 3 bytes of RAM; it draws by DrawBox().
 */
class NestedCubes {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 80 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit NestedCubes(uint16_t milliseconds_per_step =
                           internal::NestedCubesSettings::kMillisecondsPerStep);

  /*! \brief Moves the pulse on by a step; once done, it stays dark. */
  void Step();

  /*!
   * \brief Draws the cubes that are lit on `frame`, which it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns whether the outermost cube has gone out. */
  bool IsDone() const { return step_ == kLastStep; }

  /*! \brief Returns the time of a step, as it was made with. */
  uint16_t GetMillisecondsPerStep() const { return milliseconds_per_step_; }

 private:
  static constexpr uint8_t kCubes{kLedsPerSide / 2u};
  // The step at which the outermost cube goes out.
  static constexpr uint8_t kLastStep{(kCubes - 1u) +
                                     internal::NestedCubesSettings::kStepsLit};

  uint8_t step_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_NESTEDCUBES_H_
