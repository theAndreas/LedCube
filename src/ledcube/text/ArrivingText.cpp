// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/text/ArrivingText.h"

#include <stdint.h>
#include <utl/flash_string_view.h>
#include <utl/string_view.h>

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
// Where on the ring the corner of the left and the back lies, y = 0 of the
// back: half the ring on from where the ring starts.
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

template <typename Text>
BasicArrivingText<Text>::BasicArrivingText(Text text,
                                           uint16_t milliseconds_per_step)
    : text_{text}, milliseconds_per_step_{milliseconds_per_step} {
  EnterNextCharacter();
}

template <typename Text>
void BasicArrivingText<Text>::Step() {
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

template <typename Text>
void BasicArrivingText<Text>::Draw(Frame& frame) const {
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

template <typename Text>
bool BasicArrivingText<Text>::IsDone() const {
  return phase_ == Phase::kDone;
}

template <typename Text>
uint16_t BasicArrivingText<Text>::GetMillisecondsPerStep() const {
  return milliseconds_per_step_;
}

template <typename Text>
void BasicArrivingText<Text>::StepRunning() {
  on_ring_ = static_cast<uint8_t>(on_ring_ + 1u);
  if (on_ring_ == InTheMiddleOfTheBack(glyph_.width)) {
    EnterFlying();
  }
}

template <typename Text>
void BasicArrivingText<Text>::StepFlying() {
  plane_ = static_cast<uint8_t>(plane_ - 1u);
  if (plane_ == kFront) {
    EnterFlashing();
  }
}

template <typename Text>
void BasicArrivingText<Text>::StepFlashing() {
  if (flashed_ == kFlashSteps) {
    EnterNextCharacter();
  } else {
    flashed_ = static_cast<uint8_t>(flashed_ + 1u);
  }
}

template <typename Text>
void BasicArrivingText<Text>::DrawRunning(Frame& frame) const {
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

template <typename Text>
void BasicArrivingText<Text>::EnterNextCharacter() {
  if (ReadNextCharacter()) {
    EnterRunning();
  } else {
    EnterDone();
  }
}

template <typename Text>
bool BasicArrivingText<Text>::ReadNextCharacter() {
  return internal::ReadGlyphOfNextCharacter(text_, &position_, &glyph_);
}

template <typename Text>
void BasicArrivingText<Text>::EnterRunning() {
  phase_ = Phase::kRunning;
  // Its last column at the corner where it comes in.
  on_ring_ = static_cast<uint8_t>((kComingIn + 1u) - glyph_.width);
}

template <typename Text>
void BasicArrivingText<Text>::EnterFlying() {
  phase_ = Phase::kFlying;
  plane_ = kBack;
}

template <typename Text>
void BasicArrivingText<Text>::EnterFlashing() {
  phase_ = Phase::kFlashing;
  flashed_ = 0u;
}

template <typename Text>
void BasicArrivingText<Text>::EnterDone() {
  phase_ = Phase::kDone;
}

// The texts a sketch gives: in flash, and in RAM.
template class BasicArrivingText<utl::flash_string_view>;
template class BasicArrivingText<utl::string_view>;

}  // namespace ledcube
