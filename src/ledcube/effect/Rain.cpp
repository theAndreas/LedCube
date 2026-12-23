// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Rain.h"

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

Rain::Rain(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void Rain::Step() { drops_.Step(); }

void Rain::Draw(Frame& frame) const {
  frame.ClearVoxels();
  drops_.ForEachInCube(
      [&frame](Voxel const& drop) { frame.SetVoxel(drop.x, drop.y, drop.z); });
}

}  // namespace ledcube
