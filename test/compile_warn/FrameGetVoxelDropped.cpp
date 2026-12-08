// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// The Result of GetVoxel() dropped: a call that reads a voxel and drops it is
// a mistake, which the [[nodiscard]] of utl::Result reports.
//
// Expected: ignoring return

#include "ledcube/Frame.h"

void Case() {
  ledcube::Frame const frame{};
  frame.GetVoxel(3, 4, 7);
}
