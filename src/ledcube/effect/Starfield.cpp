// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Starfield.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/math/distance.h"

namespace ledcube {
namespace {

using Settings = internal::StarfieldSettings;

/*
 * Where `star` is seen: its x and y are the y and z it flies to on the front
 * face, its z how far behind that face it is. Its way from the middle shrinks
 * with its distance to the viewer, as kViewer / distance. Rounded; the middle
 * of the cube added first keeps it positive.
 */
Voxel SeenFromTheFront(Voxel star) {
  auto const distance{static_cast<int_fast16_t>(Settings::kViewer + star.z)};
  auto const seen{[distance](uint8_t aim) {
    auto const from_middle{static_cast<int_fast16_t>(
        Settings::kViewer * internal::HalfVoxelsFromCenter(aim))};
    int_fast16_t const from_edge{(kLedsPerSide * distance) + from_middle};
    return static_cast<uint8_t>(from_edge / (2 * distance));
  }};
  return Voxel{star.z, seen(star.x), seen(star.y)};
}

}  // namespace

Starfield::Starfield(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void Starfield::Step() { stars_.Step(); }

void Starfield::Draw(Frame& frame) const {
  frame.ClearVoxels();
  stars_.ForEachInCube([&frame](Voxel const& star) {
    Voxel const seen{SeenFromTheFront(star)};
    frame.SetVoxel(seen.x, seen.y, seen.z);
  });
}

}  // namespace ledcube
