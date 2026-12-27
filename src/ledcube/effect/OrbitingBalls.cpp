// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/OrbitingBalls.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/small_cube.h"
#include "ledcube/math/sine.h"

namespace ledcube {
namespace {

using Settings = internal::OrbitingBallsSettings;

constexpr uint8_t kBalls{3u};
// A third of a circle, rounded.
constexpr uint8_t kThird{85u};
// The place of a ball's corner along an axis where the ball is in the middle,
// and how far it swings from there, to the faces.
constexpr uint8_t kMiddle{internal::kLastSmallCube / 2u};

// The place of a ball's corner along an axis at `wave`, 0 to 6, rounded.
uint8_t SwungTo(int8_t wave) {
  return static_cast<uint8_t>(internal::Swung(kMiddle, kMiddle, wave));
}

}  // namespace

OrbitingBalls::OrbitingBalls(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void OrbitingBalls::Step() {
  phase_ = static_cast<uint8_t>(phase_ + Settings::kPhasePerStep);
}

void OrbitingBalls::Draw(Frame& frame) const {
  frame.ClearVoxels();
  for (uint_fast8_t ball{0u}; ball < kBalls; ball++) {
    auto const angle{static_cast<uint8_t>(
        (phase_ * Settings::kCirclesPerRound) + (ball * kThird))};
    // The height of a tilted circle is a sine of the angle on it, shifted by
    // where it is highest.
    auto const tilted{static_cast<uint8_t>(angle + phase_)};
    internal::DrawSmallCube(frame,
                            Voxel{SwungTo(Cosine(angle)), SwungTo(Sine(angle)),
                                  SwungTo(Sine(tilted))});
  }
}

}  // namespace ledcube
