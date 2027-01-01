// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/text/ScrollingText.h"

#include <stdint.h>
#include <utl/flash_string_view.h>
#include <utl/string_view.h>

#include "ledcube/Frame.h"
#include "ledcube/text/TextOnTrack.h"
#include "ledcube/text/glyph.h"

namespace ledcube {
namespace {

// The front face, on which the text runs.
constexpr uint8_t kFace{0u};

internal::ColumnAt ColumnOnFace(uint8_t index) {
  return internal::ColumnAt{kFace,
                            static_cast<uint8_t>(kLastCoordinate - index)};
}

constexpr internal::Track kTrack{kLedsPerSide, &ColumnOnFace};

}  // namespace

template <typename Text>
BasicScrollingText<Text>::BasicScrollingText(Text text,
                                             uint16_t milliseconds_per_column)
    : text_{text},
      on_track_{text},
      milliseconds_per_column_{milliseconds_per_column} {}

template <typename Text>
void BasicScrollingText<Text>::Step() {
  on_track_.Step(text_, kTrack);
}

template <typename Text>
void BasicScrollingText<Text>::Draw(Frame& frame) const {
  frame.ClearVoxels();
  on_track_.Draw(frame, text_, kTrack);
}

template <typename Text>
bool BasicScrollingText<Text>::IsDone() const {
  return on_track_.HasLeft(kTrack);
}

template <typename Text>
uint16_t BasicScrollingText<Text>::GetMillisecondsPerStep() const {
  return milliseconds_per_column_;
}

// The texts a sketch gives: in flash, and in RAM.
template class BasicScrollingText<utl::flash_string_view>;
template class BasicScrollingText<utl::string_view>;

}  // namespace ledcube
