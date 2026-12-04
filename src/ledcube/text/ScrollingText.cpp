// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/text/ScrollingText.h"

#include <stddef.h>
#include <stdint.h>
#include <utl/bit.h>
#include <utl/flash_string_view.h>

#include "ledcube/Error.h"
#include "ledcube/Frame.h"
#include "ledcube/font/FontSprite5x8.h"
#include "ledcube/text/utf8.h"

namespace ledcube {
namespace {

// The front face, on which the text runs.
constexpr uint8_t kFace{0u};
// The dark column after each glyph.
constexpr uint8_t kSpacing{1u};

// Reads the glyph of the character at `*position` of `text` and moves past
// it; false for a character the font has no glyph for.
bool ReadNextGlyph(utl::flash_string_view text, size_t* position,
                   SpriteGlyph* glyph) {
  uint32_t const code_point{internal::DecodeUtf8(text, position)};
  return ReadGlyph(code_point, glyph) == Error::kNone;
}

uint32_t CountColumns(utl::flash_string_view text) {
  uint32_t columns{0u};
  size_t position{0u};
  while (position < text.size()) {
    SpriteGlyph glyph{};
    if (ReadNextGlyph(text, &position, &glyph)) {
      columns += static_cast<uint32_t>(glyph.width) + kSpacing;
    }
  }
  return columns;
}

// Draws the column `index` of `glyph`, whose bit 0 is its top pixel, at `y`
// of the face.
void DrawColumn(Frame& frame, uint8_t y, SpriteGlyph const& glyph,
                uint8_t index) {
  uint8_t const pixels{glyph.columns[index]};
  for (uint8_t bit{0u}; bit < kLedsPerSide; bit++) {
    bool const lit{utl::Bit<uint8_t>::ReadBit(pixels, bit)};
    frame.WriteVoxelFast(kFace, y, static_cast<uint8_t>(kLastCoordinate - bit),
                         lit);
  }
}

// Draws those columns of `glyph`, the first of which is the text's column
// `first_column`, that lie on the face, which shows the text's 8 columns
// before `window_end`.
void DrawGlyph(Frame& frame, uint32_t first_column, SpriteGlyph const& glyph,
               uint32_t window_end) {
  for (uint8_t index{0u}; index < glyph.width; index++) {
    uint32_t const text_column{first_column + index};
    bool const on_face{((text_column + kLedsPerSide) >= window_end) &&
                       (text_column < window_end)};
    if (on_face) {
      uint32_t const y{(text_column + kLedsPerSide) - window_end};
      DrawColumn(frame, static_cast<uint8_t>(y), glyph, index);
    }
  }
}

}  // namespace

ScrollingText::ScrollingText(utl::flash_string_view text,
                             uint16_t milliseconds_per_column)
    : text_{text},
      milliseconds_per_column_{milliseconds_per_column},
      columns_{CountColumns(text)} {}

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
  // The glyphs from the first that has not run out up to the face's right
  // edge.
  uint32_t column{first_column_};
  size_t position{first_position_};
  while ((position < text_.size()) && (column < step_)) {
    SpriteGlyph glyph{};
    if (ReadNextGlyph(text_, &position, &glyph)) {
      DrawGlyph(frame, column, glyph, step_);
      column += static_cast<uint32_t>(glyph.width) + kSpacing;
    }
  }
}

bool ScrollingText::IsDone() const { return phase_ == Phase::kDone; }

uint16_t ScrollingText::GetMillisecondsPerStep() const {
  return milliseconds_per_column_;
}

void ScrollingText::StepRunning() {
  step_++;
  PassWhatHasRunOut();
  bool const has_left{step_ >= (columns_ + kLedsPerSide)};
  if (has_left) {
    EnterDone();
  }
}

void ScrollingText::EnterDone() { phase_ = Phase::kDone; }

void ScrollingText::PassWhatHasRunOut() {
  bool on_face_or_ahead{false};
  while ((first_position_ < text_.size()) && !on_face_or_ahead) {
    size_t position{first_position_};
    SpriteGlyph glyph{};
    bool const has_glyph{ReadNextGlyph(text_, &position, &glyph)};
    uint32_t const width{
        has_glyph ? (static_cast<uint32_t>(glyph.width) + kSpacing) : 0u};
    // Out once its last column, its dark one, lies left of the face.
    on_face_or_ahead = ((first_column_ + width) + kLedsPerSide) > step_;
    if (!on_face_or_ahead) {
      first_position_ = position;
      first_column_ += width;
    }
  }
}

}  // namespace ledcube
