// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Gyroscope.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/small_cube.h"
#include "ledcube/math/sine.h"

namespace ledcube {
namespace {

using Settings = internal::GyroscopeSettings;

/*
 * The diameters of the rings, in voxels. The inner one is even, and so reaches
 * a voxel farther to one side than to the other: with 3 it would touch the
 * core, with 5 the outer ring.
 */
constexpr uint8_t kOuter{7u};
constexpr uint8_t kInner{4u};
constexpr uint8_t kCore{3u};

// A ring is drawn by its points this far apart, closer than a voxel.
constexpr uint8_t kAngleBetweenPoints{8u};
constexpr uint8_t kPoints{(2u * kHalfTurn) / kAngleBetweenPoints};

// A direction, its parts times the peak of a wave.
struct Direction {
  int8_t x;
  int8_t y;
  int8_t z;
};

// The two directions a ring lies along, a quarter turn apart.
struct Ring {
  Direction first;
  Direction second;
};

// The product of two waves as a wave, a little smaller, so that the sum of two
// parts at right angles stays one: a division by one more than the peak.
constexpr int16_t kUnit{internal::kWavePeak + 1};

int8_t Product(int8_t wave, int8_t other) {
  return static_cast<int8_t>((wave * other) / kUnit);
}

// The point at `angle` of a circle that lies along `ring`.
Direction PointAt(uint8_t angle, Ring const& ring) {
  int8_t const along{Cosine(angle)};
  int8_t const across{Sine(angle)};
  // Each part is at most 127 * 127 / 128 long, their sum no longer than 126.
  return Direction{static_cast<int8_t>(Product(along, ring.first.x) +
                                       Product(across, ring.second.x)),
                   static_cast<int8_t>(Product(along, ring.first.y) +
                                       Product(across, ring.second.y)),
                   static_cast<int8_t>(Product(along, ring.first.z) +
                                       Product(across, ring.second.z))};
}

void DrawRing(Frame& frame, Ring const& ring, uint8_t diameter) {
  for (uint8_t point{0u}; point < kPoints; point++) {
    auto const angle{static_cast<uint8_t>(point * kAngleBetweenPoints)};
    Direction const place{PointAt(angle, ring)};
    frame.SetVoxel(ToCoordinateOnACircle(place.x, diameter),
                   ToCoordinateOnACircle(place.y, diameter),
                   ToCoordinateOnACircle(place.z, diameter));
  }
}

}  // namespace

Gyroscope::Gyroscope(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void Gyroscope::Step() {
  outer_ = static_cast<uint8_t>(outer_ + Settings::kAnglePerStep);
  inner_ = static_cast<uint8_t>(inner_ + Settings::kInnerAnglePerStep);
}

void Gyroscope::Draw(Frame& frame) const {
  frame.ClearVoxels();
  internal::DrawSmallCube(frame, Voxel{kCore, kCore, kCore});
  // The outer ring stands upright; the axis of the inner one lies across it.
  Direction const axis{Cosine(outer_), Sine(outer_), 0};
  Direction const upright{0, 0, internal::kWavePeak};
  DrawRing(frame, Ring{axis, upright}, kOuter);
  // What is a quarter turn on from the axis, level, and from it up.
  int8_t const level{Cosine(inner_)};
  auto const across{static_cast<uint8_t>(outer_ + kQuarterTurn)};
  Direction const tilted{Product(level, Cosine(across)),
                         Product(level, Sine(across)), Sine(inner_)};
  DrawRing(frame, Ring{axis, tilted}, kInner);
}

}  // namespace ledcube
