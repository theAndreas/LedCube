// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/text/ArrivingTextTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_TEXT_ARRIVINGTEXTFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_TEXT_ARRIVINGTEXTFIXTURE_H_

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/text/ArrivingText.h"
#include "test/support/ring_rows.h"

namespace ledcube {

/*
 * 'L', 4 columns wide and not symmetric, in the middle of a plane across x,
 * as a Row from y = 0, read from the front: its first column at y = 2.
 */
constexpr Row kL{{0u, 0u, 0xFEu, 0x02u, 0x02u, 0x02u, 0u, 0u}};
// The last column of 'L' and of 'F', which come in first, turned over.
constexpr uint8_t kLastOfL{0x02u};
constexpr uint8_t kLastOfF{0x80u};

constexpr uint16_t kStep{60u};
// The steps 'L' runs from the corner where it comes in to the middle of the
// back: from its last column at the ring's 7 to its first at 16.
constexpr uint8_t kRunOfL{12u};
// The steps of the flight from the back to the front.
constexpr uint8_t kFlight{7u};
// The steps of three flashes, each a step dark and a step lit.
constexpr uint8_t kFlashes{6u};

// Steps `text`, in flash or in RAM, `steps` times, as a Player does once
// each step's time.
template <typename Text>
void StepTimes(BasicArrivingText<Text>& text, uint8_t steps) {
  for (uint8_t step{0u}; step < steps; step++) {
    text.Step();
  }
}

// Whether every voxel but those of the plane across x at `lit_x` is dark.
inline bool IsDarkBesides(Frame const& frame, uint8_t lit_x) {
  bool dark{true};
  for (uint8_t x{0u}; x < kLedsPerSide; x++) {
    bool const counted{x != lit_x};
    dark = dark && (!counted || (ReadAlongY(frame, x) == Row{}));
  }
  return dark;
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_TEXT_ARRIVINGTEXTFIXTURE_H_
