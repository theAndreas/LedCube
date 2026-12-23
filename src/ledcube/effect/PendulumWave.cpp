// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/PendulumWave.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/math/sine.h"

namespace ledcube {
namespace {

using Settings = internal::PendulumWaveSettings;

// Every voxel of a column.
constexpr uint8_t kWholeColumn{0xFFu};

}  // namespace

PendulumWave::PendulumWave(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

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
    auto const swings{static_cast<uint_fast8_t>(Settings::kSlowestSwings + x)};
    // In 256ths of a turn, a byte, so that the angle wraps at a turn.
    auto const angle{static_cast<uint8_t>(swings * step_)};
    // From Cosine(): let go together from y 7 at angle 0.
    frame.SetVoxelsZ(static_cast<uint8_t>(x), ToCoordinate(Cosine(angle)),
                     kWholeColumn);
  }
}

}  // namespace ledcube
