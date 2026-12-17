// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*
 * A sketch that draws a frame and has the cube show it: the README's "Using
 * it", "Two frames" and "Errors", and the frame duration of examples/Demo.
 * Its "Hardware SPI" too: these tests, as every component test, run in the
 * variant spi as well, whose cube shifts by the SPI, and the simulator reads
 * what it latches the same way.
 */

#include <Utl.h>
#include <gtest/gtest.h>
#include <stddef.h>
#include <utl/status.h>

#include "ledcube/Error.h"
#include "ledcube/Frame.h"
#include "ledcube/config.h"
#include "test/support/board.h"
#include "test/support/fixtures/component/ShowingAFrameFixture.h"
#include "test/support/frames.h"

#if LEDCUBE_USE_SPI
#include "avr/io.h"
#endif

namespace ledcube {
namespace {

/*!
 * Test that the README's first sketch, which begins and starts the cube,
 * draws the voxel (3, 4, 7) and marks the frame ready, shows that voxel and
 * no other.
 */
TEST_F(ShowingAFrameTest, ShowsTheVoxelTheSketchDrew) {
  Board board;
  Start(board);

  Frame const seen{Show(board, [](Frame& frame) {
    EXPECT_EQ(frame.SetVoxel(3, 4, 7), utl::Status::Ok());
  })};

  EXPECT_EQ(seen.GetVoxelFast(3, 4, 7), 1u);
  EXPECT_EQ(CountLit(seen), 1u);
}

/*!
 * Test that a frame drawn but never marked ready is not shown: the cube
 * keeps showing the dark frame it started with.
 */
TEST_F(ShowingAFrameTest, ShowsNothingOfAFrameNotMarkedReady) {
  Board board;
  Start(board);

  utl::Status const drawn{
      board.cube().Draw([](Frame& frame) { frame.SetVoxels(); })};
  Wait(board, Board::kMillisecondsPerRefresh);
  Frame const seen{SeenOverARefresh(board)};

  EXPECT_EQ(drawn, utl::Status::Ok());
  EXPECT_EQ(CountLit(seen), 0u);
}

/*!
 * Test that a second frame starts as a copy of the one shown: after the
 * first lit (3, 4, 7), the second lights (0, 0, 0) alone, and the cube shows
 * both.
 */
TEST_F(ShowingAFrameTest, DrawsTheNextFrameOnTheOneShown) {
  Board board;
  Start(board);
  Show(board, [](Frame& frame) { frame.SetVoxelFast(3, 4, 7); });

  Frame const seen{
      Show(board, [](Frame& frame) { frame.SetVoxelFast(0, 0, 0); })};

  EXPECT_EQ(seen.GetVoxelFast(3, 4, 7), 1u);
  EXPECT_EQ(seen.GetVoxelFast(0, 0, 0), 1u);
  EXPECT_EQ(CountLit(seen), 2u);
}

/*!
 * Test that a second frame that starts with ClearVoxels(), as an animation
 * that draws only what moves clears it first, shows its new voxels alone:
 * after the first lit (3, 4, 7), the cube shows (0, 0, 0) alone.
 */
TEST_F(ShowingAFrameTest, ShowsOnlyTheNewVoxelsOfAFrameStartedEmpty) {
  Board board;
  Start(board);
  Show(board, [](Frame& frame) { frame.SetVoxelFast(3, 4, 7); });

  Frame const seen{Show(board, [](Frame& frame) {
    frame.ClearVoxels();
    frame.SetVoxelFast(0, 0, 0);
  })};

  EXPECT_EQ(seen.GetVoxelFast(0, 0, 0), 1u);
  EXPECT_EQ(CountLit(seen), 1u);
}

/*!
 * Test that a sketch that draws again before the frame it marked is shown
 * is refused until the cube has shown it.
 *
 * - Draw() refuses with kWrongState and does not call the drawing.
 * - Once the cube has shown the frame, next_frame_ready() is false and Draw()
 *   lends the next frame again.
 */
TEST_F(ShowingAFrameTest, RefusesToDrawUntilTheFrameMarkedIsShown) {
  Board board;
  Start(board);
  bool drawn_while_waiting{false};
  bool drawn_once_shown{false};
  ASSERT_EQ(board.cube().SetNextFrameReady(), utl::Status::Ok());

  utl::Status const refused{
      board.cube().Draw([&drawn_while_waiting](Frame& /*frame*/) {
        drawn_while_waiting = true;
      })};
  WaitUntilShown(board);
  bool const waiting{board.cube().next_frame_ready()};
  utl::Status const lent{board.cube().Draw(
      [&drawn_once_shown](Frame& /*frame*/) { drawn_once_shown = true; })};

  EXPECT_EQ(refused, Error::kWrongState);
  EXPECT_FALSE(drawn_while_waiting);
  EXPECT_FALSE(waiting);
  EXPECT_EQ(lent, utl::Status::Ok());
  EXPECT_TRUE(drawn_once_shown);
}

/*!
 * Test that examples/Demo's frame duration of 20 refreshes holds each frame
 * for 200 ms.
 *
 * - After a first frame that lights (3, 4, 7), a second, all lit, is marked
 *   ready at once.
 * - 100 ms on the cube still shows the first; 250 ms on, the second.
 */
TEST_F(ShowingAFrameTest, HoldsAFrameForTheRefreshesItIsGiven) {
  Board board;
  Start(board);
  board.cube().SetFrameDuration(20u);
  Show(board, [](Frame& frame) { frame.SetVoxelFast(3, 4, 7); });

  utl::Status const drawn{
      board.cube().Draw([](Frame& frame) { frame.SetVoxels(); })};
  utl::Status const marked{board.cube().SetNextFrameReady()};
  Wait(board, 90u);
  Frame const early{SeenOverARefresh(board)};
  Wait(board, 140u);
  Frame const late{SeenOverARefresh(board)};

  EXPECT_EQ(drawn, utl::Status::Ok());
  EXPECT_EQ(marked, utl::Status::Ok());
  EXPECT_EQ(CountLit(early), 1u);
  EXPECT_EQ(CountLit(late), 512u);
}

/*!
 * Test that a voxel beyond the cube is refused with kOutOfRange, as the
 * README's "Errors" says, and the frame keeps what was drawn within it.
 *
 * - The drawing lights (3, 4, 7), then tries (8, 0, 0), and reads (3, 4, 7)
 *   back.
 * - The cube shows (3, 4, 7) alone.
 */
TEST_F(ShowingAFrameTest, RefusesAVoxelBeyondTheCube) {
  Board board;
  Start(board);
  utl::Status beyond{utl::Status::Ok()};
  bool lit{false};

  Frame const seen{Show(board, [&beyond, &lit](Frame& frame) {
    frame.SetVoxelFast(3, 4, 7);
    beyond = frame.SetVoxel(8, 0, 0);
    lit = frame.GetVoxel(3, 4, 7).ValueOr(false);
  })};

  EXPECT_EQ(beyond, Error::kOutOfRange);
  EXPECT_TRUE(lit);
  EXPECT_EQ(CountLit(seen), 1u);
}

#if LEDCUBE_USE_SPI

/*!
 * Test that in the variant that builds with the README's "Hardware SPI" the
 * frame the cube shows went out over the SPI, not by the pins alone.
 */
TEST_F(ShowingAFrameTest, ShiftsTheFrameShownOverTheSpi) {
  Board board;
  Start(board);
  size_t const sent_before{mock_spi.sent.size()};

  Frame const seen{
      Show(board, [](Frame& frame) { frame.SetVoxelFast(3, 4, 7); })};

  EXPECT_EQ(CountLit(seen), 1u);
  EXPECT_GT(mock_spi.sent.size(), sent_before);
}

#endif

}  // namespace
}  // namespace ledcube
