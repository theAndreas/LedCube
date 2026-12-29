// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/InchwormTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_INCHWORMFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_INCHWORMFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/way.h"
#include "test/support/frames.h"

namespace ledcube {

class InchwormTest : public ::testing::Test {};

// The voxels `frame` lights more than 2 voxels away from each side face.
inline uint8_t CountLitOffTheEdge(Frame const& frame) {
  uint8_t lit{0u};
  for (uint8_t z{0u}; z < kLedsPerSide; z++) {
    for (uint8_t y{2u}; y <= 5u; y++) {
      for (uint8_t x{2u}; x <= 5u; x++) {
        lit = static_cast<uint8_t>(lit + frame.GetVoxel(x, y, z));
      }
    }
  }
  return lit;
}

// Whether `frame` lights voxels and all of them hang together by their faces.
inline bool HangsTogether(Frame const& frame) {
  constexpr uint16_t kVoxels{512u};
  Frame reached;
  uint16_t count{0u};
  bool grows{true};
  while (grows) {
    grows = false;
    for (uint16_t i{0u}; i < kVoxels; i++) {
      Voxel const voxel{static_cast<uint8_t>(i % 8u),
                        static_cast<uint8_t>((i / 8u) % 8u),
                        static_cast<uint8_t>(i / 64u)};
      bool const is_open{(frame.GetVoxel(voxel.x, voxel.y, voxel.z) != 0u) &&
                         (reached.GetVoxel(voxel.x, voxel.y, voxel.z) == 0u)};
      bool const is_beside{(count == 0u) ||
                           (internal::LitBeside(reached, voxel) != 0u)};
      if (is_open && is_beside) {
        reached.SetVoxel(voxel.x, voxel.y, voxel.z);
        count++;
        grows = true;
      }
    }
  }
  return (count != 0u) && (count == CountLit(frame));
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_INCHWORMFIXTURE_H_
