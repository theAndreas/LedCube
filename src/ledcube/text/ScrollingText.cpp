// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/text/ScrollingText.h"

#include <stdint.h>
#include <utl/flash_string_view.h>

#include "ledcube/Frame.h"
#include "ledcube/text/TextOnTrack.h"
#include "ledcube/text/glyph.h"

namespace ledcube {
namespace {

// The front face, on which the text runs.
constexpr uint8_t kFace{0u};

// The track across the front face: the text comes in at its right edge,
// y = 7, and leaves at its left, y = 0.
internal::ColumnAt ColumnOnFace(uint8_t index) {
  return internal::ColumnAt{kFace,
                            static_cast<uint8_t>(kLastCoordinate - index)};
}

constexpr internal::Track kTrack{kLedsPerSide, &ColumnOnFace};

}  // namespace

ScrollingText::ScrollingText(utl::flash_string_view text,
                             uint16_t milliseconds_per_column)
    : text_{text},
      on_track_{text},
      milliseconds_per_column_{milliseconds_per_column} {}

void ScrollingText::Step() {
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

void ScrollingText::Draw(Frame& frame) const {
  frame.ClearVoxels();
  on_track_.Draw(frame, text_, kTrack);
}

bool ScrollingText::IsDone() const { return phase_ == Phase::kDone; }

uint16_t ScrollingText::GetMillisecondsPerStep() const {
  return milliseconds_per_column_;
}

void ScrollingText::StepRunning() {
  on_track_.Step(text_, kTrack);
  if (on_track_.HasLeft(kTrack)) {
    EnterDone();
  }
}

void ScrollingText::EnterDone() { phase_ = Phase::kDone; }

}  // namespace ledcube
