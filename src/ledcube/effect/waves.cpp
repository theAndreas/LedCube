// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/waves.h"

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {
namespace internal {

void DrawWaves(Frame& frame, Waves waves) {
  for (uint8_t x{0u}; x < kLedsPerSide; x++) {
    if (((x + waves.drift) % kVoxelsPerWave) != 0u) {
      frame.SetVoxel(x, 0u, waves.z);
      frame.SetVoxel(x, kLastCoordinate, waves.z);
    }
  }
}

}  // namespace internal
}  // namespace ledcube
