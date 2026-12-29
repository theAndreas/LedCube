// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// A sketch that plays the effects that are never done, for what they light.

#include <gtest/gtest.h>

#include "ledcube/Frame.h"
#include "test/support/board.h"
#include "test/support/each_effect.h"
#include "test/support/fixtures/component/EndlessEffectsLightFixture.h"
#include "test/support/frames.h"

namespace ledcube {
namespace {

TYPED_TEST_SUITE(EndlessEffectsLightTest, EndlessEffects);

/*!
 * Test that each effect the table says is never done, started by a Player,
 * lights a voxel of the cube in a refresh of its first second.
 */
TYPED_TEST(EndlessEffectsLightTest, LightsTheCubeWithinASecond) {
  Board board;

  Frame const seen{this->template SeenInTheFirstSecond<TypeParam>(board)};

  EXPECT_GT(CountLit(seen), 0u);
}

}  // namespace
}  // namespace ledcube
