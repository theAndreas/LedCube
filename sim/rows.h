// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// A frame as the bytes the browser reads.

#ifndef LEDCUBE_SIM_ROWS_H_
#define LEDCUBE_SIM_ROWS_H_

#include <stddef.h>
#include <stdint.h>

#include <array>

#include "ledcube/Frame.h"

namespace ledcube::sim {

// The rows along x of a frame, one byte each.
constexpr size_t kRows{static_cast<size_t>(kLedsPerSide) * kLedsPerSide};
using Rows = std::array<uint8_t, kRows>;

// Returns the rows of `frame`: the row at y and z at z * 8 + y, bit x for the
// voxel at x.
Rows ToRows(Frame const& frame);

}  // namespace ledcube::sim

#endif  // LEDCUBE_SIM_ROWS_H_
