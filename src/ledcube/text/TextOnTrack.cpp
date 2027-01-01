// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/text/TextOnTrack.h"

#include <stddef.h>
#include <stdint.h>
#include <utl/flash_string_view.h>
#include <utl/string_view.h>

#include "ledcube/Frame.h"
#include "ledcube/font/FontSprite5x8.h"
#include "ledcube/text/glyph.h"

namespace ledcube {
namespace internal {
namespace {

// The dark column after each glyph.
constexpr uint8_t kSpacing{1u};

template <typename Text>
uint32_t CountColumns(Text text) {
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

}  // namespace

template <typename Text>
TextOnTrack::TextOnTrack(Text text) : columns_{CountColumns(text)} {}

template <typename Text>
void TextOnTrack::Step(Text text, Track track) {
  // Stays where it is once it has left, so that the count of its steps never
  // wraps round to the text's start.
  if (!HasLeft(track)) {
    step_++;
    PassWhatHasRunOut(text, track);
  }
}

template <typename Text>
void TextOnTrack::Draw(Frame& frame, Text text, Track track) const {
  // The glyphs from the first that has not run out up to the newest column.
  uint32_t column{first_column_};
  size_t position{first_position_};
  while ((position < text.size()) && (column < step_)) {
    SpriteGlyph glyph{};
    if (ReadNextGlyph(text, &position, &glyph)) {
      DrawGlyph(frame, track, column, glyph);
      column += static_cast<uint32_t>(glyph.width) + kSpacing;
    }
  }
}

bool TextOnTrack::HasLeft(Track track) const {
  return step_ >= (columns_ + track.length);
}

template <typename Text>
void TextOnTrack::PassWhatHasRunOut(Text text, Track track) {
  bool on_track_or_ahead{false};
  while ((first_position_ < text.size()) && !on_track_or_ahead) {
    size_t position{first_position_};
    SpriteGlyph glyph{};
    bool const has_glyph{ReadNextGlyph(text, &position, &glyph)};
    uint32_t const width{
        has_glyph ? (static_cast<uint32_t>(glyph.width) + kSpacing) : 0u};
    // Out once its last column, its dark one, lies past the end of the track.
    on_track_or_ahead = ((first_column_ + width) + track.length) > step_;
    if (!on_track_or_ahead) {
      first_position_ = position;
      first_column_ += width;
    }
  }
}

void TextOnTrack::DrawGlyph(Frame& frame, Track track, uint32_t first_column,
                            SpriteGlyph const& glyph) const {
  for (uint8_t index{0u}; index < glyph.width; index++) {
    uint32_t const text_column{first_column + index};
    bool const on_track{((text_column + track.length) >= step_) &&
                        (text_column < step_)};
    if (on_track) {
      uint32_t const track_index{(step_ - 1u) - text_column};
      ColumnAt const at{track.column_at(static_cast<uint8_t>(track_index))};
      DrawGlyphColumn(frame, at, glyph.columns[index]);
    }
  }
}

// The texts the animations run: in flash, as a sketch gives it, and in RAM,
// as one an animation writes.
template TextOnTrack::TextOnTrack(utl::flash_string_view text);
template void TextOnTrack::Step(utl::flash_string_view text, Track track);
template void TextOnTrack::Draw(Frame& frame, utl::flash_string_view text,
                                Track track) const;
template TextOnTrack::TextOnTrack(utl::string_view text);
template void TextOnTrack::Step(utl::string_view text, Track track);
template void TextOnTrack::Draw(Frame& frame, utl::string_view text,
                                Track track) const;

}  // namespace internal
}  // namespace ledcube
