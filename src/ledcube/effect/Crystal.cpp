// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Crystal.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/Wanderer.h"
#include "ledcube/effect/random.h"
#include "ledcube/effect/way.h"
#include "ledcube/graphics/point.h"

namespace ledcube {
namespace {

using Settings = internal::CrystalSettings;

constexpr uint8_t kMiddle{kLedsPerSide / 2u};
constexpr uint32_t kFacesPerAxis{2u};

uint8_t DrawnBelow(uint32_t bound) {
  return static_cast<uint8_t>(internal::EffectRandom().Below(bound));
}

}  // namespace

namespace internal {

Voxel VoxelOnAFace() {
  Point point{};
  for (uint8_t& coordinate : point) {
    coordinate = DrawnBelow(kLedsPerSide);
  }
  uint8_t const across{DrawnBelow(kAxes)};
  bool const far{DrawnBelow(kFacesPerAxis) == 1u};
  point[across] = far ? kLastCoordinate : uint8_t{0u};
  return Voxel{point[0u], point[1u], point[2u]};
}

}  // namespace internal

Crystal::Crystal(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void Crystal::Begin() {
  crystal_.SetVoxel(kMiddle, kMiddle, kMiddle);
  voxels_ = 1u;
  for (internal::Wanderer& point : points_) {
    point = internal::Wanderer{internal::VoxelOnAFace()};
  }
}

void Crystal::MoveOn(internal::Wanderer& point) {
  point.Step(kLastCoordinate);
  Voxel const place{point.place()};
  if (internal::LitBeside(crystal_, place) == 0u) {
    return;
  }
  // One that came in on a voxel of the crystal adds none.
  bool const is_new{crystal_.GetVoxel(place.x, place.y, place.z) == 0u};
  voxels_ = static_cast<uint8_t>(voxels_ + (is_new ? 1u : 0u));
  crystal_.SetVoxel(place.x, place.y, place.z);
  point = internal::Wanderer{internal::VoxelOnAFace()};
}

void Crystal::Step() {
  if (IsDone()) {
    return;
  }
  if (voxels_ == 0u) {
    Begin();
  } else if (voxels_ >= Settings::kVoxels) {
    rested_++;
  } else {
    for (internal::Wanderer& point : points_) {
      MoveOn(point);
    }
  }
}

void Crystal::Draw(Frame& frame) const {
  frame = crystal_;
  bool const grows{(voxels_ > 0u) && (voxels_ < Settings::kVoxels)};
  if (!grows) {
    return;
  }
  for (internal::Wanderer const& point : points_) {
    Voxel const place{point.place()};
    frame.SetVoxel(place.x, place.y, place.z);
  }
}

}  // namespace ledcube
