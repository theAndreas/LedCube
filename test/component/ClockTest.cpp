// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*
 * A sketch that shows the time as an analog clock: docs/effects.md's
 * AnalogClock, as examples/AnalogClock plays it.
 */

#include <gtest/gtest.h>

#include "ledcube/text/TimeOfDay.h"
#include "test/support/board.h"
#include "test/support/fixtures/component/ClockFixture.h"
#include "test/support/frames.h"

namespace ledcube {
namespace {

/*!
 * Test that the loop() of examples/AnalogClock, which starts the clock anew
 * once it is done, shows in each run of 10 s the time its clock has then.
 *
 * - The first run shows 12:00, at 5 s and still at 9 s, though the clock
 *   turned to 12:15 in between.
 * - At 11 s, in the second run, it shows 12:15: the minute hand to the
 *   right.
 */
TEST_F(ClockTest, ShowsTheTimeOfThenOnceStartedAnewAsTheExampleDoes) {
  Board board;
  Start(board);
  ClockPlayer player;
  TimeOfDay time{12u, 0u};
  auto const loop{StartingTheClockAnewOnceDone(board, player, time)};

  board.Run(5000u, loop);
  FacePicture const at_first{FrontFaceOf(SeenOverARefresh(board, loop))};
  time = TimeOfDay{12u, 15u};
  board.Run(4000u, loop);
  FacePicture const before_10_seconds{
      FrontFaceOf(SeenOverARefresh(board, loop))};
  board.Run(2000u, loop);
  FacePicture const after_10_seconds{
      FrontFaceOf(SeenOverARefresh(board, loop))};

  FacePicture const twelve{{"....#...", "....#...", "....#...", "#...#..#",
                            "........", "........", "........", "....#..."}};
  EXPECT_EQ(at_first, twelve);
  EXPECT_EQ(before_10_seconds, twelve);
  EXPECT_EQ(after_10_seconds,
            (FacePicture{{"....#...", "....#...", "....#...", "#...####",
                          "........", "........", "........", "....#..."}}));
}

}  // namespace
}  // namespace ledcube
