// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/text/glyph.h"

#include <stddef.h>
#include <stdint.h>
#include <utl/bit.h>
#include <utl/flash_string_view.h>
#include <utl/status.h>
#include <utl/string_view.h>

#include "ledcube/Frame.h"
#include "ledcube/font/FontSprite5x8.h"
#include "ledcube/text/utf8.h"

namespace ledcube {
namespace internal {
namespace {

template <typename Text>
bool ReadNext(Text text, size_t* position, SpriteGlyph* glyph) {
  uint32_t const code_point{DecodeUtf8(text, position)};
  return ReadGlyph(code_point, glyph).IsOk();
}

}  // namespace

bool ReadNextGlyph(utl::flash_string_view text, size_t* position,
                   SpriteGlyph* glyph) {
  return ReadNext(text, position, glyph);
}

bool ReadNextGlyph(utl::string_view text, size_t* position,
                   SpriteGlyph* glyph) {
  return ReadNext(text, position, glyph);
}

bool ReadGlyphOfNextCharacter(utl::flash_string_view text, size_t* position,
                              SpriteGlyph* glyph) {
  bool found{false};
  while (!found && (*position < text.size())) {
    found = ReadNextGlyph(text, position, glyph);
  }
  return found;
}

void DrawGlyphColumn(Frame& frame, ColumnAt at, uint8_t pixels) {
  for (uint8_t bit{0u}; bit < kLedsPerSide; bit++) {
    uint8_t const layer{static_cast<uint8_t>(kLastCoordinate - bit)};
    bool const lit{utl::Bit<uint8_t>::ReadBit(pixels, bit)};
    frame.WriteVoxel(at.x, at.y, layer, lit);
  }
}

void DrawGlyphAcrossX(Frame& frame, uint8_t x, SpriteGlyph const& glyph) {
  uint8_t const first{FirstColumnInTheMiddle(glyph.width)};
  for (uint8_t index{0u}; index < glyph.width; index++) {
    uint8_t const y{static_cast<uint8_t>(first + index)};
    DrawGlyphColumn(frame, ColumnAt{x, y}, glyph.columns[index]);
  }
}

}  // namespace internal
}  // namespace ledcube
