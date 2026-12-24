// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief RandomFill, voxels lit at random until the cube is full, then darkened
 *        at random until it is dark.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_RANDOMFILL_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_RANDOMFILL_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of RandomFill: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct RandomFillSettings {
  static constexpr uint16_t kMillisecondsPerStep{30u};
  // The voxels lit, and then darkened, a step.
  static constexpr uint16_t kPerStep{8u};
  static_assert((kPerStep > 0u) &&
                    (((kLedsPerSide * kLedsPerSide * kLedsPerSide) %
                      kPerStep) == 0u),
                "steps that reach every voxel and stop there");
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief Lights the voxels in an order of chance until the cube is full, then
 *        darkens them in another until it is dark.
 *
 * Each voxel exactly once each way: 64 steps to fill and 64 to darken, 3.8 s,
 * then it is done. The orders are of chance, from starts that SeedEffects()
 * seeds. It keeps no frame of its own: it draws the voxels of its order so
 * far each time, some 3.7 ms on the Uno at the most, of the 10 ms of a frame.
 * An animation for a Player. 9 bytes of RAM.
 */
class RandomFill {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 30 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit RandomFill(uint16_t milliseconds_per_step =
                          internal::RandomFillSettings::kMillisecondsPerStep);

  /*!
   * \brief Lights or darkens 8 voxels more; once done, it stays dark. The first
   *        step draws the starts of the two orders.
   */
  void Step();

  /*!
   * \brief Draws the voxels lit so far on `frame`, all it finds replaced.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns whether it has filled the cube and darkened it again. */
  bool IsDone() const { return phase_ == Phase::kDone; }

  /*! \brief Returns the time of a step, as it was made with. */
  uint16_t GetMillisecondsPerStep() const { return milliseconds_per_step_; }

 private:
  enum class Phase : uint8_t { kFilling, kDarkening, kDone };

  void StepFilling();
  void StepDarkening();
  bool CountsAll();

  Phase phase_{Phase::kFilling};
  // The starts of the two orders; 0 until the first step draws them.
  uint16_t fill_start_{0u};
  uint16_t darken_start_{0u};
  // The voxels lit, or darkened, so far in the phase.
  uint16_t done_so_far_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_RANDOMFILL_H_
