// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/text/TextOnTrackTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_TEXT_TEXTONTRACKFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_TEXT_TEXTONTRACKFIXTURE_H_

#include <stdint.h>

#include "ledcube/text/TextOnTrack.h"
#include "ledcube/text/glyph.h"

namespace ledcube::internal {

// A track of 3 columns at x = 2, every other one along y: index 0 at y = 0,
// 1 at y = 2, 2 at y = 4.
inline ColumnAt ColumnOnTrack(uint8_t index) {
  return ColumnAt{2u, static_cast<uint8_t>(index * 2u)};
}

constexpr Track kTrack{3u, &ColumnOnTrack};

// The columns of 'A' turned over, bit z for the voxel at z.
constexpr uint8_t kAOuter{0x7Eu};
constexpr uint8_t kAInner{0x88u};

// Steps `on_track`, which runs `text`, `steps` times along kTrack.
template <typename Text>
void StepTimes(TextOnTrack& on_track, Text text, uint8_t steps) {
  for (uint8_t step{0u}; step < steps; step++) {
    on_track.Step(text, kTrack);
  }
}

}  // namespace ledcube::internal

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_TEXT_TEXTONTRACKFIXTURE_H_
