// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/MeltingCrystalTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_MELTINGCRYSTALFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_MELTINGCRYSTALFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/MeltingCrystal.h"
#include "ledcube/effect/random.h"
#include "test/support/stepping.h"

namespace ledcube {

class MeltingCrystalTest : public ::testing::Test {
 protected:
  // The effect draws from seed 1, whichever test ran before.
  void SetUp() override { SeedEffects(1u); }

  // What it shows `steps` steps after its start from seed 1.
  static Frame SeenFromTheSeed(uint16_t steps) {
    SeedEffects(1u);
    return SeenAfter<MeltingCrystal>(steps);
  }
};

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_MELTINGCRYSTALFIXTURE_H_
