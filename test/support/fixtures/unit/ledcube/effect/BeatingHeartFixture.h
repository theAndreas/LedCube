// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/BeatingHeartTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_BEATINGHEARTFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_BEATINGHEARTFIXTURE_H_

#include <Utl.h>
#include <stdint.h>
#include <utl/bit.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/BeatingHeart.h"
#include "test/support/frames.h"

namespace ledcube {

// The steps of a double beat at which the heart is large, step s as bit s.
inline uint16_t LargeStepsOfADoubleBeat() {
  uint16_t large{0u};
  for (uint8_t step{0u}; step < internal::kStepsPerHeartbeat; step++) {
    large =
        utl::Bit<uint16_t>::WriteBit(large, step, internal::IsHeartLarge(step));
  }
  return large;
}

// What is seen of `frame` from the front, however deep it lies: '#' where a
// voxel of the row along x is lit.
inline FacePicture SeenFromTheFront(Frame const& frame) {
  Frame flat;
  for (uint8_t z{0u}; z < kLedsPerSide; z++) {
    for (uint8_t y{0u}; y < kLedsPerSide; y++) {
      flat.WriteVoxel(0u, y, z, frame.GetVoxelsX(y, z) != 0u);
    }
  }
  return FrontFaceOf(flat);
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_BEATINGHEARTFIXTURE_H_
