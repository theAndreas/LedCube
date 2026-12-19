// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/BouncingBox.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/random.h"
#include "ledcube/graphics/draw.h"

namespace ledcube {
namespace {

using Settings = internal::BouncingBoxSettings;

constexpr uint8_t kQuartersPerVoxel{4u};
// From the box's lowest coordinate to its highest.
constexpr uint8_t kBoxReach{Settings::kBoxSide - 1u};
// The box's lowest coordinate at the face of 7, in quarters of a voxel.
constexpr int16_t kMostQuarters{(kLedsPerSide - Settings::kBoxSide) *
                                kQuartersPerVoxel};
// The three speeds, one for each axis.
constexpr uint8_t kSpeeds{3u};
// The slowest speed, one more and two more: kSpeeds times the slowest, and 0,
// 1 and 2.
constexpr uint8_t kSumOfSpeeds{(kSpeeds * Settings::kSlowest) +
                               ((kSpeeds * (kSpeeds - 1u)) / 2u)};
// A box at most as fast as the way between the faces turns back within it.
static_assert(static_cast<int16_t>(Settings::kSlowest + kSpeeds - 1u) <=
                  kMostQuarters,
              "a box that turns back within the cube");

// The box's lowest coordinate, rounded to the nearest voxel.
uint8_t ToCoordinate(uint8_t quarters) {
  return static_cast<uint8_t>((quarters + (kQuartersPerVoxel / 2u)) /
                              kQuartersPerVoxel);
}

}  // namespace

void BouncingBox::Step() {
  if (IsDone()) {
    return;  // Stays where it is
  }
  // At the first step, not in the constructor, so that a Playlist that holds
  // it is made when compiling (M-5).
  if (steps_ == 0u) {
    StartMoving();
  }
  Move(x_);
  Move(y_);
  Move(z_);
  steps_++;
}

void BouncingBox::Draw(Frame& frame) const {
  frame.ClearVoxels();
  Voxel const low{ToCoordinate(x_.quarters), ToCoordinate(y_.quarters),
                  ToCoordinate(z_.quarters)};
  Voxel const high{static_cast<uint8_t>(low.x + kBoxReach),
                   static_cast<uint8_t>(low.y + kBoxReach),
                   static_cast<uint8_t>(low.z + kBoxReach)};
  // Cannot fail: both corners lie within the cube, and the style is named.
  DrawBox(frame, low, high, BoxStyle::kEdges);
}

// A face passed is passed as far back: the box turns at it, as a ball
// bounces off a wall.
void BouncingBox::Move(Motion& motion) {
  auto next{static_cast<int_fast16_t>(motion.quarters + motion.speed)};
  if ((next < 0) || (next > kMostQuarters)) {
    int_fast16_t const face{(next < 0) ? int_fast16_t{0} : kMostQuarters};
    next = static_cast<int_fast16_t>((2 * face) - next);
    motion.speed = static_cast<int8_t>(-motion.speed);
  }
  motion.quarters = static_cast<uint8_t>(next);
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
