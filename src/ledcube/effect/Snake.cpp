// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Snake.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/random.h"
#include "ledcube/graphics/point.h"

namespace ledcube {
namespace {

using Settings = internal::SnakeSettings;

constexpr uint8_t kWaysPerAxis{2u};
constexpr uint8_t kWays{internal::kAxes * kWaysPerAxis};

constexpr uint8_t WayAfter(uint8_t way) {
  return ((way + 1u) < kWays) ? static_cast<uint8_t>(way + 1u) : uint8_t{0u};
}

constexpr bool IsSame(Voxel a, Voxel b) {
  return (a.x == b.x) && (a.y == b.y) && (a.z == b.z);
}

}  // namespace

namespace internal {

Voxel NextOn(uint8_t way, Voxel from) {
  Point point{PointOf(from)};
  uint8_t& coordinate{point[way / kWaysPerAxis]};
  bool const upward{(way % kWaysPerAxis) == 0u};
  coordinate =
      static_cast<uint8_t>(upward ? (coordinate + 1u) : (coordinate - 1u));
  return Voxel{point[0u], point[1u], point[2u]};
}

bool IsFree(SnakeBody const& body, Voxel voxel) {
  if (!IsInside(voxel)) {
    return false;
  }
  for (uint_fast8_t i{0u}; i < (Settings::kLength - 1u); i++) {
    if (IsSame(body[i], voxel)) {
      return false;
    }
  }
  return true;
}

uint8_t FreeWayFrom(uint8_t way, SnakeBody const& body) {
  uint8_t tried{way};
  for (uint_fast8_t i{0u}; i < kWays; i++) {
    if (IsFree(body, NextOn(tried, body[0u]))) {
      return tried;
    }
    tried = WayAfter(tried);
  }
  return way;
}

SnakeBody MovedOn(uint8_t way, SnakeBody const& body) {
  SnakeBody moved{body};
  for (uint_fast8_t i{1u}; i < Settings::kLength; i++) {
    moved[i] = body[i - 1u];
  }
  Voxel const ahead{NextOn(way, body[0u])};
  if (IsFree(body, ahead)) {
    moved[0u] = ahead;
  }
  return moved;
}

}  // namespace internal

Snake::Snake(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void Snake::Step() {
  bool const turns{internal::EffectRandom().Below(Settings::kTurnsOneIn) == 0u};
  if (turns || !internal::IsFree(body_, internal::NextOn(way_, body_[0u]))) {
    auto const way{static_cast<uint8_t>(internal::EffectRandom().Below(kWays))};
    way_ = internal::FreeWayFrom(way, body_);
  }
  body_ = internal::MovedOn(way_, body_);
}

void Snake::Draw(Frame& frame) const {
  frame.ClearVoxels();
  for (Voxel const& voxel : body_) {
    frame.SetVoxel(voxel.x, voxel.y, voxel.z);
  }
}

}  // namespace ledcube
