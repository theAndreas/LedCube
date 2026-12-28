// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/BlackHoleTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_BLACKHOLEFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_BLACKHOLEFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/BlackHole.h"
#include "ledcube/effect/random.h"

namespace ledcube {

// Each test seeds the effects with 1, so that it knows their chance.
class BlackHoleTest : public ::testing::Test {
 protected:
  void SetUp() override { SeedEffects(1u); }
};

// The four columns in the middle of `frame` alone, where the jets are.
inline Frame MiddleOf(Frame const& frame) {
  Frame middle;
  for (uint8_t y{3u}; y <= 4u; y++) {
    for (uint8_t x{3u}; x <= 4u; x++) {
      middle.SetVoxelsZ(x, y, frame.GetVoxelsZ(x, y));
    }
  }
  return middle;
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_BLACKHOLEFIXTURE_H_
