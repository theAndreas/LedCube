// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/text/ArrivingText.h"

#include <stdint.h>
#include <utl/flash_string_view.h>

#include "ledcube/Frame.h"
#include "ledcube/text/glyph.h"
#include "ledcube/text/ring.h"

namespace ledcube {
namespace {

constexpr uint8_t kBack{kLastCoordinate};
constexpr uint8_t kFront{0u};
// Where on the ring a character comes in: the corner of the front and the
// left, whose column the front's 8 end with.
constexpr uint8_t kComingIn{kLastCoordinate};
// Where on the ring the back starts, at its corner with the left: y = 0 of
// the back, half the ring from the right of the front.
constexpr uint8_t kBackOnRing{internal::kRingLength / 2u};
// The flashes at the front, each a step dark and a step lit.
constexpr uint8_t kFlashes{3u};
constexpr uint8_t kFlashSteps{2u * kFlashes};

/*
 * Where on the ring the first column of a glyph `width` wide lies once it
 * stands in the middle of the back, read from the front as FlyingText shows
 * it there, its first column at the left.
 */
constexpr uint8_t InTheMiddleOfTheBack(uint8_t width) {
  return static_cast<uint8_t>(kBackOnRing +
                              internal::FirstColumnInTheMiddle(width));
}

}  // namespace

ArrivingText::ArrivingText(utl::flash_string_view text,
                           uint16_t milliseconds_per_step)
    : text_{text}, milliseconds_per_step_{milliseconds_per_step} {
  EnterNextCharacter();
}

void ArrivingText::Step() {
  // Each phase named, no default, so that the compiler reports one added
  // (T-15).
  switch (phase_) {  // GCOVR_EXCL_BR_LINE: none but a named phase
    case Phase::kRunning:
      StepRunning();
      break;
    case Phase::kFlying:
      StepFlying();
      break;
    case Phase::kFlashing:
      StepFlashing();
      break;
    case Phase::kDone:
      break;  // Stays dark
  }
}

void ArrivingText::Draw(Frame& frame) const {
  frame.ClearVoxels();
  // Each phase named, no default, so that the compiler reports one added
  // (T-15).
  switch (phase_) {  // GCOVR_EXCL_BR_LINE: none but a named phase
    case Phase::kRunning:
      DrawRunning(frame);
      break;
    case Phase::kFlying:
      internal::DrawGlyphAcrossX(frame, plane_, glyph_);
      break;
    case Phase::kFlashing:
      if ((flashed_ % 2u) == 0u) {
        internal::DrawGlyphAcrossX(frame, kFront, glyph_);
      }
      break;
    case Phase::kDone:
      break;  // Stays dark
  }
}

bool ArrivingText::IsDone() const { return phase_ == Phase::kDone; }

uint16_t ArrivingText::GetMillisecondsPerStep() const {
  return milliseconds_per_step_;
}

void ArrivingText::StepRunning() {
  on_ring_ = static_cast<uint8_t>(on_ring_ + 1u);
  if (on_ring_ == InTheMiddleOfTheBack(glyph_.width)) {
    EnterFlying();
  }
}

void ArrivingText::StepFlying() {
  plane_ = static_cast<uint8_t>(plane_ - 1u);
  if (plane_ == kFront) {
    EnterFlashing();
  }
}

void ArrivingText::StepFlashing() {
  if (flashed_ == kFlashSteps) {
    EnterNextCharacter();
  } else {
    flashed_ = static_cast<uint8_t>(flashed_ + 1u);
  }
}

void ArrivingText::DrawRunning(Frame& frame) const {
  // The glyph reads from the front once on the back, so its columns follow
  // the ring's order, its last ahead.
  for (uint8_t index{0u}; index < glyph_.width; index++) {
    uint8_t const at{static_cast<uint8_t>(on_ring_ + index)};
    if (at >= kComingIn) {
      internal::DrawGlyphColumn(frame, internal::ColumnOnRing(at),
                                glyph_.columns[index]);
    }
  }
}

void ArrivingText::EnterNextCharacter() {
  if (ReadNextCharacter()) {
    EnterRunning();
  } else {
    EnterDone();
  }
}

bool ArrivingText::ReadNextCharacter() {
  return internal::ReadGlyphOfNextCharacter(text_, &position_, &glyph_);
}

void ArrivingText::EnterRunning() {
  phase_ = Phase::kRunning;
  // Its last column at the corner where it comes in.
  on_ring_ = static_cast<uint8_t>((kComingIn + 1u) - glyph_.width);
}

void ArrivingText::EnterFlying() {
  phase_ = Phase::kFlying;
  plane_ = kBack;
}

void ArrivingText::EnterFlashing() {
  phase_ = Phase::kFlashing;
  flashed_ = 0u;
}

void ArrivingText::EnterDone() { phase_ = Phase::kDone; }

}  // namespace ledcube
