// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/UmbrellaTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_UMBRELLAFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_UMBRELLAFIXTURE_H_

#include <Utl.h>
#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/edge.h"
#include "test/support/frames.h"

namespace ledcube {

class UmbrellaTest : public ::testing::Test {};

// How far from the axis `frame` lights a voxel, 1 for one of the four columns
// about it to 4 for one on a side face; 0 for a dark frame.
inline uint8_t ReachOf(Frame const& frame) {
  uint8_t reach{0u};
  for (uint8_t y{0u}; y < kLedsPerSide; y++) {
    for (uint8_t x{0u}; x < kLedsPerSide; x++) {
      uint8_t const inside{internal::VoxelsToTheEdge(Voxel{x, y, 0u})};
      if (GlyphColumnAt(frame, x, y) != 0u) {
        reach = utl::Max(reach, static_cast<uint8_t>(4u - inside));
      }
    }
  }
  return reach;
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_UMBRELLAFIXTURE_H_
