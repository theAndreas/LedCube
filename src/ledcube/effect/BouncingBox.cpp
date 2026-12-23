// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/BouncingBox.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/motion.h"
#include "ledcube/effect/random.h"
#include "ledcube/graphics/draw.h"

namespace ledcube {
namespace {

using Settings = internal::BouncingBoxSettings;

using internal::kQuartersPerVoxel;

// From the box's lowest coordinate to its highest.
constexpr uint8_t kBoxReach{Settings::kBoxSide - 1u};
// The box's lowest coordinate at the face of 7, in quarters of a voxel.
constexpr uint8_t kMostQuarters{(kLedsPerSide - Settings::kBoxSide) *
                                kQuartersPerVoxel};
// The three speeds, one for each axis.
constexpr uint8_t kSpeeds{3u};
// The slowest speed, one more and two more: kSpeeds times the slowest, and 0,
// 1 and 2.
constexpr uint8_t kSumOfSpeeds{(kSpeeds * Settings::kSlowest) +
                               ((kSpeeds * (kSpeeds - 1u)) / 2u)};
// A box at most as fast as the way between the faces turns back within it.
static_assert((Settings::kSlowest + kSpeeds - 1u) <= kMostQuarters,
              "a box that turns back within the cube");

}  // namespace

BouncingBox::BouncingBox(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void BouncingBox::Step() {
  if (IsDone()) {
    return;  // Stays where it is
  }
  // At the first step, not in the constructor, so that a Playlist that holds
  // it is made when compiling (M-5).
  if (steps_ == 0u) {
    StartMoving();
  }
  internal::MoveAndBounce(x_, kMostQuarters);
  internal::MoveAndBounce(y_, kMostQuarters);
  internal::MoveAndBounce(z_, kMostQuarters);
  steps_++;
}

void BouncingBox::Draw(Frame& frame) const {
  frame.ClearVoxels();
  Voxel const low{internal::ToVoxel(x_.quarters),
                  internal::ToVoxel(y_.quarters),
                  internal::ToVoxel(z_.quarters)};
  Voxel const high{static_cast<uint8_t>(low.x + kBoxReach),
                   static_cast<uint8_t>(low.y + kBoxReach),
                   static_cast<uint8_t>(low.z + kBoxReach)};
  // Cannot fail: both corners lie within the cube, and the style is named.
  DrawBox(frame, low, high, BoxStyle::kEdges);
}

// The three speeds, 2, 3 and 4 quarters, each to an axis of chance.
void BouncingBox::StartMoving() {
  auto const first{
      static_cast<uint_fast8_t>(internal::EffectRandom().Below(kSpeeds))};
  auto const onward{static_cast<uint_fast8_t>(
      1u + internal::EffectRandom().Below(kSpeeds - 1u))};
  auto const second{static_cast<uint_fast8_t>((first + onward) % kSpeeds)};
  x_.speed = static_cast<int8_t>(Settings::kSlowest + first);
  y_.speed = static_cast<int8_t>(Settings::kSlowest + second);
  z_.speed = static_cast<int8_t>(kSumOfSpeeds - x_.speed - y_.speed);
}

}  // namespace ledcube
