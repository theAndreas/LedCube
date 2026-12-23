// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/text/TurningCharacters.h"

#include <stdint.h>
#include <utl/flash_string_view.h>
#include <utl/string_view.h>

#include "ledcube/Frame.h"
#include "ledcube/font/FontSprite5x8.h"
#include "ledcube/text/glyph.h"
#include "ledcube/text/ring.h"

namespace ledcube {
namespace {

// The steps a pair holds where it stands, as long as FlyingText holds.
constexpr uint8_t kHoldSteps{8u};
// The columns of a quarter turn: each side's columns but the corner it shares
// with the next.
constexpr uint8_t kColumnsPerQuarter{kLastCoordinate};
// Where the back starts on the ring, half of it from the front.
constexpr uint8_t kHalfRing{internal::kRingLength / 2u};
static_assert((4u * kColumnsPerQuarter) == internal::kRingLength,
              "four quarters take a pair round the ring");

/*
 * Draws `glyph` on the ring of `frame` where it stands `offset` columns along
 * the ring from the middle of the front, reading from outside. On the front
 * the ring runs from y = 7 to 0, so a glyph's first column, its leftmost, lies
 * at the highest index.
 */
void DrawOnRing(Frame& frame, SpriteGlyph const& glyph, uint8_t offset) {
  uint8_t const first{internal::FirstColumnInTheMiddle(glyph.width)};
  uint8_t const start{static_cast<uint8_t>((offset + kLastCoordinate) - first)};
  for (uint8_t index{0u}; index < glyph.width; index++) {
    uint8_t const on_ring{
        static_cast<uint8_t>((start - index) % internal::kRingLength)};
    internal::DrawGlyphColumn(frame, internal::ColumnOnRing(on_ring),
                              glyph.columns[index]);
  }
}

}  // namespace

template <typename Text>
BasicTurningCharacters<Text>::BasicTurningCharacters(
    Text text, uint16_t milliseconds_per_step)
    : text_{text}, milliseconds_per_step_{milliseconds_per_step} {
  EnterNextPair();
}

template <typename Text>
void BasicTurningCharacters<Text>::Step() {
  // Each phase named, no default, so that the compiler reports one added
  // (T-15).
  switch (phase_) {  // GCOVR_EXCL_BR_LINE: none but a named phase
    case Phase::kHolding:
      StepHolding();
      break;
    case Phase::kTurning:
      StepTurning();
      break;
    case Phase::kDone:
      break;  // Stays dark
  }
}

template <typename Text>
void BasicTurningCharacters<Text>::Draw(Frame& frame) const {
  frame.ClearVoxels();
  if (phase_ != Phase::kDone) {
    DrawOnRing(frame, first_, turned_);
    DrawOnRing(frame, second_, static_cast<uint8_t>(turned_ + kHalfRing));
  }
}

template <typename Text>
bool BasicTurningCharacters<Text>::IsDone() const {
  return phase_ == Phase::kDone;
}

template <typename Text>
uint16_t BasicTurningCharacters<Text>::GetMillisecondsPerStep() const {
  return milliseconds_per_step_;
}

template <typename Text>
void BasicTurningCharacters<Text>::StepHolding() {
  held_ = static_cast<uint8_t>(held_ + 1u);
  if (held_ == kHoldSteps) {
    EnterTurning();
  }
}

template <typename Text>
void BasicTurningCharacters<Text>::StepTurning() {
  turned_ = static_cast<uint8_t>(turned_ + 1u);
  bool const round{turned_ == internal::kRingLength};
  bool const quarter{(turned_ % kColumnsPerQuarter) == 0u};
  if (round) {
    EnterNextPair();
  } else if (quarter) {
    EnterHolding();
  } else {
    // It turns on within the quarter.
  }
}

template <typename Text>
void BasicTurningCharacters<Text>::EnterNextPair() {
  if (ReadNextCharacter(&first_)) {
    if (!ReadNextCharacter(&second_)) {
      second_ = SpriteGlyph{};
    }
    turned_ = 0u;
    EnterHolding();
  } else {
    EnterDone();
  }
}

template <typename Text>
bool BasicTurningCharacters<Text>::ReadNextCharacter(SpriteGlyph* glyph) {
  return internal::ReadGlyphOfNextCharacter(text_, &position_, glyph);
}

template <typename Text>
void BasicTurningCharacters<Text>::EnterHolding() {
  phase_ = Phase::kHolding;
  held_ = 0u;
}

template <typename Text>
void BasicTurningCharacters<Text>::EnterTurning() {
  phase_ = Phase::kTurning;
  StepTurning();
}

template <typename Text>
void BasicTurningCharacters<Text>::EnterDone() {
  phase_ = Phase::kDone;
}

// The texts a sketch gives: in flash, and in RAM.
template class BasicTurningCharacters<utl::flash_string_view>;
template class BasicTurningCharacters<utl::string_view>;

}  // namespace ledcube
