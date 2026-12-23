// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "extras/control/board/SimulatedBoard.h"

#include <avr/eeprom.h>
#include <gtest/gtest.h>

#include <string>

#include "sim/DimmingTimer.h"
#include "test/support/fixtures/unit/control/board/SimulatedBoardFixture.h"

namespace control {
namespace {

/*!
 * Test that a board begun answers a message as the firmware does.
 */
TEST_F(SimulatedBoardTest, AnswersAMessageAsTheFirmware) {
  SimulatedBoard board;
  board.Begin(1u);

  EXPECT_EQ(board.Send("2"), "2 B=255\r\n");
}

/*!
 * Test that message 2 sets the brightness the board gives for its view.
 */
TEST_F(SimulatedBoardTest, SetsTheBrightnessOfAMessage) {
  SimulatedBoard board;
  board.Begin(1u);

  ASSERT_EQ(board.Send("2 -B100"), "2 B=100\r\n");

  EXPECT_EQ(board.brightness(), 100u);
}

/*!
 * Test that a voxel lit by message 6 is seen by a look after two refreshes,
 * through the pins and the model of the chain.
 */
TEST_F(SimulatedBoardTest, ShowsWhatTheFirmwareShows) {
  SimulatedBoard board;
  board.Begin(1u);
  ASSERT_EQ(board.Send("1 -A4"), "1 R=1\r\n");
  ASSERT_EQ(board.Send("6 -X1 -Y2 -Z3 -L1"), "6 X=1 Y=2 Z=3 L=1\r\n");

  board.Advance(20u);

  EXPECT_EQ(board.Look().GetVoxel(1, 2, 3), 1);
}

/*!
 * Test that an advance of 9 ms, 1 ms short of a refresh, leaves the time as it
 * was, so that a window knows to keep its look, and 1 ms more moves it on.
 */
TEST_F(SimulatedBoardTest, KeepsItsTimeUntilARefreshIsComplete) {
  SimulatedBoard board;
  board.Begin(1u);

  board.Advance(9u);
  EXPECT_EQ(board.now(), 0u);

  board.Advance(1u);
  EXPECT_EQ(board.now(), 10u);
}

/*!
 * Test that the playlist the firmware starts with lights the cube.
 */
TEST_F(SimulatedBoardTest, PlaysThePlaylistOnceBegun) {
  SimulatedBoard board;
  board.Begin(1u);

  board.Advance(1000u);

  EXPECT_TRUE(IsLit(board.Look()));
}

/*!
 * Test that a board stopped by the action stop looks dark.
 *
 * - The board plays for a second and stops.
 * - A first look still sees what it showed before the stop.
 * - A look after another 20 ms sees it dark.
 */
TEST_F(SimulatedBoardTest, LooksDarkOnceStopped) {
  SimulatedBoard board;
  board.Begin(1u);
  board.Advance(1000u);
  ASSERT_EQ(board.Send("1 -A2"), "1 R=0\r\n");
  board.Advance(20u);
  ASSERT_TRUE(IsLit(board.Look()));

  board.Advance(20u);

  EXPECT_FALSE(IsLit(board.Look()));
}

/*!
 * Test that a line of 51 characters, one more than the firmware reads, is
 * answered as too long.
 */
TEST_F(SimulatedBoardTest, RefusesALineTooLong) {
  SimulatedBoard board;
  board.Begin(1u);

  EXPECT_EQ(board.Send(std::string(51, '2')), "Error=1\r\n");
}

/*!
 * Test that of a line with an LF in it the board carries out what stands
 * before the LF alone.
 */
TEST_F(SimulatedBoardTest, ReadsALineUpToAnLfInIt) {
  SimulatedBoard board;
  board.Begin(1u);

  EXPECT_EQ(board.Send("2 -B7\n2 -B9"), "2 B=7\r\n");

  EXPECT_EQ(board.brightness(), 7u);
}

/*!
 * Test that message 8 answers the seconds the board ran, and no free memory,
 * which the host cannot measure.
 */
TEST_F(SimulatedBoardTest, AnswersTheTimeItRan) {
  SimulatedBoard board;
  board.Begin(1u);

  board.Advance(1000u);

  EXPECT_EQ(board.Send("8"), StatusAt("1"));
}

/*!
 * Test that a board begun again starts with the settings the action save
 * wrote to the EEPROM.
 */
TEST_F(SimulatedBoardTest, StartsAgainWithTheSettingsSaved) {
  {
    SimulatedBoard board;
    board.Begin(1u);
    ASSERT_EQ(board.Send("2 -B100"), "2 B=100\r\n");
    ASSERT_EQ(board.Send("1 -A5"), "1 R=1\r\n");
  }
  SimulatedBoard board;

  board.Begin(1u);

  EXPECT_EQ(board.Send("2"), "2 B=100\r\n");
}

/*!
 * Test that a board begun again on an EEPROM without settings starts at the
 * full brightness, not at the level the board before set.
 */
TEST_F(SimulatedBoardTest, StartsAsAfterAResetWithoutSettings) {
  {
    SimulatedBoard board;
    board.Begin(1u);
    ASSERT_EQ(board.Send("2 -B100"), "2 B=100\r\n");
  }
  mock_eeprom.Erase();
  SimulatedBoard board;

  board.Begin(1u);

  EXPECT_EQ(board.brightness(), 255u);
  EXPECT_EQ(ledcube::sim::DimmingTimer::Brightness(), 255u);
}

}  // namespace
}  // namespace control
