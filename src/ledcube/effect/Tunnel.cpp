// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Tunnel.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/math/sine.h"

namespace ledcube {
namespace {

using Settings = internal::TunnelSettings;

// The steps after which the rings and the sways are both as at the start.
constexpr uint16_t kTurn{2u * kHalfTurn};
constexpr uint16_t kLap{internal::kPlanesPerRing * kTurn};

// A ring along one axis: how far its one side is from the other, and its sway.
struct Swayed {
  uint8_t reach;
  int8_t wave;
};

// The first coordinate of `ring`: in the middle at a wave of 0, at a wall at
// its peaks.
uint8_t FirstOf(Swayed ring) {
  auto const room{static_cast<uint8_t>(kLastCoordinate - ring.reach)};
  uint8_t const middle{ToCoordinateOnACircle(ring.wave, room)};
  return static_cast<uint8_t>(middle - ((ring.reach + 1u) / 2u));
}

// Lights the ring in the plane of `corner`, its corner nearest y 0 and z 0:
// the four sides of a square without its corners.
void DrawRing(Frame& frame, Voxel corner, uint8_t reach) {
  auto const far_y{static_cast<uint8_t>(corner.y + reach)};
  auto const far_z{static_cast<uint8_t>(corner.z + reach)};
  for (uint_fast8_t i{1u}; i < reach; i++) {
    auto const y{static_cast<uint8_t>(corner.y + i)};
    auto const z{static_cast<uint8_t>(corner.z + i)};
    frame.SetVoxel(corner.x, y, corner.z);
    frame.SetVoxel(corner.x, y, far_z);
    frame.SetVoxel(corner.x, corner.y, z);
    frame.SetVoxel(corner.x, far_y, z);
  }
}

}  // namespace

Tunnel::Tunnel(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void Tunnel::Step() { step_ = static_cast<uint16_t>((step_ + 1u) % kLap); }

void Tunnel::Draw(Frame& frame) const {
  auto const sway{static_cast<uint8_t>(step_ * Settings::kSwayPerStep)};
  auto const rise{static_cast<uint8_t>(step_ * Settings::kRisePerStep)};
  auto const passed{static_cast<uint8_t>(step_ % internal::kPlanesPerRing)};
  frame.ClearVoxels();
  for (uint_fast8_t plane{0u}; plane < kLedsPerSide; plane++) {
    auto const x{static_cast<uint8_t>(plane)};
    auto const since_a_ring{static_cast<uint8_t>(x + passed)};
    if ((since_a_ring % internal::kPlanesPerRing) != 0u) {
      continue;
    }
    auto const ahead{static_cast<uint8_t>(x * Settings::kBendPerPlane)};
    uint8_t const reach{internal::TunnelReachAt(x)};
    int8_t const sideways{Sine(static_cast<uint8_t>(sway + ahead))};
    int8_t const upward{Cosine(static_cast<uint8_t>(rise + ahead))};
    uint8_t const y{FirstOf(Swayed{reach, sideways})};
    uint8_t const z{FirstOf(Swayed{reach, upward})};
    DrawRing(frame, Voxel{x, y, z}, reach);
  }
}

}  // namespace ledcube
