// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Atom.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/small_cube.h"
#include "ledcube/graphics/point.h"
#include "ledcube/math/sine.h"

namespace ledcube {
namespace {

using Settings = internal::AtomSettings;

// A third of a turn, rounded.
constexpr uint8_t kThird{85u};
// The corner of the nucleus, and the plane of an orbit, beside the middle.
constexpr uint8_t kMiddle{kLastCoordinate / 2u};

// Lights the voxel at `angle` of the orbit across `axis`.
void DrawOnOrbit(Frame& frame, Axis axis, uint8_t angle) {
  internal::PlaneVoxel const place{ToCoordinate(Cosine(angle)),
                                   ToCoordinate(Sine(angle))};
  internal::Light(frame, internal::ToCube(axis, place, kMiddle), true);
}

}  // namespace

Atom::Atom(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void Atom::Step() {
  angle_ = static_cast<uint8_t>(angle_ + Settings::kAnglePerStep);
}

void Atom::Draw(Frame& frame) const {
  frame.ClearVoxels();
  internal::DrawSmallCube(frame, Voxel{kMiddle, kMiddle, kMiddle});
  for (uint_fast8_t electron{0u}; electron < internal::kAxes; electron++) {
    auto const axis{static_cast<Axis>(electron)};
    auto const angle{static_cast<uint8_t>(angle_ + (electron * kThird))};
    DrawOnOrbit(frame, axis, angle);
    DrawOnOrbit(frame, axis, static_cast<uint8_t>(angle - Settings::kTail));
  }
}

}  // namespace ledcube
