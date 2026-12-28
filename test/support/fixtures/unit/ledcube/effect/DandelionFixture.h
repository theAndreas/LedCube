// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/DandelionTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_DANDELIONFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_DANDELIONFIXTURE_H_

#include <gtest/gtest.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/Dandelion.h"
#include "ledcube/effect/random.h"
#include "test/support/frames.h"

namespace ledcube {

// Each test seeds the effects with 1, so that it knows their chance.
class DandelionTest : public ::testing::Test {
 protected:
  void SetUp() override { SeedEffects(1u); }
};

// Each voxel a dandelion lights at some time until it is done.
inline Frame SeenUntilDone() {
  Dandelion effect;
  Frame seen;
  while (!effect.IsDone()) {
    Frame frame;
    effect.Draw(frame);
    AddLit(seen, frame);
    effect.Step();
  }
  return seen;
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_DANDELIONFIXTURE_H_
