// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// Reads a frame for the tests that check how much of the cube is lit.

#ifndef LEDCUBE_TEST_SUPPORT_FRAMES_H_
#define LEDCUBE_TEST_SUPPORT_FRAMES_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

// The voxels lit in `frame`.
inline uint16_t CountLit(Frame const& frame) {
  uint16_t lit{0u};
  for (uint8_t z{0u}; z < kLedsPerSide; z++) {
    for (uint8_t y{0u}; y < kLedsPerSide; y++) {
      for (uint8_t x{0u}; x < kLedsPerSide; x++) {
        lit = static_cast<uint16_t>(lit + frame.GetVoxelFast(x, y, z));
      }
    }
  }
  return lit;
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FRAMES_H_
