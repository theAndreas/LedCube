// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/text/FlyingText.h"

#include <stdint.h>
#include <utl/flash_string_view.h>

#include "ledcube/Frame.h"
#include "ledcube/text/glyph.h"

namespace ledcube {
namespace {

constexpr uint8_t kBack{kLastCoordinate};
constexpr uint8_t kFront{0u};
// The steps a character holds at the front, as many as it flew and one.
constexpr uint8_t kHoldSteps{8u};

// The column a glyph `width` wide starts at, so that it lies in the middle,
// a column more to the left where it cannot lie in the middle exactly.
constexpr uint8_t FirstColumn(uint8_t width) {
  return static_cast<uint8_t>(static_cast<uint16_t>(kLedsPerSide - width) / 2u);
}

}  // namespace

FlyingText::FlyingText(utl::flash_string_view text,
                       uint16_t milliseconds_per_step)
    : text_{text}, milliseconds_per_step_{milliseconds_per_step} {
  EnterNextCharacter();
}

void FlyingText::Step() {
  // Each phase named, no default, so that the compiler reports one added
  // (T-15); phase_ is private and set to a named phase alone.
  switch (phase_) {  // GCOVR_EXCL_BR_LINE: none but a named phase
    case Phase::kFlying:
      StepFlying();
      break;
    case Phase::kHolding:
      StepHolding();
      break;
    case Phase::kDone:
      break;  // stays dark
  }
}

void FlyingText::Draw(Frame& frame) const {
  frame.ClearVoxels();
  if (phase_ != Phase::kDone) {
    uint8_t const first{FirstColumn(glyph_.width)};
    for (uint8_t index{0u}; index < glyph_.width; index++) {
      uint8_t const y{static_cast<uint8_t>(first + index)};
      internal::DrawGlyphColumn(frame, internal::ColumnAt{plane_, y},
                                glyph_.columns[index]);
    }
  }
}

bool FlyingText::IsDone() const { return phase_ == Phase::kDone; }

uint16_t FlyingText::GetMillisecondsPerStep() const {
  return milliseconds_per_step_;
}

void FlyingText::StepFlying() {
  plane_ = static_cast<uint8_t>(plane_ - 1u);
  if (plane_ == kFront) {
    EnterHolding();
  }
}

void FlyingText::StepHolding() {
  held_ = static_cast<uint8_t>(held_ + 1u);
  if (held_ == kHoldSteps) {
    EnterNextCharacter();
  }
}

void FlyingText::EnterNextCharacter() {
  if (ReadNextCharacter()) {
    EnterFlying();
  } else {
    EnterDone();
  }
}

bool FlyingText::ReadNextCharacter() {
  while (position_ < text_.size()) {
    if (internal::ReadNextGlyph(text_, &position_, &glyph_)) {
      return true;
    }
  }
  return false;
}

void FlyingText::EnterFlying() {
  phase_ = Phase::kFlying;
  plane_ = kBack;
}

void FlyingText::EnterHolding() {
  phase_ = Phase::kHolding;
  held_ = 0u;
}

void FlyingText::EnterDone() { phase_ = Phase::kDone; }

}  // namespace ledcube
