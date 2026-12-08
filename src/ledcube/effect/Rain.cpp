// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Rain.h"

#include "ledcube/Frame.h"

namespace ledcube {

void Rain::Step() { drops_.Step(); }

void Rain::Draw(Frame& frame) const {
  frame.ClearVoxels();
  drops_.ForEachInCube([&frame](Voxel const& drop) {
    frame.SetVoxelFast(drop.x, drop.y, drop.z);
  });
}

}  // namespace ledcube
