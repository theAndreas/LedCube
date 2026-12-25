// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// A sketch that plays an animation by a Player: docs/effects.md's "Animations"
// with its Blink, and examples/SineWave.

#include <Utl.h>
#include <gtest/gtest.h>
#include <stdint.h>
#include <utl/attributes.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Player.h"
#include "ledcube/effect/SineWave.h"
#include "test/support/board.h"
#include "test/support/fixtures/component/AnimationFixture.h"
#include "test/support/frames.h"

namespace ledcube {
namespace {

/*!
 * Test that docs/effects.md's Blink, played by a Player from loop(), lights and
 * darkens the whole cube in turn.
 *
 * - Before its first step, at 500 ms, the cube is dark.
 * - After it, the whole cube is lit.
 * - After the second, at 1000 ms, the cube is dark again.
 */
TEST_F(AnimationTest, BlinksTheCubeEach500Milliseconds) {
  Board board;
  Start(board);
  Player<Blink> player;
  player.Start<Blink>();
  auto const loop{[&player, &board](uint32_t now) {
    utl::Discard(player.Update(board.cube(), now));
  }};

  board.Run(250u, loop);
  Frame const before{SeenOverARefresh(board, loop)};
  board.Run(500u, loop);
  Frame const after_one{SeenOverARefresh(board, loop)};
  board.Run(500u, loop);
  Frame const after_two{SeenOverARefresh(board, loop)};

  EXPECT_EQ(CountLit(before), 0u);
  EXPECT_EQ(CountLit(after_one), 512u);
  EXPECT_EQ(CountLit(after_two), 0u);
}

/*!
 * Test that examples/SineWave, its wave played by a Player from loop(),
 * lights a voxel in each column, which moves on.
 *
 * - Each column lights a voxel, one or, as the wave moves on in a refresh,
 *   two.
 * - Half a wave later, 512 ms, the cube shows another picture.
 */
TEST_F(AnimationTest, ShowsTheSineWaveAsAVoxelInEachColumnThatMoves) {
  Board board;
  Start(board);
  Player<SineWave> player;
  player.Start<SineWave>();
  auto const loop{[&player, &board](uint32_t now) {
    utl::Discard(player.Update(board.cube(), now));
  }};

  board.Run(100u, loop);
  Frame const seen{SeenOverARefresh(board, loop)};
  board.Run(512u - Board::kMillisecondsPerRefresh, loop);
  Frame const half_a_wave_later{SeenOverARefresh(board, loop)};

  EXPECT_EQ(CountColumnsLighting(seen, 1u, 2u), 64u);
  EXPECT_GT(CountDiffering(seen, half_a_wave_later), 0u);
}

}  // namespace
}  // namespace ledcube
