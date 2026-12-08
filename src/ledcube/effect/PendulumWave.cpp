// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/PendulumWave.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/math/sine.h"

namespace ledcube {
namespace {

// The swings of the slowest pendulum in a round; each next one swings once
// more.
constexpr uint8_t kSlowestSwings{8u};
// Every voxel of a column.
constexpr uint8_t kWholeColumn{0xFFu};

}  // namespace

void PendulumWave::Step() {
  if (!done_) {
    step_ = static_cast<uint8_t>(step_ + 1u);
    done_ = step_ == 0u;
  }
}

void PendulumWave::Draw(Frame& frame) const {
  frame.ClearVoxels();
  for (uint_fast8_t x{0u}; x < kLedsPerSide; x++) {
    auto const swings{static_cast<uint8_t>(kSlowestSwings + x)};
    auto const angle{static_cast<uint8_t>(swings * step_)};
    frame.SetVoxelsZFast(static_cast<uint8_t>(x), ToCoordinate(Sine(angle)),
                         kWholeColumn);
  }
}

}  // namespace ledcube
