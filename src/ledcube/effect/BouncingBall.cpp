// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/BouncingBall.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/graphics/draw.h"

namespace ledcube {
namespace {

using Settings = internal::BouncingBallSettings;

// The two voxels on each axis about the central axis.
constexpr uint8_t kLow{3u};
constexpr uint8_t kHigh{4u};

}  // namespace

BouncingBall::BouncingBall(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void BouncingBall::Step() {
  if (done_) {
    return;
  }
  // Not compound: avr-gcc warns of narrowing to the speed's byte, and where an
  // int has 32 bits, the height narrows as well.
  speed_ = static_cast<int8_t>(speed_ - Settings::kGravity);
  height_ = static_cast<int16_t>(height_ + speed_);
  if (height_ <= 0) {
    Bounce();
  }
}

void BouncingBall::Draw(Frame& frame) const {
  frame.ClearVoxels();
  auto const bottom{static_cast<uint8_t>(height_ / Settings::kPartsPerVoxel)};
  auto const top{static_cast<uint8_t>(bottom + 1u)};
  // Cannot fail: the ball's corners lie within the cube, as its bottom
  // stays below the top layer, and the style is named.
  DrawBox(frame, Voxel{kLow, kLow, bottom}, Voxel{kHigh, kHigh, top},
          BoxStyle::kFilled);
}

void BouncingBall::Bounce() {
  height_ = 0;
  // At most 28 * 3, within an int8_t: the speed never passes the 28 it hits
  // the bottom with first.
  speed_ = static_cast<int8_t>((-speed_ * Settings::kKept) / Settings::kOf);
  if (speed_ < Settings::kSlowestBounce) {
    speed_ = 0;
    done_ = true;
  }
}

}  // namespace ledcube
