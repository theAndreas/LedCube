// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// Reads a frame for the tests that check what the cube shows: how much of it
// is lit and where, where two frames differ, and what a text and a face show.

#ifndef LEDCUBE_TEST_SUPPORT_FRAMES_H_
#define LEDCUBE_TEST_SUPPORT_FRAMES_H_

#include <stdint.h>
#include <utl/bit.h>

#include <array>
#include <string>

#include "ledcube/Frame.h"

namespace ledcube {

// The voxels lit in `frame`.
inline uint16_t CountLit(Frame const& frame) {
  uint16_t lit{0u};
  for (uint8_t z{0u}; z < kLedsPerSide; z++) {
    for (uint8_t y{0u}; y < kLedsPerSide; y++) {
      for (uint8_t x{0u}; x < kLedsPerSide; x++) {
        lit = static_cast<uint16_t>(lit + frame.GetVoxel(x, y, z));
      }
    }
  }
  return lit;
}

// The column at `x` and `y` of `frame` as a glyph's column: bit 0 the top
// voxel, z 7, and bit 7 the bottom one.
inline uint8_t GlyphColumnAt(Frame const& frame, uint8_t x, uint8_t y) {
  uint8_t column{0u};
  for (uint8_t z{0u}; z < kLedsPerSide; z++) {
    uint8_t const position{static_cast<uint8_t>(kLastCoordinate - z)};
    bool const lit{frame.GetVoxel(x, y, z) != 0u};
    column = utl::Bit<uint8_t>::WriteBit(column, position, lit);
  }
  return column;
}

// The voxels one of `a` and `b` lights and the other does not.
inline uint16_t CountDiffering(Frame const& a, Frame const& b) {
  uint16_t differing{0u};
  for (uint8_t z{0u}; z < kLedsPerSide; z++) {
    for (uint8_t y{0u}; y < kLedsPerSide; y++) {
      for (uint8_t x{0u}; x < kLedsPerSide; x++) {
        bool const differs{a.GetVoxel(x, y, z) != b.GetVoxel(x, y, z)};
        differing = static_cast<uint16_t>(differing + (differs ? 1u : 0u));
      }
    }
  }
  return differing;
}

// Lights in `seen` each voxel that `frame` lights, beside those it lights.
inline void AddLit(Frame& seen, Frame const& frame) {
  for (uint8_t z{0u}; z < kLedsPerSide; z++) {
    for (uint8_t y{0u}; y < kLedsPerSide; y++) {
      uint8_t const row{utl::Bit<uint8_t>::Combine(seen.GetVoxelsX(y, z),
                                                   frame.GetVoxelsX(y, z))};
      seen.SetVoxelsX(y, z, row);
    }
  }
}

// The layers `frame` lights a voxel in, layer z as bit z.
inline uint8_t LitLayers(Frame const& frame) {
  uint8_t layers{0u};
  for (uint8_t z{0u}; z < kLedsPerSide; z++) {
    for (uint8_t y{0u}; y < kLedsPerSide; y++) {
      if (frame.GetVoxelsX(y, z) != 0u) {
        layers = utl::Bit<uint8_t>::SetBit(layers, z);
      }
    }
  }
  return layers;
}

// The voxels `frame` lights in the layer `z`.
inline uint8_t CountLitInLayer(Frame const& frame, uint8_t z) {
  uint8_t lit{0u};
  for (uint8_t y{0u}; y < kLedsPerSide; y++) {
    for (uint8_t x{0u}; x < kLedsPerSide; x++) {
      lit = static_cast<uint8_t>(lit + frame.GetVoxel(x, y, z));
    }
  }
  return lit;
}

// The voxels of the layer `z` that both `a` and `b` light.
inline uint8_t CountInBoth(Frame const& a, Frame const& b, uint8_t z) {
  uint8_t lit{0u};
  for (uint8_t y{0u}; y < kLedsPerSide; y++) {
    for (uint8_t x{0u}; x < kLedsPerSide; x++) {
      bool const both{(a.GetVoxel(x, y, z) != 0u) &&
                      (b.GetVoxel(x, y, z) != 0u)};
      lit = static_cast<uint8_t>(lit + (both ? 1u : 0u));
    }
  }
  return lit;
}

// The layers in which `frame` lights the whole row along x at `y`.
inline uint8_t CountRowsLit(Frame const& frame, uint8_t y) {
  uint8_t rows{0u};
  for (uint8_t z{0u}; z < kLedsPerSide; z++) {
    bool const whole{frame.GetVoxelsX(y, z) == 0xFFu};
    rows = static_cast<uint8_t>(rows + (whole ? 1u : 0u));
  }
  return rows;
}

// The planes along x `frame` lights a voxel in, plane x as bit x.
inline uint8_t LitPlanesAlongX(Frame const& frame) {
  uint8_t planes{0u};
  for (uint8_t x{0u}; x < kLedsPerSide; x++) {
    for (uint8_t y{0u}; y < kLedsPerSide; y++) {
      if (GlyphColumnAt(frame, x, y) != 0u) {
        planes = utl::Bit<uint8_t>::SetBit(planes, x);
      }
    }
  }
  return planes;
}

// The voxels `frame` lights in the plane across x at `x`.
inline uint8_t CountLitAtX(Frame const& frame, uint8_t x) {
  uint8_t lit{0u};
  for (uint8_t z{0u}; z < kLedsPerSide; z++) {
    for (uint8_t y{0u}; y < kLedsPerSide; y++) {
      lit = static_cast<uint8_t>(lit + frame.GetVoxel(x, y, z));
    }
  }
  return lit;
}

// The voxels `frame` lights in the plane across y at `y`.
inline uint8_t CountLitAtY(Frame const& frame, uint8_t y) {
  uint8_t lit{0u};
  for (uint8_t z{0u}; z < kLedsPerSide; z++) {
    for (uint8_t x{0u}; x < kLedsPerSide; x++) {
      lit = static_cast<uint8_t>(lit + frame.GetVoxel(x, y, z));
    }
  }
  return lit;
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
        lit = static_cast<uint8_t>(lit + frame.GetVoxel(x, y, z));
      }
      bool const within{(lit >= least) && (lit <= most)};
      columns = static_cast<uint8_t>(columns + (within ? 1u : 0u));
    }
  }
  return columns;
}

// The voxels `frame` lights in the four about the axis in the layer `z`.
inline uint8_t CountLitAboutTheAxis(Frame const& frame, uint8_t z) {
  uint8_t lit{0u};
  for (uint8_t y{3u}; y <= 4u; y++) {
    for (uint8_t x{3u}; x <= 4u; x++) {
      lit = static_cast<uint8_t>(lit + frame.GetVoxel(x, y, z));
    }
  }
  return lit;
}

// The front face as it is seen from the front: the top layer first, y = 0 at
// the left of each, '#' for a voxel lit and '.' for one dark.
using FacePicture = std::array<std::string, kLedsPerSide>;

inline FacePicture FrontFaceOf(Frame const& frame) {
  FacePicture face{};
  for (uint8_t row{0u}; row < kLedsPerSide; row++) {
    auto const z{static_cast<uint8_t>(kLastCoordinate - row)};
    for (uint8_t y{0u}; y < kLedsPerSide; y++) {
      face[row] += (frame.GetVoxel(0u, y, z) != 0u) ? '#' : '.';
    }
  }
  return face;
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FRAMES_H_
