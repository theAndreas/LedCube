// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "sim/render.h"

#include <stdint.h>

#include <string>

#include "ledcube/Frame.h"

namespace ledcube::sim {

namespace {

constexpr char kLit{'#'};
constexpr char kDark{'.'};
constexpr char kLayerGap[] = "  ";
constexpr char kFrontName[] = "front\n";

// Returns a line of text: what `layer_text` gives for each layer, z = 0 first,
// apart by a gap, and a line feed.
template <typename LayerText>
std::string Line(LayerText const& layer_text) {
  std::string line;
  for (uint8_t z{0u}; z < kLedsPerSide; z++) {
    if (z > 0u) {
      line += kLayerGap;
    }
    line += layer_text(z);
  }
  line += '\n';
  return line;
}

// Returns the name of the layer `z`, as wide as a layer's row.
std::string LayerName(uint8_t z) {
  std::string name{"z" + std::to_string(z)};
  name.resize(kLedsPerSide, ' ');
  return name;
}

// Returns a row of voxels from the left to the right: `is_lit(y)` says
// whether the one at `y` is lit.
template <typename IsLit>
std::string Row(IsLit const& is_lit) {
  std::string row;
  for (uint8_t y{0u}; y < kLedsPerSide; y++) {
    row += is_lit(y) ? kLit : kDark;
  }
  return row;
}

// Returns the coordinate that a text drawn from the top down shows on its
// line `line`: kLedsPerSide - 1 on the first.
uint8_t FromTheTop(uint8_t line) {
  return static_cast<uint8_t>(kLedsPerSide - 1u - line);
}

}  // namespace

std::string RenderLayers(Frame const& frame) {
  std::string text{Line(LayerName)};
  for (uint8_t line{0u}; line < kLedsPerSide; line++) {
    uint8_t const x{FromTheTop(line)};
    text += Line([&frame, x](uint8_t z) {
      return Row([&frame, x, z](uint8_t y) {
        return frame.GetVoxelFast(x, y, z) != 0u;
      });
    });
  }
  return text;
}

std::string RenderFront(Frame const& frame) {
  std::string text{kFrontName};
  for (uint8_t line{0u}; line < kLedsPerSide; line++) {
    uint8_t const z{FromTheTop(line)};
    // Lit where any voxel along x, from the front to the back, is.
    text += Row(
        [&frame, z](uint8_t y) { return frame.GetVoxelsXFast(y, z) != 0u; });
    text += '\n';
  }
  return text;
}

}  // namespace ledcube::sim
