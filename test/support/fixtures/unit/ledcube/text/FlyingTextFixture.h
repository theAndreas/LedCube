// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/text/FlyingTextTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_TEXT_FLYINGTEXTFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_TEXT_FLYINGTEXTFIXTURE_H_

#include <stdint.h>
#include <utl/array.h>

#include "ledcube/Frame.h"
#include "ledcube/text/FlyingText.h"

namespace ledcube {

/*
 * A plane across x, as its 8 columns from the left, y = 0 to 7, each a byte,
 * bit z for the voxel at z: a glyph's column, whose bit 0 is its top pixel,
 * reads turned over, 0x11 of 'A' as 0x88.
 */
using PlaneColumns = utl::array<uint8_t, kLedsPerSide>;

inline PlaneColumns ReadPlane(Frame const& frame, uint8_t x) {
  PlaneColumns plane{};
  for (uint8_t y{0u}; y < kLedsPerSide; y++) {
    plane[y] = frame.GetVoxelsZ(x, y);
  }
  return plane;
}

// Whether every voxel but those of the plane at `lit_x` is dark.
inline bool IsDarkBesides(Frame const& frame, uint8_t lit_x) {
  bool dark{true};
  for (uint8_t x{0u}; x < kLedsPerSide; x++) {
    for (uint8_t y{0u}; y < kLedsPerSide; y++) {
      bool const counted{x != lit_x};
      dark = dark && (!counted || (frame.GetVoxelsZ(x, y) == 0u));
    }
  }
  return dark;
}

// 'A', 4 columns wide, in the middle of a plane, at y = 2 to 5.
constexpr PlaneColumns kA{{0u, 0u, 0x7Eu, 0x88u, 0x88u, 0x7Eu, 0u, 0u}};
// The degree sign, 3 columns wide, at y = 2 to 4.
constexpr PlaneColumns kDegree{{0u, 0u, 0x40u, 0xA0u, 0x40u, 0u, 0u, 0u}};
constexpr PlaneColumns kDark{{0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u}};

constexpr uint8_t kBack{7u};
constexpr uint8_t kFront{0u};
constexpr uint16_t kStep{50u};

// Steps `text`, in flash or in RAM, `steps` times, as a Player does once
// each step's time.
template <typename Text>
void StepTimes(BasicFlyingText<Text>& text, uint8_t steps) {
  for (uint8_t step{0u}; step < steps; step++) {
    text.Step();
  }
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_TEXT_FLYINGTEXTFIXTURE_H_
