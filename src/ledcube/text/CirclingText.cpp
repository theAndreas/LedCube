// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/text/CirclingText.h"

#include <stdint.h>
#include <utl/flash_string_view.h>
#include <utl/string_view.h>

#include "ledcube/Frame.h"
#include "ledcube/text/ring.h"

namespace ledcube {

template <typename Text>
BasicCirclingText<Text>::BasicCirclingText(Text text,
                                           uint16_t milliseconds_per_column)
    : text_{text},
      on_track_{text},
      milliseconds_per_column_{milliseconds_per_column} {}

template <typename Text>
void BasicCirclingText<Text>::Step() {
  // Each phase named, no default, so that the compiler reports one added
  // (T-15).
  switch (phase_) {  // GCOVR_EXCL_BR_LINE: none but a named phase
    case Phase::kRunning:
      StepRunning();
      break;
    case Phase::kDone:
      break;  // Stays dark
  }
}

template <typename Text>
void BasicCirclingText<Text>::Draw(Frame& frame) const {
  frame.ClearVoxels();
  on_track_.Draw(frame, text_, internal::kRing);
}

template <typename Text>
bool BasicCirclingText<Text>::IsDone() const {
  return phase_ == Phase::kDone;
}

template <typename Text>
uint16_t BasicCirclingText<Text>::GetMillisecondsPerStep() const {
  return milliseconds_per_column_;
}

template <typename Text>
void BasicCirclingText<Text>::StepRunning() {
  on_track_.Step(text_, internal::kRing);
  if (on_track_.HasLeft(internal::kRing)) {
    EnterDone();
  }
}

template <typename Text>
void BasicCirclingText<Text>::EnterDone() {
  phase_ = Phase::kDone;
}

// The texts a sketch gives: in flash, and in RAM.
template class BasicCirclingText<utl::flash_string_view>;
template class BasicCirclingText<utl::string_view>;

}  // namespace ledcube
