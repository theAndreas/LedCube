// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/SoundWave.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/bit.h>
#include <utl/limits.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/random.h"

namespace ledcube {
namespace {

// The four upright edges of the cube.
constexpr uint32_t kEdges{4u};

// The bits of an edge's number that put it at x 7 and at y 7.
constexpr uint8_t kAtXLastBit{0u};
constexpr uint8_t kAtYLastBit{1u};

// The squared distance of a voxel to the edge: a type of its own, as it and
// the radius would swap unnoticed (FN-16).
struct SquaredDistance {
  uint8_t value;
};

/*
 * A voxel lies on the arc of radius r where its distance d to the edge
 * rounds to r: (r - 1/2)^2 <= d^2 < (r + 1/2)^2, which for an integer d^2 is
 * r^2 - r < d^2 <= r^2 + r. At radius 0 the inner bound is none, as d is not
 * negative, and the arc the edge's column alone. One arc ends where the next
 * begins, so each voxel lies on one arc alone.
 */
bool IsOnTheArc(SquaredDistance distance, uint8_t radius) {
  uint_fast8_t const squared_radius{static_cast<uint_fast8_t>(radius * radius)};
  bool const past_the_inner_bound{(radius == 0u) ||
                                  ((squared_radius - radius) < distance.value)};
  bool const within_the_outer_bound{distance.value <=
                                    (squared_radius + radius)};
  return past_the_inner_bound && within_the_outer_bound;
}

// The farthest voxel from an edge lies on the opposite edge, at a squared
// distance of 7^2 + 7^2.
constexpr uint8_t kFarthestSquared{2u * kLastCoordinate * kLastCoordinate};

// The radius whose arc holds the opposite edge, the last of a wave.
constexpr uint8_t kLastRadius{10u};
static_assert(((kLastRadius * (kLastRadius - 1u)) < kFarthestSquared) &&
                  (kFarthestSquared <= (kLastRadius * (kLastRadius + 1u))),
              "the arc of the last radius holds the opposite edge");
static_assert((kLastRadius * (kLastRadius + 1u)) <=
                  utl::numeric_limits<uint8_t>::Max(),
              "the squares of an arc's bounds within a byte");

// The distance along an axis from the edge at `edge_at_last`, 7 where it
// is, else 0.
uint_fast8_t DistanceAlong(uint_fast8_t coordinate, bool edge_at_last) {
  return edge_at_last ? static_cast<uint_fast8_t>(kLastCoordinate - coordinate)
                      : coordinate;
}

}  // namespace

namespace internal {

Wave NewWave() {
  auto const edge{static_cast<uint8_t>(EffectRandom().Below(kEdges))};
  auto const height{
      static_cast<uint8_t>(EffectRandom().Below(kLedsPerSide) + 1u)};
  return Wave{edge, height, 0u};
}

Wave Spread(Wave wave) {
  if (wave.radius == kLastRadius) {
    return NewWave();
  }
  return Wave{wave.edge, wave.height, static_cast<uint8_t>(wave.radius + 1u)};
}

void DrawWave(Wave wave, Frame& frame) {
  bool const at_x_last{utl::Bit<uint8_t>::ReadBit(wave.edge, kAtXLastBit)};
  bool const at_y_last{utl::Bit<uint8_t>::ReadBit(wave.edge, kAtYLastBit)};
  // The voxels of the wall's column, from layer 0 up to below its height.
  uint8_t const wall{utl::Bit<uint8_t>::ShiftDown(
      kRowLit, static_cast<uint8_t>(kLedsPerSide - wave.height))};
  for (uint_fast8_t y{0u}; y < kLedsPerSide; y++) {
    uint_fast8_t const dy{DistanceAlong(y, at_y_last)};
    for (uint_fast8_t x{0u}; x < kLedsPerSide; x++) {
      uint_fast8_t const dx{DistanceAlong(x, at_x_last)};
      SquaredDistance const distance{
          static_cast<uint8_t>((dx * dx) + (dy * dy))};
      if (IsOnTheArc(distance, wave.radius)) {
        frame.SetVoxelsZ(static_cast<uint8_t>(x), static_cast<uint8_t>(y),
                         wall);
      }
    }
  }
}

}  // namespace internal

SoundWave::SoundWave(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void SoundWave::Step() {
  if (started_) {
    wave_ = internal::Spread(wave_);
  } else {
    wave_ = internal::NewWave();
  }
  started_ = true;
}

void SoundWave::Draw(Frame& frame) const {
  frame.ClearVoxels();
  if (started_) {
    internal::DrawWave(wave_, frame);
  }
}

}  // namespace ledcube
