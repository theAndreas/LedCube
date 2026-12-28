// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Galaxy.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/math/sine.h"

namespace ledcube {
namespace {

using Settings = internal::GalaxySettings;

// The points of an arm, from the core out: each half a voxel further, across
// the disc, and so far behind the one before that no gap shows at the rim.
constexpr uint8_t kPointsPerArm{12u};
constexpr uint8_t kPointsPerVoxel{2u};
constexpr uint8_t kCoreDiameter{2u};
constexpr uint8_t kAngleBetweenPoints{12u};
static_assert((kCoreDiameter + ((kPointsPerArm - 1u) / kPointsPerVoxel)) ==
                  kLastCoordinate,
              "arms that reach the faces, and no further");

constexpr uint16_t kWholeTurn{256u};
static_assert((kWholeTurn % Settings::kStepsPerLean) == 0u,
              "a lean that goes on where the count of the steps wraps around");

// A point of the disc, seen from above, on a circle about the axis.
struct DiscPoint {
  uint8_t angle;
  uint8_t diameter;
};

// Lights `point` of the disc, which is highest toward the angle `lean`.
void DrawPoint(Frame& frame, DiscPoint point, uint8_t lean) {
  auto const from_the_highest{static_cast<uint8_t>(point.angle - lean)};
  auto const swing{static_cast<uint8_t>(point.diameter / 2u)};
  frame.SetVoxel(ToCoordinateOnACircle(Cosine(point.angle), point.diameter),
                 ToCoordinateOnACircle(Sine(point.angle), point.diameter),
                 ToCoordinateOnACircle(Cosine(from_the_highest), swing));
}

}  // namespace

Galaxy::Galaxy(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void Galaxy::Step() { step_++; }

void Galaxy::Draw(Frame& frame) const {
  frame.ClearVoxels();
  constexpr uint8_t kCoreStart{(kLedsPerSide - kCoreDiameter) / 2u};
  constexpr uint8_t kCoreEnd{kCoreStart + kCoreDiameter};
  for (uint_fast8_t x{kCoreStart}; x < kCoreEnd; x++) {
    for (uint_fast8_t y{kCoreStart}; y < kCoreEnd; y++) {
      for (uint_fast8_t z{kCoreStart}; z < kCoreEnd; z++) {
        frame.SetVoxel(static_cast<uint8_t>(x), static_cast<uint8_t>(y),
                       static_cast<uint8_t>(z));
      }
    }
  }
  auto angle{static_cast<uint8_t>(step_ * Settings::kTurnPerStep)};
  auto const lean{static_cast<uint8_t>(step_ / Settings::kStepsPerLean)};
  for (uint_fast8_t i{0u}; i < kPointsPerArm; i++) {
    auto const diameter{
        static_cast<uint8_t>(kCoreDiameter + (i / kPointsPerVoxel))};
    DrawPoint(frame, DiscPoint{angle, diameter}, lean);
    auto const opposite{static_cast<uint8_t>(angle + kHalfTurn)};
    DrawPoint(frame, DiscPoint{opposite, diameter}, lean);
    angle = static_cast<uint8_t>(angle - kAngleBetweenPoints);
  }
}

}  // namespace ledcube
