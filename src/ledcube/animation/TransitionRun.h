// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief TransitionRun, a transition of a Playlist as it runs.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_ANIMATION_TRANSITIONRUN_H_
#define LEDCUBE_SRC_LEDCUBE_ANIMATION_TRANSITIONRUN_H_

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Transition.h"
#include "ledcube/graphics/VoxelOrder.h"

namespace ledcube {
namespace internal {

// A transition as it runs: which voxels of the next picture it has taken over
// by a time. 13 bytes of RAM on the AVR, as it keeps no picture of its own.
class TransitionRun {
 public:
  // Starts at `now` `transition`, for `tenths` of a second; a cut, one of no
  // time and a value no enumerator names do not run.
  void Start(uint32_t now, Transition transition, uint8_t tenths);

  // Whether it runs, from Start() until Apply() took over the last voxel.
  bool IsRunning() const { return transition_ != Transition::kCut; }

  /*
   * Takes over into `frame`, from `picture`, the voxels it reaches by `now`
   * and has not taken over before, and ends once it took over every one.
   * Pre: IsRunning(), and `frame` holds the picture before wherever it has
   * not taken over yet, as the cube's next frame starts as a copy of the one
   * shown.
   */
  void Apply(Frame& frame, Frame const& picture, uint32_t now);

 private:
  // The order of the dissolve, the LFSR's from 1, as the tests fix it.
  static constexpr uint16_t kFirstVoxel{1u};

  // The units it takes over by `now`, up to their number, UnitsOf().
  uint16_t ReachedBy(uint32_t now) const;
  // Takes over the units from `taken_` up to the one before `reached`: of a
  // dissolve, a voxel each, and of the others, whatever UnitOf() says.
  void TakeOverVoxels(Frame& frame, Frame const& picture, uint16_t reached);
  void TakeOverUnits(Frame& frame, Frame const& picture,
                     uint16_t reached) const;
  // The same for the row along x that begins at `first`.
  void TakeOverRow(Frame& frame, Frame const& picture, Voxel first,
                   uint16_t reached) const;

  Transition transition_{Transition::kCut};
  uint16_t milliseconds_{0u};
  uint32_t started_{0u};
  // The units taken over so far.
  uint16_t taken_{0u};
  VoxelOrder order_{kFirstVoxel};
};

}  // namespace internal
}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_ANIMATION_TRANSITIONRUN_H_
