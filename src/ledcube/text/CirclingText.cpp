// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/text/CirclingText.h"

#include <stdint.h>
#include <utl/flash_string_view.h>

#include "ledcube/Frame.h"
#include "ledcube/text/ring.h"

namespace ledcube {

CirclingText::CirclingText(utl::flash_string_view text,
                           uint16_t milliseconds_per_column)
    : text_{text},
      on_track_{text},
      milliseconds_per_column_{milliseconds_per_column} {}

void CirclingText::Step() {
  // Each phase named, no default, so that the compiler reports one added
  // (T-15); phase_ is private and set to a named phase alone.
  switch (phase_) {  // GCOVR_EXCL_BR_LINE: none but a named phase
    case Phase::kRunning:
      StepRunning();
      break;
    case Phase::kDone:
      break;  // stays dark
  }
}

void CirclingText::Draw(Frame& frame) const {
  frame.ClearVoxels();
  on_track_.Draw(frame, text_, internal::kRing);
}

bool CirclingText::IsDone() const { return phase_ == Phase::kDone; }

uint16_t CirclingText::GetMillisecondsPerStep() const {
  return milliseconds_per_column_;
}

void CirclingText::StepRunning() {
  on_track_.Step(text_, internal::kRing);
  if (on_track_.HasLeft(internal::kRing)) {
    EnterDone();
  }
}

void CirclingText::EnterDone() { phase_ = Phase::kDone; }

}  // namespace ledcube
