// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/point.h"

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {
namespace internal {
namespace {

constexpr uint8_t kX{static_cast<uint8_t>(Axis::kX)};
constexpr uint8_t kY{static_cast<uint8_t>(Axis::kY)};
constexpr uint8_t kZ{static_cast<uint8_t>(Axis::kZ)};

}  // namespace

bool IsLit(Frame const& frame, Point point) {
  return frame.GetVoxelFast(point[kX], point[kY], point[kZ]) != 0u;
}

void Light(Frame& frame, Point point, bool lit) {
  frame.WriteVoxelFast(point[kX], point[kY], point[kZ], lit);
}

}  // namespace internal
}  // namespace ledcube
