// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Ripples.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/random.h"

namespace ledcube {
namespace {

constexpr uint32_t kColumns{uint32_t{kLedsPerSide} * kLedsPerSide};
// The age at which a drop has landed and its ring starts, and at which the
// ring has gone.
constexpr int8_t kLanded{kLedsPerSide};
constexpr int8_t kGone{12};

// How far a voxel lies from the middle of a ring.
struct FromTheMiddle {
  int_fast8_t x;
  int_fast8_t y;
};

/*
 * Whether the voxel `from` the middle of a ring of `radius` lies on it: less
 * than half a voxel from the circle, both sides squared and doubled, so that
 * they are whole numbers.
 */
bool IsOnTheRing(FromTheMiddle from, int_fast8_t radius) {
  auto const doubled{4 * ((from.x * from.x) + (from.y * from.y))};
  auto const inner{(2 * radius) - 1};
  auto const outer{(2 * radius) + 1};
  return (doubled >= (inner * inner)) && (doubled < (outer * outer));
}

void DrawRing(Frame& frame, internal::Ripple ripple) {
  auto const radius{static_cast<int_fast8_t>((ripple.age - kLanded) + 1)};
  auto const middle_x{static_cast<int_fast8_t>(ripple.column % kLedsPerSide)};
  auto const middle_y{static_cast<int_fast8_t>(ripple.column / kLedsPerSide)};
  for (int_fast8_t y{0}; y < static_cast<int_fast8_t>(kLedsPerSide); y++) {
    for (int_fast8_t x{0}; x < static_cast<int_fast8_t>(kLedsPerSide); x++) {
      FromTheMiddle const from{static_cast<int_fast8_t>(x - middle_x),
                               static_cast<int_fast8_t>(y - middle_y)};
      if (IsOnTheRing(from, radius)) {
        frame.SetVoxel(static_cast<uint8_t>(x), static_cast<uint8_t>(y), 0u);
      }
    }
  }
}

void DrawRipple(Frame& frame, internal::Ripple ripple) {
  if (ripple.age >= kLanded) {
    DrawRing(frame, ripple);
  } else if (ripple.age >= 0) {
    frame.SetVoxel(static_cast<uint8_t>(ripple.column % kLedsPerSide),
                   static_cast<uint8_t>(ripple.column / kLedsPerSide),
                   static_cast<uint8_t>(kLastCoordinate - ripple.age));
  } else {
    // It waits for its first time.
  }
}

}  // namespace

Ripples::Ripples(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void Ripples::Step() {
  for (internal::Ripple& ripple : ripples_) {
    ripple.age++;
    if (ripple.age == kGone) {
      ripple.age = 0;
    }
    if (ripple.age == 0) {
      ripple.column =
          static_cast<uint8_t>(internal::EffectRandom().Below(kColumns));
    }
  }
}

void Ripples::Draw(Frame& frame) const {
  frame.ClearVoxels();
  for (internal::Ripple const& ripple : ripples_) {
    DrawRipple(frame, ripple);
  }
}

}  // namespace ledcube
