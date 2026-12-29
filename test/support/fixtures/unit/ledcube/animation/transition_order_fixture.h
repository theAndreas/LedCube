// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/animation/transition_order_test.cpp
// share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_ANIMATION_TRANSITION_ORDER_FIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_ANIMATION_TRANSITION_ORDER_FIXTURE_H_

#include <stddef.h>
#include <stdint.h>

#include <set>

#include "ledcube/Frame.h"
#include "ledcube/animation/Transition.h"
#include "ledcube/animation/transition_order.h"

namespace ledcube::internal {

// How many units `transition` puts the voxels of the cube in; 0 if it puts one
// beyond their number.
inline size_t CountUnitsUsed(Transition transition) {
  std::set<uint16_t> units;
  for (uint8_t z{0u}; z < kLedsPerSide; z++) {
    for (uint8_t y{0u}; y < kLedsPerSide; y++) {
      for (uint8_t x{0u}; x < kLedsPerSide; x++) {
        units.insert(UnitOf(transition, Voxel{x, y, z}));
      }
    }
  }
  bool const is_beyond{*units.rbegin() >= UnitsOf(transition)};
  return is_beyond ? 0u : units.size();
}

}  // namespace ledcube::internal

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_ANIMATION_TRANSITION_ORDER_FIXTURE_H_
