// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// Reads a frame for the tests that check what the cube shows: how much of it
// is lit and where, and where two frames differ.

#ifndef LEDCUBE_TEST_SUPPORT_FRAMES_H_
#define LEDCUBE_TEST_SUPPORT_FRAMES_H_

#include <stdint.h>
#include <utl/bit.h>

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

// The voxels one of `a` and `b` lights and the other does not.
inline uint16_t CountDiffering(Frame const& a, Frame const& b) {
  uint16_t differing{0u};
  for (uint8_t z{0u}; z < kLedsPerSide; z++) {
    for (uint8_t y{0u}; y < kLedsPerSide; y++) {
      for (uint8_t x{0u}; x < kLedsPerSide; x++) {
        bool const differs{a.GetVoxelFast(x, y, z) != b.GetVoxelFast(x, y, z)};
        differing = static_cast<uint16_t>(differing + (differs ? 1u : 0u));
      }
    }
  }
  return differing;
}

// The layers `frame` lights a voxel in, layer z as bit z.
inline uint8_t LitLayers(Frame const& frame) {
  uint8_t layers{0u};
  for (uint8_t z{0u}; z < kLedsPerSide; z++) {
    for (uint8_t y{0u}; y < kLedsPerSide; y++) {
      if (frame.GetVoxelsXFast(y, z) != 0u) {
        layers = utl::Bit<uint8_t>::SetBit(layers, z);
      }
    }
  }
  return layers;
}

// The columns along z of `frame` that light at least `least` voxels and at
// most `most`.
inline uint8_t CountColumnsLighting(Frame const& frame, uint8_t least,
                                    uint8_t most) {
  uint8_t columns{0u};
  for (uint8_t y{0u}; y < kLedsPerSide; y++) {
    for (uint8_t x{0u}; x < kLedsPerSide; x++) {
      uint8_t lit{0u};
      for (uint8_t z{0u}; z < kLedsPerSide; z++) {
        lit = static_cast<uint8_t>(lit + frame.GetVoxelFast(x, y, z));
      }
      bool const within{(lit >= least) && (lit <= most)};
      columns = static_cast<uint8_t>(columns + (within ? 1u : 0u));
    }
  }
  return columns;
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FRAMES_H_
