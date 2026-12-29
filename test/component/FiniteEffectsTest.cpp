// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// A sketch that plays the effects that are done after a time docs/effects.md
// gives.

#include <gtest/gtest.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Player.h"
#include "test/support/board.h"
#include "test/support/each_effect.h"
#include "test/support/fixtures/component/FiniteEffectsFixture.h"
#include "test/support/frames.h"

namespace ledcube {
namespace {

TYPED_TEST_SUITE(FiniteEffectsTest, FiniteEffects);

/*!
 * Test that each effect the table gives a time, started by a Player, lights a
 * voxel of the cube in a refresh of its first second.
 */
TYPED_TEST(FiniteEffectsTest, LightsTheCubeWithinASecond) {
  Board board;

  Frame const seen{
      this->template SeenInTheFirstSecond<typename TypeParam::Effect>(board)};

  EXPECT_GT(CountLit(seen), 0u);
}

/*!
 * Test that each effect the table gives a time is done after that time.
 *
 * - 50 ms before it, the Player's effect is not done.
 * - 50 ms after it, it is.
 */
TYPED_TEST(FiniteEffectsTest, IsDoneAfterTheTimeTheDocumentationGives) {
  using Effect = typename TypeParam::Effect;
  Board board;
  this->Start(board);
  Player<Effect> player;
  player.template Start<Effect>();

  this->Play(board, player, TypeParam::kDoneAfter - 50u);
  bool const done_before{player.IsDone()};
  this->Play(board, player, 100u);

  EXPECT_FALSE(done_before);
  EXPECT_TRUE(player.IsDone());
}

}  // namespace
}  // namespace ledcube
