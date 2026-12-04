// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/text/CirclingText.h"

#include <stdint.h>
#include <utl/flash_string_view.h>

#include "ledcube/Frame.h"
#include "ledcube/text/TextOnTrack.h"
#include "ledcube/text/glyph.h"

namespace ledcube {
namespace {

constexpr uint8_t kFront{0u};
constexpr uint8_t kBack{kLastCoordinate};
constexpr uint8_t kLeft{0u};
constexpr uint8_t kRight{kLastCoordinate};

// Where each side of the ring starts on the track. The front takes its 8
// columns; each side after it starts past the corner it shares with the
// side before, so takes 7, and the right 6, as both its corners are taken.
constexpr uint8_t kLeftStart{kLedsPerSide};
constexpr uint8_t kBackStart{kLeftStart + kLastCoordinate};
constexpr uint8_t kRightStart{kBackStart + kLastCoordinate};
constexpr uint8_t kRingLength{kRightStart + (kLastCoordinate - 1u)};

// The track round the ring, in the direction the text reads from outside:
// across the front from y = 7 to 0, the left from x = 1 to 7, the back from
// y = 1 to 7, and the right from x = 6 to 1.
internal::ColumnAt ColumnOnRing(uint8_t index) {
  internal::ColumnAt at{};
  if (index < kLeftStart) {
    at = {kFront, static_cast<uint8_t>(kLastCoordinate - index)};
  } else if (index < kBackStart) {
    at = {static_cast<uint8_t>(index - kLastCoordinate), kLeft};
  } else if (index < kRightStart) {
    at = {kBack, static_cast<uint8_t>((index + 1u) - kBackStart)};
  } else {
    at = {static_cast<uint8_t>(kRingLength - index), kRight};
  }
  return at;
}

constexpr internal::Track kTrack{kRingLength, &ColumnOnRing};

}  // namespace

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
  on_track_.Draw(frame, text_, kTrack);
}

bool CirclingText::IsDone() const { return phase_ == Phase::kDone; }

uint16_t CirclingText::GetMillisecondsPerStep() const {
  return milliseconds_per_column_;
}

void CirclingText::StepRunning() {
  on_track_.Step(text_, kTrack);
  if (on_track_.HasLeft(kTrack)) {
    EnterDone();
  }
}

void CirclingText::EnterDone() { phase_ = Phase::kDone; }

}  // namespace ledcube
