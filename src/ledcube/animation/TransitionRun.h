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
// by a time. It keeps no picture of its own: the frame it is given holds the
// picture before wherever it has not taken over yet, as the cube's next frame
// starts as a copy of the one shown, so that it takes over only what is new
// since the last Apply(). 13 bytes of RAM on the AVR.
class TransitionRun {
 public:
  // Starts at `now` `transition`, for `tenths` of a second; a cut, one of no
  // time and a value no enumerator names do not run.
  void Start(uint32_t now, Transition transition, uint8_t tenths);

  // Whether it runs, from Start() until Apply() took over the last voxel.
  bool IsRunning() const { return transition_ != Transition::kCut; }

  // Takes over into `frame`, from `picture`, the voxels it reaches by `now`
  // and has not taken over before, and ends once it took over every one.
  // Pre: IsRunning().
  void Apply(Frame& frame, Frame const& picture, uint32_t now);

 private:
  // The order of the dissolve, the LFSR's from 1, as the tests fix it.
  static constexpr uint16_t kFirstVoxel{1u};

  // The units it takes over by `now`, voxels or planes, up to their number.
  uint16_t ReachedBy(uint32_t now) const;
  uint16_t Units() const;
  void TakeOver(Frame& frame, Frame const& picture, uint16_t unit);
  void TakeOverVoxel(Frame& frame, Frame const& picture);
  void TakeOverPlane(Frame& frame, Frame const& picture, uint8_t plane) const;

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
