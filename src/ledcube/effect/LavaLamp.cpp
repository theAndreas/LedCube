// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/LavaLamp.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/attributes.h>
#include <utl/bit.h>

#include "ledcube/Frame.h"
#include "ledcube/graphics/draw.h"
#include "ledcube/graphics/rows.h"
#include "ledcube/math/distance.h"
#include "ledcube/math/sine.h"

namespace ledcube {
namespace {

using Settings = internal::LavaLampSettings;

// The pool of wax and the cap of the lamp, in the lowest and the highest layer,
// by their radius in half voxels.
constexpr uint8_t kPool{8u};
constexpr uint8_t kCap{5u};

// A blob: the column its middle rises in, in half voxels from the center of the
// cube, the square of its radius, in half voxels too, and where it starts.
struct Blob {
  int8_t x;
  int8_t y;
  uint8_t squared_radius;
  uint8_t start;
  uint8_t speed;
};
constexpr Blob kLarge{-3, -1, 12u, 192u, Settings::kLargeSpeed};
constexpr Blob kMedium{3, 3, 8u, 64u, Settings::kMediumSpeed};
constexpr Blob kSmall{1, -5, 5u, 128u, Settings::kSmallSpeed};

// The middle of a blob swings from the lowest layer to the highest.
constexpr uint8_t kReach{kLastCoordinate};

constexpr int16_t SquaredOf(int8_t way) {
  return static_cast<int16_t>(way * way);
}

void DrawBlob(Frame& frame, Blob blob, uint8_t angle) {
  auto const phase{static_cast<uint8_t>(blob.start + (angle * blob.speed))};
  // From the center of the cube, in half voxels.
  auto const middle{static_cast<int8_t>(
      internal::Swung(kReach, kReach, Sine(phase)) - kReach)};
  for (uint8_t z{0u}; z < kLedsPerSide; z++) {
    auto const up{
        static_cast<int8_t>(internal::HalfVoxelsFromCenter(z) - middle)};
    for (uint8_t y{0u}; y < kLedsPerSide; y++) {
      auto const along{
          static_cast<int8_t>(internal::HalfVoxelsFromCenter(y) - blob.y)};
      auto const off_the_row{SquaredOf(up) + SquaredOf(along)};
      uint8_t const row{internal::RowWhere([&blob, off_the_row](uint8_t x) {
        auto const across{
            static_cast<int8_t>(internal::HalfVoxelsFromCenter(x) - blob.x)};
        return (off_the_row + SquaredOf(across)) <= blob.squared_radius;
      })};
      frame.SetVoxelsX(y, z,
                       utl::Bit<uint8_t>::Combine(frame.GetVoxelsX(y, z), row));
    }
  }
}

}  // namespace

LavaLamp::LavaLamp(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void LavaLamp::Step() { angle_++; }

void LavaLamp::Draw(Frame& frame) const {
  frame.ClearVoxels();
  // Cannot fail: the layers lie within the cube.
  utl::Discard(
      DrawCircle(frame, Plane{Axis::kZ, 0u}, kPool, CircleStyle::kFilled));
  utl::Discard(DrawCircle(frame, Plane{Axis::kZ, kLastCoordinate}, kCap,
                          CircleStyle::kFilled));
  DrawBlob(frame, kLarge, angle_);
  DrawBlob(frame, kMedium, angle_);
  DrawBlob(frame, kSmall, angle_);
}

}  // namespace ledcube
