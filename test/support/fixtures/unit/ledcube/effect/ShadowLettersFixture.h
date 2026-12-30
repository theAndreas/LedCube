// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/ShadowLettersTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_SHADOWLETTERSFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_SHADOWLETTERSFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "test/support/frames.h"

namespace ledcube {

class ShadowLettersTest : public ::testing::Test {};

// What `frame` shows from the front, x 0, as the shadow of all its voxels: the
// top layer first, y 0 at the left, '#' for a voxel lit and '.' for one dark.
inline FacePicture ShadowFromTheFront(Frame const& frame) {
  Frame shadow;
  for (uint8_t z{0u}; z < kLedsPerSide; z++) {
    for (uint8_t y{0u}; y < kLedsPerSide; y++) {
      bool const is_lit{frame.GetVoxelsX(y, z) != 0u};
      shadow.WriteVoxel(0u, y, z, is_lit);
    }
  }
  return FrontFaceOf(shadow);
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_SHADOWLETTERSFIXTURE_H_
