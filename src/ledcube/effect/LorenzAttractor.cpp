// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/LorenzAttractor.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/clamp.h>

#include "ledcube/Frame.h"

namespace ledcube {
namespace {

using internal::kLorenzParts;
using internal::LorenzState;
using Settings = internal::LorenzAttractorSettings;

// The numbers of Lorenz's equations: sigma, rho and beta, 8/3.
constexpr int32_t kSigma{10};
constexpr int32_t kRho{28 * kLorenzParts};
constexpr int32_t kBetaNumerator{8};
constexpr int32_t kBetaDenominator{3};

// The steps in a unit of time.
constexpr int32_t kStepsPerTime{64};

// What of the attractor the cube shows along an axis: from where on, and the
// units to a voxel.
struct Range {
  int32_t from;
  int32_t units_per_voxel;
};
constexpr Range kRangeOfX{-20, 5};
constexpr Range kRangeOfY{-28, 7};
constexpr Range kRangeOfZ{2, 6};

uint8_t ToCoordinate(int32_t value, Range const& range) {
  int32_t const from_the_wall{value - (range.from * kLorenzParts)};
  int32_t const voxels{from_the_wall / (range.units_per_voxel * kLorenzParts)};
  return static_cast<uint8_t>(
      utl::Clamp(voxels, int32_t{0}, int32_t{kLastCoordinate}));
}

}  // namespace

namespace internal {

LorenzState Flowed(LorenzState const& state) {
  // The point stays within 32 units along x and y and 64 along z, so that a
  // product of two, in 1024ths squared, fits into 32 bits.
  int32_t const x_speed{kSigma * (state.y - state.x)};
  int32_t const pull{(state.x * (kRho - state.z)) / kLorenzParts};
  int32_t const y_speed{pull - state.y};
  int32_t const lift{(state.x * state.y) / kLorenzParts};
  int32_t const z_speed{lift - ((kBetaNumerator * state.z) / kBetaDenominator)};
  return LorenzState{state.x + (x_speed / kStepsPerTime),
                     state.y + (y_speed / kStepsPerTime),
                     state.z + (z_speed / kStepsPerTime)};
}

Voxel ToVoxel(LorenzState const& state) {
  return Voxel{ToCoordinate(state.y, kRangeOfY),
               ToCoordinate(state.x, kRangeOfX),
               ToCoordinate(state.z, kRangeOfZ)};
}

}  // namespace internal

LorenzAttractor::LorenzAttractor(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void LorenzAttractor::Step() {
  state_ = internal::Flowed(state_);
  trail_[next_] = internal::ToVoxel(state_);
  next_ = static_cast<uint8_t>((next_ + 1u) % Settings::kPoints);
  if (points_ < Settings::kPoints) {
    points_++;
  }
}

void LorenzAttractor::Draw(Frame& frame) const {
  frame.ClearVoxels();
  // Until the ring is full, its points are its first ones.
  for (uint_fast8_t i{0u}; i < points_; i++) {
    Voxel const point{trail_[i]};
    frame.SetVoxel(point.x, point.y, point.z);
  }
}

}  // namespace ledcube
