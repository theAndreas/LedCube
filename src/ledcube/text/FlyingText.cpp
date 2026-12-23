// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/text/FlyingText.h"

#include <stdint.h>
#include <utl/flash_string_view.h>
#include <utl/string_view.h>

#include "ledcube/Frame.h"
#include "ledcube/text/glyph.h"

namespace ledcube {
namespace {

constexpr uint8_t kBack{kLastCoordinate};
constexpr uint8_t kFront{0u};
// The steps a character holds at the front, as many as it flew and one.
constexpr uint8_t kHoldSteps{8u};

}  // namespace

template <typename Text>
BasicFlyingText<Text>::BasicFlyingText(Text text,
                                       uint16_t milliseconds_per_step)
    : text_{text}, milliseconds_per_step_{milliseconds_per_step} {
  EnterNextCharacter();
}

template <typename Text>
void BasicFlyingText<Text>::Step() {
  // Each phase named, no default, so that the compiler reports one added
  // (T-15).
  switch (phase_) {  // GCOVR_EXCL_BR_LINE: none but a named phase
    case Phase::kFlying:
      StepFlying();
      break;
    case Phase::kHolding:
      StepHolding();
      break;
    case Phase::kDone:
      break;  // Stays dark
  }
}

template <typename Text>
void BasicFlyingText<Text>::Draw(Frame& frame) const {
  frame.ClearVoxels();
  if (phase_ != Phase::kDone) {
    internal::DrawGlyphAcrossX(frame, plane_, glyph_);
  }
}

template <typename Text>
bool BasicFlyingText<Text>::IsDone() const {
  return phase_ == Phase::kDone;
}

template <typename Text>
uint16_t BasicFlyingText<Text>::GetMillisecondsPerStep() const {
  return milliseconds_per_step_;
}

template <typename Text>
void BasicFlyingText<Text>::StepFlying() {
  plane_ = static_cast<uint8_t>(plane_ - 1u);
  if (plane_ == kFront) {
    EnterHolding();
  }
}

template <typename Text>
void BasicFlyingText<Text>::StepHolding() {
  held_ = static_cast<uint8_t>(held_ + 1u);
  if (held_ == kHoldSteps) {
    EnterNextCharacter();
  }
}

template <typename Text>
void BasicFlyingText<Text>::EnterNextCharacter() {
  if (ReadNextCharacter()) {
    EnterFlying();
  } else {
    EnterDone();
  }
}

template <typename Text>
bool BasicFlyingText<Text>::ReadNextCharacter() {
  return internal::ReadGlyphOfNextCharacter(text_, &position_, &glyph_);
}

template <typename Text>
void BasicFlyingText<Text>::EnterFlying() {
  phase_ = Phase::kFlying;
  plane_ = kBack;
}

template <typename Text>
void BasicFlyingText<Text>::EnterHolding() {
  phase_ = Phase::kHolding;
  held_ = 0u;
}

template <typename Text>
void BasicFlyingText<Text>::EnterDone() {
  phase_ = Phase::kDone;
}

// The texts a sketch gives: in flash, and in RAM.
template class BasicFlyingText<utl::flash_string_view>;
template class BasicFlyingText<utl::string_view>;

}  // namespace ledcube
