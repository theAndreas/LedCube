// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// A sketch that plays the effects that are never done, for whether they are.
// EndlessEffectsLightTest.cpp has what they light, as clang-tidy takes long.

#include <gtest/gtest.h>

#include "ledcube/animation/Player.h"
#include "test/support/board.h"
#include "test/support/each_effect.h"
#include "test/support/fixtures/component/EndlessEffectsFixture.h"

namespace ledcube {
namespace {

TYPED_TEST_SUITE(EndlessEffectsTest, EndlessEffects);

/*!
 * Test that each effect the table says is never done is not, neither when
 * compiling nor after it has played.
 *
 * - Its IsDone() is false when compiling, whatever it has played.
 * - A Player of it is not done after a second.
 */
TYPED_TEST(EndlessEffectsTest, IsNeverDone) {
  static_assert(!TypeParam::IsDone(), "an endless effect is never done");
  Board board;
  this->Start(board);
  Player<TypeParam> player;
  player.template Start<TypeParam>();

  this->Play(board, player, 1000u);

  EXPECT_FALSE(player.IsDone());
}

}  // namespace
}  // namespace ledcube
