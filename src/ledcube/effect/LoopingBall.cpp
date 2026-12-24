// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/LoopingBall.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/Bubbles.h"

namespace ledcube {
namespace {

// The layer at which both its halves have left the cube.
constexpr int8_t kOut{-2};
// The layer at which its lower half shows at the top.
constexpr int8_t kTop{kLedsPerSide - 1};

}  // namespace

LoopingBall::LoopingBall(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void LoopingBall::Step() {
  ball_.layer = static_cast<int8_t>(ball_.layer - 1);
  if (ball_.layer == kOut) {
    ball_ = internal::Bubble{internal::NewBubble().corner, kTop};
  }
}

void LoopingBall::Draw(Frame& frame) const {
  frame.ClearVoxels();
  internal::DrawBubble(ball_, frame);
}

}  // namespace ledcube
