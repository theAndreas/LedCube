// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/SnakeTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_SNAKEFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_SNAKEFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include <algorithm>

#include "ledcube/Frame.h"
#include "ledcube/effect/Snake.h"
#include "ledcube/effect/random.h"
#include "test/support/frames.h"

namespace ledcube {

// A snake along x in the middle of the cube, its head at x 7 at the wall and
// its tail at x 0.
constexpr internal::SnakeBody kStraight{{{7u, 3u, 3u},
                                         {6u, 3u, 3u},
                                         {5u, 3u, 3u},
                                         {4u, 3u, 3u},
                                         {3u, 3u, 3u},
                                         {2u, 3u, 3u},
                                         {1u, 3u, 3u},
                                         {0u, 3u, 3u}}};

// A snake that has curled up around its head in the corner at 0, 0, 0.
constexpr internal::SnakeBody kCurledUp{{{0u, 0u, 0u},
                                         {1u, 0u, 0u},
                                         {1u, 1u, 0u},
                                         {0u, 1u, 0u},
                                         {0u, 1u, 1u},
                                         {0u, 0u, 1u},
                                         {1u, 0u, 1u},
                                         {2u, 0u, 1u}}};

// A snake that runs in a ring of 2 x 4 voxels, its tail next to its head.
constexpr internal::SnakeBody kRing{{{2u, 2u, 2u},
                                     {3u, 2u, 2u},
                                     {4u, 2u, 2u},
                                     {5u, 2u, 2u},
                                     {5u, 3u, 2u},
                                     {4u, 3u, 2u},
                                     {3u, 3u, 2u},
                                     {2u, 3u, 2u}}};

// What a snake showed over many steps.
struct Seen {
  uint16_t most_lit;
  // The most voxels that changed at a step: the head's new and the tail's old.
  uint16_t most_changed;
  Frame everywhere;
};

inline Seen Watched(Snake& snake, uint16_t steps) {
  Seen seen{};
  Frame before;
  snake.Draw(before);
  for (uint16_t i{0u}; i < steps; i++) {
    snake.Step();
    Frame frame;
    snake.Draw(frame);
    seen.most_lit = std::max(seen.most_lit, CountLit(frame));
    seen.most_changed =
        std::max(seen.most_changed, CountDiffering(before, frame));
    AddLit(seen.everywhere, frame);
    before = frame;
  }
  return seen;
}

// Each test seeds the effects with 1.
class SnakeTest : public ::testing::Test {
 protected:
  void SetUp() override { SeedEffects(1u); }
};

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_SNAKEFIXTURE_H_
