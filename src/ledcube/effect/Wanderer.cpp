// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Wanderer.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/utility.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/random.h"
#include "ledcube/graphics/point.h"

namespace ledcube {
namespace internal {
namespace {

constexpr uint32_t kTurnsOneIn{4u};
constexpr uint32_t kDirections{2u};

}  // namespace

void Wanderer::Step(uint8_t last) {
  if (EffectRandom().Below(kTurnsOneIn) == 0u) {
    axis_ = static_cast<uint8_t>(EffectRandom().Below(kAxes));
    upward_ = EffectRandom().Below(kDirections) == 0u;
  }
  uint8_t& coordinate{place_[axis_]};
  bool const at_a_wall{coordinate == (upward_ ? last : uint8_t{0u})};
  if (at_a_wall) {
    upward_ = !upward_;
  }
  coordinate =
      static_cast<uint8_t>(upward_ ? (coordinate + 1u) : (coordinate - 1u));
}

Voxel Wanderer::place() const {
  return Voxel{place_[utl::to_underlying(Axis::kX)],
               place_[utl::to_underlying(Axis::kY)],
               place_[utl::to_underlying(Axis::kZ)]};
}

}  // namespace internal
}  // namespace ledcube
