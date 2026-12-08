// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/PulsingCube.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/graphics/draw.h"

namespace ledcube {
namespace {

// The lower of the two coordinates about the center, 3; the upper is 4.
constexpr uint8_t kBelowCenter{(kLedsPerSide / 2u) - 1u};

}  // namespace

void PulsingCube::Step() {
  // Done, it stays at its end, as the Player steps it no more anyway.
  if (!done_) {
    done_ = bounce_.Step();
  }
}

void PulsingCube::Draw(Frame& frame) const {
  frame.ClearVoxels();
  uint_fast8_t const grown{bounce_.position()};
  auto const low{static_cast<uint8_t>(kBelowCenter - grown)};
  auto const high{static_cast<uint8_t>(kBelowCenter + 1u + grown)};
  // Cannot fail: both corners lie within the cube, and the style is named.
  DrawBox(frame, Voxel{low, low, low}, Voxel{high, high, high},
          BoxStyle::kEdges);
}

}  // namespace ledcube
