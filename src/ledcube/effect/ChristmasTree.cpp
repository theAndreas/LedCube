// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/ChristmasTree.h"

#include <Utl.h>
#include <avr/pgmspace.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/flash_span.h>

#include "ledcube/Frame.h"
#include "ledcube/graphics/draw.h"
#include "ledcube/math/sine.h"

namespace ledcube {
namespace {

using Settings = internal::ChristmasTreeSettings;

constexpr uint8_t kLights{8u};
constexpr uint8_t kAngleBetweenLights{(2u * kHalfTurn) / kLights};
// One light in four is dark, and the star at one step in four.
constexpr uint8_t kDarkOneIn{4u};
// The columns of the trunk and of the star, beside the axis.
constexpr uint8_t kFirst{3u};
constexpr uint8_t kLast{4u};
// The diameters of the layers above the trunk, from the bottom.
constexpr utl::array<uint8_t, 6> kDiameters PROGMEM{{7u, 5u, 5u, 3u, 3u, 1u}};

// Lights the four voxels about the axis in layer `z`.
void DrawMiddle(Frame& frame, uint8_t z) {
  // Cannot fail: both corners lie within the cube, and the style is named.
  DrawBox(frame, Voxel{kFirst, kFirst, z}, Voxel{kLast, kLast, z},
          BoxStyle::kFilled);
}

// Lights the lights of layer `z`, on a circle of `diameter`, that are not dark
// at `step`.
void DrawLights(Frame& frame, uint8_t z, uint8_t step) {
  uint8_t const diameter{utl::flash_span<uint8_t>{kDiameters}[z - 1u]};
  auto const shift{static_cast<uint8_t>(z + step)};
  for (uint_fast8_t light{0u}; light < kLights; light++) {
    bool const dark{((light + shift) % kDarkOneIn) == 0u};
    if (!dark) {
      auto const turned{static_cast<uint8_t>(step * Settings::kAnglePerStep)};
      auto const angle{
          static_cast<uint8_t>(turned + (light * kAngleBetweenLights))};
      frame.SetVoxel(ToCoordinateOnACircle(Cosine(angle), diameter),
                     ToCoordinateOnACircle(Sine(angle), diameter), z);
    }
  }
}

}  // namespace

ChristmasTree::ChristmasTree(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void ChristmasTree::Step() { step_++; }

void ChristmasTree::Draw(Frame& frame) const {
  frame.ClearVoxels();
  DrawMiddle(frame, 0u);
  for (uint_fast8_t z{1u}; z < kLastCoordinate; z++) {
    DrawLights(frame, static_cast<uint8_t>(z), step_);
  }
  bool const star{(step_ % kDarkOneIn) != (kDarkOneIn - 1u)};
  if (star) {
    DrawMiddle(frame, kLastCoordinate);
  }
}

}  // namespace ledcube
