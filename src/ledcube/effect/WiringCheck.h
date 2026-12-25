// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief WiringCheck, each part of the cube lit in turn, to find a broken joint
 *        or a wrong wire.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_WIRINGCHECK_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_WIRINGCHECK_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of WiringCheck: a value is changed here, and the class's
 * block and docs/wiring.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct WiringCheckSettings {
  static constexpr uint16_t kMillisecondsPerStep{100u};
  // The steps each of them is lit for before the next.
  static constexpr uint8_t kStepsPerPlane{5u};
  static constexpr uint8_t kStepsPerColumn{2u};
  static constexpr uint8_t kStepsPerVoxel{1u};
  static constexpr uint8_t kStepsPerAxisVoxel{5u};

  static_assert((kStepsPerPlane > 0u) && (kStepsPerColumn > 0u) &&
                    (kStepsPerVoxel > 0u) && (kStepsPerAxisVoxel > 0u),
                "WiringCheckSettings: each is lit for a step at least");
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief Each part of the cube lit in turn, for a look at a cube just built:
 *        what stays dark, or lights where it should not, names the joint or the
 *        wire to look at.
 *
 * It lights each plane across x, then across y, then across z, the layers, for
 * 0.5 s each; then each column along z for 0.2 s, and each voxel alone for
 * 0.1 s, both along x first, then along y, the voxels then along z. At the
 * end the x axis grows out of the voxel at 0, 0, 0, a voxel more each 0.5 s, so
 * that it shows which corner is the origin and which way x runs. It is done
 * after 800 steps, 80 s, and the x axis stays lit. An animation for a Player.
 * 6 bytes of RAM.
 */
class WiringCheck {
 public:
  /*!
   * \brief Makes the check, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 100 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit WiringCheck(uint16_t milliseconds_per_step =
                           internal::WiringCheckSettings::kMillisecondsPerStep);

  /*!
   * \brief Holds what is lit a step longer, or goes on to what comes next.
   */
  void Step();

  /*!
   * \brief Draws what is lit now on `frame`, whose voxels it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns whether the whole x axis has been lit for its time. */
  bool IsDone() const { return phase_ == Phase::kDone; }

  /*! \brief Returns the time of a step, as it was made with. */
  uint16_t GetMillisecondsPerStep() const { return milliseconds_per_step_; }

 private:
  enum class Phase : uint8_t {
    kPlanes,   // The planes across x, y and z
    kColumns,  // The columns along z
    kVoxels,   // Each voxel alone
    kXAxis,    // The x axis grows out of the origin
    kDone,     // The x axis stays lit
  };

  // What a phase goes through: how many, and the steps each is lit for.
  struct Run {
    uint16_t count;
    uint8_t steps_each;
  };

  // Makes a step of `run`, and enters `next` where that was its last.
  void StepThrough(Run run, Phase next);
  void Enter(Phase phase);

  // Which of its run the phase is at, from 0.
  uint16_t position_{0u};
  uint16_t milliseconds_per_step_;
  // The steps it has been lit for.
  uint8_t held_{0u};
  Phase phase_{Phase::kPlanes};
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_WIRINGCHECK_H_
