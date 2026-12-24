// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/DiagonalPlane.h"

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

DiagonalPlane::DiagonalPlane(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void DiagonalPlane::Step() {
  if (!done_) {
    done_ = sum_.Step();
  }
}

// The plane has a voxel in a column of x and y where its z, the sum less x
// and y, lies within the cube.
void DiagonalPlane::Draw(Frame& frame) const {
  frame.ClearVoxels();
  int_fast8_t const sum{static_cast<int_fast8_t>(sum_.position())};
  for (uint_fast8_t y{0u}; y < kLedsPerSide; y++) {
    for (uint_fast8_t x{0u}; x < kLedsPerSide; x++) {
      // Signed before the sum, as uint_fast8_t is an unsigned int on an ARM.
      auto const x_and_y{static_cast<int_fast8_t>(x + y)};
      auto const z{static_cast<int_fast8_t>(sum - x_and_y)};
      bool const within{(z >= 0) && (z <= kLastCoordinate)};
      if (within) {
        frame.SetVoxel(static_cast<uint8_t>(x), static_cast<uint8_t>(y),
                       static_cast<uint8_t>(z));
      }
    }
  }
}

}  // namespace ledcube
