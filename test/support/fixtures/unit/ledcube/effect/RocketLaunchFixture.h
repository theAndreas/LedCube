// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/RocketLaunchTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_ROCKETLAUNCHFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_ROCKETLAUNCHFIXTURE_H_

#include <gtest/gtest.h>

#include "ledcube/effect/random.h"

namespace ledcube {

// Each test seeds the effects with 1, so that it knows their chance.
class RocketLaunchTest : public ::testing::Test {
 protected:
  void SetUp() override { SeedEffects(1u); }
};

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_ROCKETLAUNCHFIXTURE_H_
