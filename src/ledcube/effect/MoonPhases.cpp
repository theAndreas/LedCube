// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/MoonPhases.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/math/distance.h"
#include "ledcube/math/sine.h"

namespace ledcube {
namespace {

using Settings = internal::MoonPhasesSettings;

constexpr uint8_t kStars{8u};
constexpr uint8_t kStarSteps{kStars * Settings::kStepsPerStar};

// The ball, in half voxels: as wide as the cube, without its corners.
constexpr uint8_t kSquaredRadius{59u};
constexpr int8_t kRadius{8};

// The coordinate `voxel` from the middle of the cube, in half voxels.
constexpr int8_t FromTheMiddle(uint8_t voxel) {
  return static_cast<int8_t>((2 * voxel) - kLastCoordinate);
}

// Half the width of the ball, seen from the front, in the layer `z`.
int8_t HalfWidthAt(uint8_t z) {
  int8_t const height{FromTheMiddle(z)};
  auto const above{static_cast<int8_t>((height < 0) ? -height : height)};
  // The round of the ball: 4, 6 and 8 half voxels from its top on.
  auto const width{static_cast<int8_t>((kRadius + 3) - above)};
  return (width < kRadius) ? width : kRadius;
}

// Lights the voxels of the ball in the row along y at `x` and `z`.
void DrawTheBall(Frame& frame, uint8_t x, uint8_t z) {
  for (uint8_t y{0u}; y < kLedsPerSide; y++) {
    if (SquaredDistanceToCenter(x, y, z) <= kSquaredRadius) {
      frame.SetVoxel(x, y, z);
    }
  }
}

void DrawTheStars(Frame& frame, uint8_t out) {
  for (uint8_t star{0u}; star < kStars; star++) {
    bool const is_far_x{(star % 2u) != 0u};
    bool const is_far_y{((star / 2u) % 2u) != 0u};
    bool const is_far_z{star >= (kStars / 2u)};
    frame.WriteVoxel(is_far_x ? kLastCoordinate : uint8_t{0u},
                     is_far_y ? kLastCoordinate : uint8_t{0u},
                     is_far_z ? kLastCoordinate : uint8_t{0u}, star != out);
  }
}

}  // namespace

MoonPhases::MoonPhases(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void MoonPhases::Step() {
  month_ = static_cast<uint8_t>(month_ + Settings::kAnglePerStep);
  star_step_ = static_cast<uint8_t>((star_step_ + 1u) % kStarSteps);
}

void MoonPhases::Draw(Frame& frame) const {
  frame.ClearVoxels();
  DrawTheStars(frame,
               static_cast<uint8_t>(star_step_ / Settings::kStepsPerStar));
  // It waxes from the right, and wanes the other way round.
  bool const is_waxing{month_ < kHalfTurn};
  int8_t const wave{Cosine(month_)};
  for (uint8_t z{0u}; z < kLedsPerSide; z++) {
    // Where the shadow ends: at the rim in the light at the new moon, at the
    // other one at the full moon.
    auto const edge{
        static_cast<int8_t>((HalfWidthAt(z) * wave) / internal::kWavePeak)};
    for (uint8_t x{0u}; x < kLedsPerSide; x++) {
      int8_t const place{FromTheMiddle(x)};
      auto const toward_the_sun{
          static_cast<int8_t>(is_waxing ? place : -place)};
      if (toward_the_sun > edge) {
        DrawTheBall(frame, x, z);
      }
    }
  }
}

}  // namespace ledcube
