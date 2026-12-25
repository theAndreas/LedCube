// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/WiringCheckTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_WIRINGCHECKFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_WIRINGCHECKFIXTURE_H_

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/WiringCheck.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {

// What a check draws on a dark frame after `steps` steps.
inline Frame CheckAfter(uint16_t steps) {
  WiringCheck check;
  StepBy(check, steps);
  Frame frame;
  check.Draw(frame);
  return frame;
}

/*
 * The voxels that `check` lights alone and that none of its pictures before
 * lit, over `steps` pictures, a step after each: as many as the steps where
 * each picture is a voxel of its own.
 */
inline uint16_t CountNewVoxelsLitAlone(WiringCheck& check, uint16_t steps) {
  Frame seen;
  uint16_t fresh{0u};
  for (uint16_t step{0u}; step < steps; step++) {
    Frame frame;
    check.Draw(frame);
    uint16_t const before{CountLit(seen)};
    for (uint8_t z{0u}; z < kLedsPerSide; z++) {
      for (uint8_t y{0u}; y < kLedsPerSide; y++) {
        for (uint8_t x{0u}; x < kLedsPerSide; x++) {
          if (frame.GetVoxel(x, y, z) != 0u) {
            seen.SetVoxel(x, y, z);
          }
        }
      }
    }
    bool const is_new{CountLit(seen) == (before + 1u)};
    bool const alone{CountLit(frame) == 1u};
    fresh = static_cast<uint16_t>(fresh + ((is_new && alone) ? 1u : 0u));
    check.Step();
  }
  return fresh;
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_WIRINGCHECKFIXTURE_H_
