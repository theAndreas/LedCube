// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/SwingingBalls.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/small_cube.h"
#include "ledcube/graphics/point.h"
#include "ledcube/math/sine.h"

namespace ledcube {
namespace {

using Settings = internal::SwingingBallsSettings;

// A third of a swing, rounded.
constexpr uint8_t kThird{85u};
// The place of a ball's corner along an axis where the ball is in the middle.
constexpr uint8_t kMiddle{kLastCoordinate / 2u};

// The place of a ball's corner along its axis at `wave`, 0 to 6, rounded.
uint8_t SwungTo(int8_t wave) {
  auto const from_the_end{wave + internal::kWavePeak};
  auto const scaled{(internal::kLastSmallCube * from_the_end) +
                    internal::kWavePeak};
  return static_cast<uint8_t>(scaled / internal::kWaveRange);
}

}  // namespace

SwingingBalls::SwingingBalls(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void SwingingBalls::Step() {
  phase_ = static_cast<uint8_t>(phase_ + Settings::kPhasePerStep);
}

void SwingingBalls::Draw(Frame& frame) const {
  frame.ClearVoxels();
  for (uint_fast8_t axis{0u}; axis < internal::kAxes; axis++) {
    auto const phase{static_cast<uint8_t>(phase_ + (axis * kThird))};
    internal::Point corner{{kMiddle, kMiddle, kMiddle}};
    corner[axis] = SwungTo(Sine(phase));
    internal::DrawSmallCube(frame, Voxel{corner[0], corner[1], corner[2]});
  }
}

}  // namespace ledcube
