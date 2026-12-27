// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Snake.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/random.h"
#include "ledcube/effect/way.h"

namespace ledcube {
namespace {

using Settings = internal::SnakeSettings;

constexpr bool IsSame(Voxel a, Voxel b) {
  return (a.x == b.x) && (a.y == b.y) && (a.z == b.z);
}

}  // namespace

namespace internal {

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
  uint8_t const free_way{FirstFreeWay(
      way, body[0u], [&body](Voxel voxel) { return IsFree(body, voxel); })};
  return (free_way < kWays) ? free_way : way;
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
    auto const way{
        static_cast<uint8_t>(internal::EffectRandom().Below(internal::kWays))};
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
