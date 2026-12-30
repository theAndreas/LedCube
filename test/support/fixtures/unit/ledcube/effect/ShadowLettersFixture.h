// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/ShadowLettersTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_SHADOWLETTERSFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_SHADOWLETTERSFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/graphics/point.h"
#include "test/support/frames.h"

namespace ledcube {

class ShadowLettersTest : public ::testing::Test {};

/*
 * The shadow of all the voxels of `frame` along `axis`, as a picture: across
 * and up it the two axes that follow in the order x, y, z, x, so that along x
 * it is what the front shows. '#' stands for a voxel lit and '.' for one dark.
 */
inline FacePicture ShadowAlong(Axis axis, Frame const& frame) {
  Frame shadow;
  for (uint16_t i{0u}; i < 512u; i++) {
    internal::PlaneVoxel const voxel{static_cast<uint8_t>(i % 8u),
                                     static_cast<uint8_t>((i / 8u) % 8u)};
    auto const depth{static_cast<uint8_t>(i / 64u)};
    if (internal::IsLit(frame, internal::ToCube(axis, voxel, depth))) {
      shadow.SetVoxel(0u, voxel.u, voxel.v);
    }
  }
  return FrontFaceOf(shadow);
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_SHADOWLETTERSFIXTURE_H_
