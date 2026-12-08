// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Splash.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/graphics/draw.h"

namespace ledcube {
namespace {

// The steps of the fall, one a layer, and the step at which it is done.
constexpr uint8_t kFalling{kLedsPerSide};
constexpr uint8_t kDone{kFalling + 3u};
// The drop's two voxels on each axis about the central axis.
constexpr uint8_t kLow{3u};
constexpr uint8_t kHigh{4u};
// The first ring's radius, in half voxels, and how much each next one grows.
constexpr uint8_t kFirstRadius{5u};
constexpr uint8_t kRadiusPerStep{2u};

}  // namespace

void Splash::Step() {
  if (!IsDone()) {
    steps_ = static_cast<uint8_t>(steps_ + 1u);
  }
}

void Splash::Draw(Frame& frame) const {
  frame.ClearVoxels();
  if (steps_ < kFalling) {
    auto const z{static_cast<uint8_t>(kLastCoordinate - steps_)};
    // Cannot fail: the drop lies within the cube, and the style is named.
    DrawBox(frame, Voxel{kLow, kLow, z}, Voxel{kHigh, kHigh, z},
            BoxStyle::kFilled);
  } else if (!IsDone()) {
    auto const spread{static_cast<uint8_t>(steps_ - kFalling)};
    auto const radius{
        static_cast<uint8_t>(kFirstRadius + (spread * kRadiusPerStep))};
    // Cannot fail: the plane is the bottom layer, and the style is named.
    DrawCircle(frame, Plane{Axis::kZ, 0u}, radius, CircleStyle::kRing);
  } else {
    // Done: dark.
  }
}

bool Splash::IsDone() const { return steps_ == kDone; }

}  // namespace ledcube
