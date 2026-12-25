// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Metaballs.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/bit.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/motion.h"
#include "ledcube/graphics/point.h"
#include "ledcube/math/sine.h"

namespace ledcube {
namespace {

using Settings = internal::MetaballsSettings;

// The middle of the cube, 3.5, in quarters of a voxel.
constexpr uint8_t kMiddle{(kLastCoordinate * internal::kQuartersPerVoxel) / 2u};
static_assert(Settings::kReach <= kMiddle, "a center stays within the cube");

// How far a swing of a ball is ahead of that of the ball before it, a third,
// and of its own along the axis before, an eighth.
constexpr uint8_t kBetweenBalls{85u};
constexpr uint8_t kBetweenAxes{32u};

// Refused by the compiler where it does not fit the byte.
constexpr uint8_t kSquaredRange{Settings::kRange * Settings::kRange};

// A field in 256ths, so that those of all the balls fit 16 bits in a sum.
constexpr uint16_t kFieldParts{256u};
static_assert(Settings::kThreshold > 0u, "a voxel out of every range is dark");
static_assert(Settings::kThreshold <
                  ((uint32_t{kSquaredRange} * kSquaredRange) / kFieldParts),
              "a ball alone is seen");

// The place of a ball's center along an axis at `phase` of its swing.
uint8_t SwungTo(uint8_t phase) {
  return static_cast<uint8_t>(
      internal::Swung(kMiddle, Settings::kReach, Sine(phase)));
}

// The square of the way from `center` to the voxel at `coordinate` along an
// axis, in quarters of a voxel, at most 28 * 28.
int_fast16_t SquaredFrom(uint8_t center, uint_fast8_t coordinate) {
  auto const way{(internal::kQuartersPerVoxel * coordinate) - center};
  return static_cast<int_fast16_t>(way * way);
}

/*
 * The field of a ball where `left` is its range squared less the squared
 * distance to its center: the square of that, which falls off smoothly to 0 at
 * the range and takes no division.
 */
uint8_t FieldAt(int_fast16_t left) {
  if (left <= 0) {
    return 0u;
  }
  auto const strength{static_cast<uint16_t>(left)};
  return static_cast<uint8_t>((strength * strength) / kFieldParts);
}

// The row of voxels along x through `start`, as Frame::SetVoxelsX() takes it.
uint8_t RowThrough(Voxel start, internal::MetaballCenters const& centers) {
  // What y and z leave of each ball's range squared, the same along the row.
  utl::array<int_fast16_t, internal::kMetaballs> left{};
  for (uint_fast8_t ball{0u}; ball < internal::kMetaballs; ball++) {
    internal::Point const& center{centers[ball]};
    auto const squared{SquaredFrom(center[1u], start.y) +
                       SquaredFrom(center[2u], start.z)};
    left[ball] = static_cast<int_fast16_t>(kSquaredRange - squared);
  }
  uint8_t row{0u};
  for (uint_fast8_t x{0u}; x < kLedsPerSide; x++) {
    uint_fast16_t field{0u};
    for (uint_fast8_t ball{0u}; ball < internal::kMetaballs; ball++) {
      auto const squared{SquaredFrom(centers[ball][0u], x)};
      field += FieldAt(static_cast<int_fast16_t>(left[ball] - squared));
    }
    row = utl::Bit<uint8_t>::WriteBit(row, static_cast<uint8_t>(x),
                                      field >= Settings::kThreshold);
  }
  return row;
}

}  // namespace

namespace internal {

void DrawMetaballs(Frame& frame, MetaballCenters const& centers) {
  for (uint8_t z{0u}; z < kLedsPerSide; z++) {
    for (uint8_t y{0u}; y < kLedsPerSide; y++) {
      frame.SetVoxelsX(y, z, RowThrough(Voxel{0u, y, z}, centers));
    }
  }
}

}  // namespace internal

Metaballs::Metaballs(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void Metaballs::Step() {
  phase_ = static_cast<uint8_t>(phase_ + Settings::kPhasePerStep);
}

void Metaballs::Draw(Frame& frame) const {
  internal::MetaballCenters centers{};
  for (uint_fast8_t ball{0u}; ball < internal::kMetaballs; ball++) {
    for (uint_fast8_t axis{0u}; axis < internal::kAxes; axis++) {
      // Once, twice or three times a round, each ball in another order.
      auto const swings{1 + ((ball + axis) % internal::kAxes)};
      auto const ahead{(ball * kBetweenBalls) + (axis * kBetweenAxes)};
      centers[ball][axis] =
          SwungTo(static_cast<uint8_t>((phase_ * swings) + ahead));
    }
  }
  internal::DrawMetaballs(frame, centers);
}

}  // namespace ledcube
