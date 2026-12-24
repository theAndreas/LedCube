// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/UnfoldingVoxel.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/progress.h"
#include "ledcube/graphics/draw.h"

namespace ledcube {
namespace {

// It is drawn out along one axis after the other, across the cube each.
constexpr internal::Movement kAlongX{0u, kLastCoordinate};
constexpr internal::Movement kAlongY{kLastCoordinate, kLastCoordinate};
constexpr internal::Movement kAlongZ{2u * kLastCoordinate, kLastCoordinate};

}  // namespace

UnfoldingVoxel::UnfoldingVoxel(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void UnfoldingVoxel::Step() {
  if (!done_) {
    done_ = position_.Step();
  }
}

void UnfoldingVoxel::Draw(Frame& frame) const {
  frame.ClearVoxels();
  uint8_t const drawn_out{position_.position()};
  Voxel const opposite{internal::StepsInto(drawn_out, kAlongX),
                       internal::StepsInto(drawn_out, kAlongY),
                       internal::StepsInto(drawn_out, kAlongZ)};
  // Cannot fail: both corners lie within the cube, and the style is named.
  DrawBox(frame, Voxel{0u, 0u, 0u}, opposite, BoxStyle::kFilled);
}

}  // namespace ledcube
