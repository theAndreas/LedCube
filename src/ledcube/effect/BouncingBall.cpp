// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/BouncingBall.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/graphics/draw.h"

namespace ledcube {
namespace {

// The speed it gains a step, and the slowest bounce: one of speed v rises
// v * (v - 1) / 2 parts, so one of less than 12 would rise under a voxel.
constexpr int8_t kGravity{1};
constexpr int8_t kSlowestBounce{12};
// The speed it keeps of the one it hit with, 3 / 4.
constexpr int8_t kKept{3};
constexpr int8_t kOf{4};
// The two voxels on each axis about the central axis.
constexpr uint8_t kLow{3u};
constexpr uint8_t kHigh{4u};

}  // namespace

void BouncingBall::Step() {
  if (done_) {
    return;
  }
  // The speed a byte, which avr-gcc warns of narrowing to even compound; the
  // height an int16_t, which is the AVR's int, so compound with no cast.
  speed_ = static_cast<int8_t>(speed_ - kGravity);
  height_ += speed_;
  if (height_ <= 0) {
    Bounce();
  }
}

void BouncingBall::Draw(Frame& frame) const {
  frame.ClearVoxels();
  auto const bottom{static_cast<uint8_t>(height_ / kPartsPerVoxel)};
  auto const top{static_cast<uint8_t>(bottom + 1u)};
  // Cannot fail: the ball's corners lie within the cube, as its bottom
  // stays below the top layer, and the style is named.
  DrawBox(frame, Voxel{kLow, kLow, bottom}, Voxel{kHigh, kHigh, top},
          BoxStyle::kFilled);
}

// On the bottom, upward again at three quarters of the speed, or at rest.
void BouncingBall::Bounce() {
  height_ = 0;
  // At most 28 * 3, within an int8_t: the speed never passes the 28 it hits
  // the bottom with first.
  speed_ = static_cast<int8_t>((-speed_ * kKept) / kOf);
  if (speed_ < kSlowestBounce) {
    speed_ = 0;
    done_ = true;
  }
}

}  // namespace ledcube
