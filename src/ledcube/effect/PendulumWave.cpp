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
    // Back at 0, the byte has wrapped: the round is over.
    done_ = step_ == 0u;
  }
}

void PendulumWave::Draw(Frame& frame) const {
  frame.ClearVoxels();
  for (uint_fast8_t x{0u}; x < kLedsPerSide; x++) {
    auto const swings{static_cast<uint_fast8_t>(kSlowestSwings + x)};
    // In 256ths of a turn, a byte, so that the angle wraps at a turn.
    auto const angle{static_cast<uint8_t>(swings * step_)};
    // From Cosine(): let go together from y 7 at angle 0.
    frame.SetVoxelsZFast(static_cast<uint8_t>(x), ToCoordinate(Cosine(angle)),
                         kWholeColumn);
  }
}

}  // namespace ledcube
