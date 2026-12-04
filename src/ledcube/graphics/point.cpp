// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/graphics/point.h"

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {
namespace internal {
namespace {

constexpr uint8_t kX{static_cast<uint8_t>(Axis::kX)};
constexpr uint8_t kY{static_cast<uint8_t>(Axis::kY)};
constexpr uint8_t kZ{static_cast<uint8_t>(Axis::kZ)};

// The axis after `axis` in the order x, y, z, x, by a comparison: the AVR
// computes a % in a call of a division, some 200 cycles.
constexpr uint8_t NextAxis(uint8_t axis) {
  return ((axis + 1u) < kAxes) ? static_cast<uint8_t>(axis + 1u) : uint8_t{0u};
}

}  // namespace

bool IsLit(Frame const& frame, Point point) {
  return frame.GetVoxelFast(point[kX], point[kY], point[kZ]) != 0u;
}

void Light(Frame& frame, Point point, bool lit) {
  frame.WriteVoxelFast(point[kX], point[kY], point[kZ], lit);
}

Point ToCube(Axis axis, PlaneVoxel voxel, uint8_t depth) {
  uint8_t const across{static_cast<uint8_t>(axis)};
  uint8_t const first{NextAxis(across)};
  Point point{};
  point[across] = depth;
  point[first] = voxel.u;
  point[NextAxis(first)] = voxel.v;
  return point;
}

}  // namespace internal
}  // namespace ledcube
