// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/text/ScrollingTextTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_TEXT_SCROLLINGTEXTFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_TEXT_SCROLLINGTEXTFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>
#include <utl/array.h>

#include "Arduino.h"
#include "avr/io.h"
#include "ledcube/Frame.h"
#include "ledcube/text/ScrollingText.h"

namespace ledcube {

// The front face, x = 0, as its 8 columns from the left, y = 0 to 7, each a
// byte, bit z for the voxel at z: a glyph's column, whose bit 0 is its top
// pixel, reads turned over, 0x11 of 'A' as 0x88.
using Face = utl::array<uint8_t, kLedsPerSide>;

inline Face ReadFace(Frame const& frame) {
  Face face{};
  for (uint8_t y{0u}; y < kLedsPerSide; y++) {
    face[y] = frame.GetVoxelsZFast(0u, y);
  }
  return face;
}

// Whether every voxel behind the front face is dark.
inline bool IsDarkBehindTheFace(Frame const& frame) {
  bool dark{true};
  for (uint8_t x{1u}; x < kLedsPerSide; x++) {
    for (uint8_t y{0u}; y < kLedsPerSide; y++) {
      dark = dark && (frame.GetVoxelsZFast(x, y) == 0u);
    }
  }
  return dark;
}

// The columns of 'A' turned over, and the face without a voxel lit.
constexpr uint8_t kAOuter{0x7Eu};
constexpr uint8_t kAInner{0x88u};
constexpr Face kDark{{0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u}};
constexpr Face kAInFull{{0u, 0u, 0u, 0u, kAOuter, kAInner, kAInner, kAOuter}};

constexpr uint16_t kStep{100u};

// Steps `text` `steps` times, as a Player does once each step's time.
inline void StepTimes(ScrollingText& text, uint32_t steps) {
  for (uint32_t step{0u}; step < steps; step++) {
    text.Step();
  }
}

// Puts the mock's pins and SPI back as they were, after a test that played on
// the cube.
class ScrollingTextOnTheCubeTest : public ::testing::Test {
 protected:
  void TearDown() override {
    mock_pins = MockPins{};
    ResetMockSpi();
  }
};

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_TEXT_SCROLLINGTEXTFIXTURE_H_
