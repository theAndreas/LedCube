// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/NewtonsCradle.h"

#include <Utl.h>
#include <avr/pgmspace.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/flash_span.h>

#include "ledcube/Frame.h"
#include "ledcube/graphics/draw.h"

namespace ledcube {
namespace {

// The balls' y, and the x and z of the 2 x 2 voxels of one at rest.
constexpr uint8_t kLeftBall{2u};
constexpr uint8_t kRightBall{5u};
constexpr uint8_t kFirstX{3u};
constexpr uint8_t kLastX{4u};
constexpr uint8_t kRestingZ{1u};

// How far a ball has swung out and up.
struct Swung {
  uint8_t out;
  uint8_t up;
};

// The swing from the step after the ball rests to the one it is back at.
constexpr utl::array<uint8_t, 7> kOut PROGMEM{{1u, 2u, 2u, 2u, 2u, 1u, 0u}};
constexpr utl::array<uint8_t, 7> kUp PROGMEM{{0u, 1u, 2u, 2u, 1u, 0u, 0u}};

Swung SwungAt(uint8_t step) {
  return Swung{utl::flash_span<uint8_t>{kOut}[step],
               utl::flash_span<uint8_t>{kUp}[step]};
}

// Lights the box between two corners.
void DrawBar(Frame& frame, Voxel from, Voxel to) {
  // Cannot fail: both corners lie within the cube, and the style is named.
  DrawBox(frame, from, to, BoxStyle::kFilled);
}

// Where a ball is: its y, and how far it is above its rest.
struct Ball {
  uint8_t y;
  uint8_t up;
};

void DrawBall(Frame& frame, Ball ball) {
  auto const z{static_cast<uint8_t>(kRestingZ + ball.up)};
  auto const above{static_cast<uint8_t>(z + 1u)};
  Voxel const from{kFirstX, ball.y, z};
  Voxel const to{kLastX, ball.y, above};
  DrawBar(frame, from, to);
}

}  // namespace

NewtonsCradle::NewtonsCradle(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void NewtonsCradle::Step() {
  if (!IsDone()) {
    step_++;
  }
}

void NewtonsCradle::Draw(Frame& frame) const {
  frame.ClearVoxels();
  DrawBar(frame, Voxel{kFirstX, kLeftBall, kLastCoordinate},
          Voxel{kLastX, kRightBall, kLastCoordinate});
  DrawBar(frame, Voxel{kFirstX, kLeftBall + 1u, kRestingZ},
          Voxel{kLastX, kRightBall - 1u, kRestingZ + 1u});
  Swung left{0u, 0u};
  Swung right{0u, 0u};
  if (step_ > kStepsPerSwing) {
    auto const into_the_second{static_cast<uint8_t>(step_ - kStepsPerSwing)};
    right = SwungAt(static_cast<uint8_t>(into_the_second - 1u));
  } else if (step_ > 0u) {
    left = SwungAt(static_cast<uint8_t>(step_ - 1u));
  } else {
    // At rest until the first step.
  }
  DrawBall(frame, Ball{static_cast<uint8_t>(kLeftBall - left.out), left.up});
  DrawBall(frame, Ball{static_cast<uint8_t>(kRightBall + right.out), right.up});
}

}  // namespace ledcube
