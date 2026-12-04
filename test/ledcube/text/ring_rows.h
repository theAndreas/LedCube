// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// Reads the side faces of a frame as rows of columns, for the tests of the
// texts that circle the cube.

#ifndef LEDCUBE_TEST_LEDCUBE_TEXT_RING_ROWS_H_
#define LEDCUBE_TEST_LEDCUBE_TEXT_RING_ROWS_H_

#include <stdint.h>
#include <utl/array.h>

#include "ledcube/Frame.h"

namespace ledcube {

// A row of 8 columns, each a byte, bit z for the voxel at z: a glyph's
// column, whose bit 0 is its top pixel, reads turned over, 0x11 of 'A' as
// 0x88.
using Row = utl::array<uint8_t, kLedsPerSide>;

// The columns at `x` along y, from y = 0: the front at x = 0, the back at 7.
inline Row ReadAlongY(Frame const& frame, uint8_t x) {
  Row row{};
  for (uint8_t y{0u}; y < kLedsPerSide; y++) {
    row[y] = frame.GetVoxelsZFast(x, y);
  }
  return row;
}

// The columns at `y` along x, from x = 0: the left side at y = 0, the right
// at 7.
inline Row ReadAlongX(Frame const& frame, uint8_t y) {
  Row row{};
  for (uint8_t x{0u}; x < kLedsPerSide; x++) {
    row[x] = frame.GetVoxelsZFast(x, y);
  }
  return row;
}

// Whether every voxel inside the ring of the side faces is dark.
inline bool IsDarkInside(Frame const& frame) {
  bool dark{true};
  for (uint8_t x{1u}; x < kLastCoordinate; x++) {
    for (uint8_t y{1u}; y < kLastCoordinate; y++) {
      dark = dark && (frame.GetVoxelsZFast(x, y) == 0u);
    }
  }
  return dark;
}

// Whether every voxel of the cube is dark.
inline bool IsDark(Frame const& frame) {
  bool dark{true};
  for (uint8_t x{0u}; x < kLedsPerSide; x++) {
    for (uint8_t y{0u}; y < kLedsPerSide; y++) {
      dark = dark && (frame.GetVoxelsZFast(x, y) == 0u);
    }
  }
  return dark;
}

constexpr uint8_t kFront{0u};
constexpr uint8_t kBack{7u};
constexpr uint8_t kLeft{0u};
constexpr uint8_t kRight{7u};

}  // namespace ledcube

#endif  // LEDCUBE_TEST_LEDCUBE_TEXT_RING_ROWS_H_
