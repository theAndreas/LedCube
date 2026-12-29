// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Saturn.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/math/distance.h"
#include "ledcube/math/sine.h"

namespace ledcube {
namespace {

using Settings = internal::SaturnSettings;

// In squared half voxels from the center: the planet's surface, and where the
// ring begins and ends.
constexpr uint8_t kPlanet{19u};
constexpr uint8_t kStartOfTheRing{35u};
constexpr uint8_t kEndOfTheRing{59u};

// The ring is as thick as a voxel: as far as half of one to either side of its
// plane, in half voxels times the peak of a wave.
constexpr int16_t kHalfThickness{internal::kWavePeak};

// The way straight up from the ring, its parts times the peak of a wave.
struct Upward {
  int8_t x;
  int8_t y;
  int8_t z;
};

Upward UpwardAt(uint8_t angle) {
  int16_t const aside{Sine(Settings::kTilt)};
  return Upward{
      static_cast<int8_t>((aside * Cosine(angle)) / internal::kWavePeak),
      static_cast<int8_t>((aside * Sine(angle)) / internal::kWavePeak),
      Cosine(Settings::kTilt)};
}

// Whether `voxel` lies in the plane of a ring whose way up is `up`.
bool IsInThePlane(Voxel voxel, Upward up) {
  // At most 7 half voxels times 127 each: their sum fits 16 bits.
  int16_t const along_x{
      static_cast<int16_t>(internal::HalfVoxelsFromCenter(voxel.x) * up.x)};
  int16_t const along_y{
      static_cast<int16_t>(internal::HalfVoxelsFromCenter(voxel.y) * up.y)};
  int16_t const along_z{
      static_cast<int16_t>(internal::HalfVoxelsFromCenter(voxel.z) * up.z)};
  auto const above{along_x + along_y + along_z};
  return (above >= -kHalfThickness) && (above <= kHalfThickness);
}

// Whether `voxel` is one of the planet, or of a ring whose way up is `up`.
bool IsLit(Voxel voxel, Upward up) {
  uint8_t const distance{SquaredDistanceToCenter(voxel.x, voxel.y, voxel.z)};
  bool const is_planet{distance <= kPlanet};
  bool const is_within{(distance >= kStartOfTheRing) &&
                       (distance <= kEndOfTheRing)};
  return is_planet || (is_within && IsInThePlane(voxel, up));
}

}  // namespace

Saturn::Saturn(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void Saturn::Step() {
  angle_ = static_cast<uint8_t>(angle_ + Settings::kAnglePerStep);
}

void Saturn::Draw(Frame& frame) const {
  Upward const up{UpwardAt(angle_)};
  for (uint8_t z{0u}; z < kLedsPerSide; z++) {
    for (uint8_t y{0u}; y < kLedsPerSide; y++) {
      for (uint8_t x{0u}; x < kLedsPerSide; x++) {
        frame.WriteVoxel(x, y, z, IsLit(Voxel{x, y, z}, up));
      }
    }
  }
}

}  // namespace ledcube
