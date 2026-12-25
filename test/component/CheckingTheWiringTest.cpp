// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*
 * A sketch that checks the wiring of a cube: docs/wiring.md's "Checking the
 * wiring", as examples/WiringCheck plays it.
 */

#include <gtest/gtest.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Player.h"
#include "ledcube/effect/WiringCheck.h"
#include "test/support/board.h"
#include "test/support/fixtures/component/CheckingTheWiringFixture.h"
#include "test/support/frames.h"

namespace ledcube {
namespace {

/*!
 * Test that the check shows on the cube what docs/wiring.md says, when it
 * says.
 *
 * - Within the first 4 s, the planes across x light each LED.
 * - At 4 s, the plane at y 0 is lit, the first across y.
 * - At 8 s, the bottom layer is lit, the first across z.
 * - At 12 s, the first column, and at 24.8 s, the first LED alone.
 * - At 76 s, the LED at 0, 0, 0, the first of the x axis.
 * - After 80 s, it is done, and the x axis stays lit.
 */
TEST_F(CheckingTheWiringTest, ShowsEachPartAtTheTimeTheDocumentationGives) {
  Board board;
  Start(board);
  Player<WiringCheck> player;
  player.Start<WiringCheck>();

  Frame const planes{PlayAndSee(board, player, 4000u)};
  Frame const plane_across_y{SeeAtStep(board, player, 100u, 40u)};
  Frame const layer{SeeAtStep(board, player, 100u, 80u)};
  Frame const column{SeeAtStep(board, player, 100u, 120u)};
  Frame const voxel{SeeAtStep(board, player, 100u, 248u)};
  Frame const origin{SeeAtStep(board, player, 100u, 760u)};
  Play(board, player, 79950u - board.now());
  bool const done_before{player.IsDone()};
  Play(board, player, 1000u);
  Frame const axis{SeenOverARefresh(board)};

  EXPECT_EQ(CountLit(planes), 512u);
  EXPECT_EQ(CountLitAtY(plane_across_y, 0u), 64u);
  EXPECT_EQ(CountLit(plane_across_y), 64u);
  EXPECT_EQ(CountLitInLayer(layer, 0u), 64u);
  EXPECT_EQ(CountLit(layer), 64u);
  EXPECT_EQ(column.GetVoxelsZ(0u, 0u), 0xFFu);
  EXPECT_EQ(CountLit(column), 8u);
  EXPECT_EQ(voxel.GetVoxel(0u, 0u, 0u), 1u);
  EXPECT_EQ(CountLit(voxel), 1u);
  EXPECT_EQ(origin.GetVoxel(0u, 0u, 0u), 1u);
  EXPECT_EQ(CountLit(origin), 1u);
  EXPECT_FALSE(done_before);
  EXPECT_TRUE(player.IsDone());
  EXPECT_EQ(axis.GetVoxelsX(0u, 0u), 0xFFu);
  EXPECT_EQ(CountLit(axis), 8u);
}

}  // namespace
}  // namespace ledcube
