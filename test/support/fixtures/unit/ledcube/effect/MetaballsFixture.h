// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/MetaballsTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_METABALLSFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_METABALLSFIXTURE_H_

#include "ledcube/graphics/point.h"

namespace ledcube {

// Two centers 4.5 voxels apart on a line along x through the middle, and three
// in corners, beyond the range of the voxels between the two.
constexpr internal::Point kLeft{{5u, 14u, 14u}};
constexpr internal::Point kRight{{23u, 14u, 14u}};
constexpr internal::Point kBottomCorner{{28u, 0u, 0u}};
constexpr internal::Point kTopCorner{{0u, 28u, 28u}};
constexpr internal::Point kFarCorner{{28u, 28u, 28u}};

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_METABALLSFIXTURE_H_
