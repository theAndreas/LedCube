// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Kite.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/attributes.h>

#include "ledcube/Frame.h"
#include "ledcube/graphics/draw.h"
#include "ledcube/math/sine.h"

namespace ledcube {
namespace {

using Settings = internal::KiteSettings;

// The string's end on the floor.
constexpr Voxel kHand{0u, 3u, 0u};

// The kite: a square on its tip, this far from its middle to each tip, leaning
// back by a voxel each two layers; its middle along x, and how it flies.
constexpr uint8_t kTip{2u};
constexpr uint8_t kMiddleX{5u};
constexpr uint8_t kSwayWidth{3u};
constexpr uint8_t kLowestMiddle{4u};
constexpr uint8_t kHighestMiddle{5u};

// The tail: its length below the lower tip, and the part of a wave between two
// of its voxels.
constexpr uint8_t kTail{3u};
constexpr uint8_t kAnglePerVoxel{70u};
// It waves this many times as fast as the kite flies.
constexpr uint8_t kTailSpeed{8u};

// Lights the square of the kite about `middle`.
void DrawTheSquare(Frame& frame, Voxel middle) {
  for (uint8_t row{0u}; row <= (2u * kTip); row++) {
    auto const from_the_tip{
        static_cast<uint8_t>((row <= kTip) ? row : ((2u * kTip) - row))};
    auto const z{static_cast<uint8_t>((middle.z + row) - kTip)};
    auto const x{static_cast<uint8_t>((middle.x + (row / 2u)) - 1u)};
    auto const first{static_cast<uint8_t>(middle.y - from_the_tip)};
    auto const last{static_cast<uint8_t>(middle.y + from_the_tip)};
    for (uint8_t y{first}; y <= last; y++) {
      frame.SetVoxel(x, y, z);
    }
  }
}

// Lights the tail below the lower tip of a kite about `middle`.
void DrawTheTail(Frame& frame, Voxel middle, uint8_t angle) {
  auto const tip{static_cast<uint8_t>(middle.z - kTip)};
  for (uint8_t below{1u}; (below <= kTail) && (below <= tip); below++) {
    auto const wave{
        static_cast<uint8_t>((angle * kTailSpeed) - (below * kAnglePerVoxel))};
    // A voxel aside at the most, from 0 to 2 about the middle.
    auto const aside{static_cast<uint8_t>(
        (Sine(wave) + internal::kWavePeak + (kQuarterTurn - 1)) /
        internal::kWavePeak)};
    frame.SetVoxel(static_cast<uint8_t>(middle.x - 1u),
                   static_cast<uint8_t>((middle.y + aside) - 1),
                   static_cast<uint8_t>(tip - below));
  }
}

}  // namespace

Kite::Kite(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void Kite::Step() {
  angle_ = static_cast<uint8_t>(angle_ + Settings::kAnglePerStep);
}

void Kite::Draw(Frame& frame) const {
  frame.ClearVoxels();
  // Up and down twice while it goes to both sides once: a figure of eight.
  bool const is_high{Sine(static_cast<uint8_t>(2u * angle_)) > 0};
  Voxel const middle{kMiddleX, ToCoordinateOnACircle(Sine(angle_), kSwayWidth),
                     is_high ? kHighestMiddle : kLowestMiddle};
  // Cannot fail: the kite and the hand lie within the cube.
  utl::Discard(DrawLine(frame, kHand, middle));
  DrawTheSquare(frame, middle);
  DrawTheTail(frame, middle, angle_);
}

}  // namespace ledcube
