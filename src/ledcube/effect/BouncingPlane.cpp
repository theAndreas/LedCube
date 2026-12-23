// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/BouncingPlane.h"

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

BouncingPlane::BouncingPlane(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void BouncingPlane::Step() {
  switch (phase_) {  // GCOVR_EXCL_BR_LINE: phase_ holds a named phase
    case Phase::kBouncing:
      StepBouncing();
      break;
    case Phase::kTurning:
      StepTurning();
      break;
    case Phase::kDone:
      break;  // Stays at its end
  }
}

void BouncingPlane::Draw(Frame& frame) const {
  frame.ClearVoxels();
  // Cannot fail: a named axis, and a position from 0 to 7.
  frame.SetPlane(Plane{axis_, bounce_.position()});
}

// Back at 0, the plane is drawn there once more before it turns, or is done
// along y, the last axis.
void BouncingPlane::StepBouncing() {
  bool const back{bounce_.Step()};
  if (back) {
    phase_ = (axis_ == Axis::kY) ? Phase::kDone : Phase::kTurning;
  }
}

void BouncingPlane::StepTurning() {
  axis_ = (axis_ == Axis::kZ) ? Axis::kX : Axis::kY;
  phase_ = Phase::kBouncing;
}

}  // namespace ledcube
