// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/HotAirBalloon.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/attributes.h>
#include <utl/limits.h>

#include "ledcube/Frame.h"
#include "ledcube/graphics/draw.h"
#include "ledcube/math/distance.h"
#include "ledcube/math/sine.h"

namespace ledcube {
namespace {

using Settings = internal::HotAirBalloonSettings;

constexpr uint16_t kStepsPerRound{Settings::kStepsPerVoxel * kLedsPerSide};
static_assert(kStepsPerRound <= utl::numeric_limits<uint8_t>::Max(),
              "a flight whose steps fit their counter");

// Places are in eighths of a voxel: the basket at its middle height, how far it
// rises above it, and how far above the basket the balloon has its center.
constexpr int16_t kParts{8};
constexpr int16_t kPartsPerHalfVoxel{kParts / 2};
constexpr int16_t kMiddle{8};
constexpr int16_t kRise{6};
constexpr int16_t kAboveTheBasket{32};
constexpr int16_t kRadius{20};
constexpr uint16_t kSquaredRadius{kRadius * kRadius};

// The basket and the flame, on the four columns about the axis.
constexpr uint8_t kNear{3u};
constexpr uint8_t kFar{4u};
// The burner is lit for half of this many steps, and then dark for as many.
constexpr uint8_t kFlare{16u};

// The hills: where the waves along x and along y add up to more than this.
constexpr int16_t kHillLine{114};
constexpr uint8_t kAnglePerVoxel{(2u * kHalfTurn) / kLedsPerSide};

// The square of the distance along an axis across the balloon.
uint16_t SquaredAcross(uint8_t coordinate) {
  auto const away{static_cast<int16_t>(
      internal::HalfVoxelsFromCenter(coordinate) * kPartsPerHalfVoxel)};
  return static_cast<uint16_t>(away * away);
}

// Lights those voxels of the row along x at `y` and `z` that lie within the
// balloon, whose center is at the height `center`.
void DrawRowOfTheBalloon(Frame& frame, uint8_t y, uint8_t z, int16_t center) {
  auto const above{static_cast<int16_t>((z * kParts) - center)};
  auto to_the_row{static_cast<uint16_t>(above * above)};
  to_the_row += SquaredAcross(y);
  for (uint_fast8_t i{0u}; i < kLedsPerSide; i++) {
    auto const x{static_cast<uint8_t>(i)};
    if ((to_the_row + SquaredAcross(x)) <= kSquaredRadius) {
      frame.SetVoxel(x, y, z);
    }
  }
}

// Lights the balloon, whose center is at the height `center`.
void DrawBalloon(Frame& frame, int16_t center) {
  for (uint_fast8_t z{0u}; z < kLedsPerSide; z++) {
    for (uint_fast8_t y{0u}; y < kLedsPerSide; y++) {
      DrawRowOfTheBalloon(frame, static_cast<uint8_t>(y),
                          static_cast<uint8_t>(z), center);
    }
  }
}

// Lights the hills on the floor, `flown` voxels on.
void DrawHills(Frame& frame, uint8_t flown) {
  for (uint_fast8_t y{0u}; y < kLedsPerSide; y++) {
    int8_t const across{Sine(static_cast<uint8_t>(y * kAnglePerVoxel))};
    for (uint_fast8_t x{0u}; x < kLedsPerSide; x++) {
      int8_t const along{
          Sine(static_cast<uint8_t>((x + flown) * kAnglePerVoxel))};
      auto const height{static_cast<int16_t>(along + across)};
      if (height > kHillLine) {
        frame.SetVoxel(static_cast<uint8_t>(x), static_cast<uint8_t>(y), 0u);
      }
    }
  }
}

// Lights the four voxels about the axis in the layer `z`.
void DrawAboutTheAxis(Frame& frame, uint8_t z) {
  // Cannot fail: the balloon flies low enough.
  utl::Discard(DrawBox(frame, Voxel{kNear, kNear, z}, Voxel{kFar, kFar, z},
                       BoxStyle::kFilled));
}

}  // namespace

HotAirBalloon::HotAirBalloon(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void HotAirBalloon::Step() {
  phase_ = static_cast<uint8_t>(phase_ + Settings::kAnglePerStep);
  flown_ = static_cast<uint8_t>((flown_ + 1u) % kStepsPerRound);
}

void HotAirBalloon::Draw(Frame& frame) const {
  frame.ClearVoxels();
  DrawHills(frame, static_cast<uint8_t>(flown_ / Settings::kStepsPerVoxel));
  auto const height{static_cast<int16_t>(
      kMiddle + ((kRise * Sine(phase_)) / internal::kWavePeak))};
  auto const basket{static_cast<uint8_t>((height + (kParts / 2)) / kParts)};
  DrawAboutTheAxis(frame, basket);
  DrawBalloon(frame, static_cast<int16_t>(height + kAboveTheBasket));
  bool const is_rising{Cosine(phase_) > 0};
  bool const is_flaring{(flown_ % kFlare) < (kFlare / 2u)};
  if (is_rising && is_flaring) {
    DrawAboutTheAxis(frame, static_cast<uint8_t>(basket + 1u));
  }
}

}  // namespace ledcube
