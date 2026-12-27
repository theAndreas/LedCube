// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/SnakesTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_SNAKESFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_SNAKESFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/Snake.h"
#include "ledcube/effect/Snakes.h"
#include "ledcube/effect/random.h"
#include "test/support/frames.h"

namespace ledcube {

// Each test seeds the effects with 1, so that it knows their chance.
class SnakesTest : public ::testing::Test {
 protected:
  void SetUp() override { SeedEffects(1u); }
};

// A pack whose first snake has curled up around its head in the corner at
// 0, 0, 0, the others far away in theirs.
inline internal::SnakePack WithTheFirstCurledUp() {
  internal::SnakePack snakes{internal::SnakesInTheirCorners()};
  snakes[0u].body = internal::SnakeBody{{{0u, 0u, 0u},
                                         {1u, 0u, 0u},
                                         {1u, 1u, 0u},
                                         {0u, 1u, 0u},
                                         {0u, 1u, 1u},
                                         {0u, 0u, 1u},
                                         {1u, 0u, 1u},
                                         {2u, 0u, 1u}}};
  return snakes;
}

// Whether two snakes of `snakes` lie on the same voxel.
inline bool DoCross(internal::SnakePack const& snakes) {
  Frame all;
  uint16_t voxels{0u};
  for (internal::CrawlingSnake const& snake : snakes) {
    Frame alone;
    internal::DrawSnake(alone, snake.body);
    voxels = static_cast<uint16_t>(voxels + CountLit(alone));
    AddLit(all, alone);
  }
  return CountLit(all) != voxels;
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_SNAKESFIXTURE_H_
