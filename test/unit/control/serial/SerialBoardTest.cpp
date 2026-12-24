// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "extras/control/serial/SerialBoard.h"

#include <gtest/gtest.h>

#include <optional>
#include <system_error>

#include "extras/control/serial/MessageLink.h"
#include "test/support/fakes/SerialDeviceFake.h"

namespace control {
namespace {

/*!
 * Test that a board not opened exchanges nothing.
 */
TEST(SerialBoardTest, StartsClosed) {
  SerialBoard board;

  EXPECT_FALSE(board.IsOpen());
  EXPECT_FALSE(board.Poll(0u).has_value());
}

/*!
 * Test that a message goes to the device once it has started, and its answer
 * comes back.
 */
TEST(SerialBoardTest, ExchangesAMessageWithTheDevice) {
  SerialDeviceFake const device;
  SerialBoard board;
  ASSERT_FALSE(board.Open(device.path(), 0u));
  board.Queue(Request{"2", true});

  EXPECT_FALSE(board.Poll(2000u).has_value());
  ASSERT_EQ(device.Take(), "2\n");
  ASSERT_TRUE(device.Deliver("2 B=255\r\n"));
  std::optional<Exchange> const exchange{board.Poll(2010u)};

  ASSERT_TRUE(exchange.has_value());
  EXPECT_EQ(exchange->request.line, "2");
  EXPECT_EQ(exchange->answer, "2 B=255");
  EXPECT_TRUE(board.IsIdle());
}

/*!
 * Test that a board whose device is unplugged closes itself.
 */
TEST(SerialBoardTest, ClosesOnceTheDeviceIsGone) {
  SerialDeviceFake device;
  SerialBoard board;
  ASSERT_FALSE(board.Open(device.path(), 0u));

  device.Unplug();

  EXPECT_FALSE(board.Poll(10u).has_value());
  EXPECT_FALSE(board.IsOpen());
}

/*!
 * Test that a message not sent before the device was gone can still be given
 * up, so that it is not lost without a word.
 */
TEST(SerialBoardTest, GivesUpAMessageOnceTheDeviceIsGone) {
  SerialDeviceFake device;
  SerialBoard board;
  ASSERT_FALSE(board.Open(device.path(), 0u));
  board.Queue(Request{"2 -B7", true});
  device.Unplug();
  ASSERT_FALSE(board.Poll(10u).has_value());

  std::optional<Exchange> const exchange{board.GiveUp()};

  ASSERT_TRUE(exchange.has_value());
  EXPECT_EQ(exchange->request.line, "2 -B7");
}

/*!
 * Test that a board opened again waits for the start again and has forgotten
 * the message not sent before.
 */
TEST(SerialBoardTest, StartsAnewWhenOpenedAgain) {
  SerialDeviceFake const device;
  SerialBoard board;
  ASSERT_FALSE(board.Open(device.path(), 0u));
  board.Queue(Request{"1", true});
  board.Close();

  ASSERT_FALSE(board.Open(device.path(), 5000u));
  EXPECT_TRUE(board.IsIdle());
  board.Queue(Request{"2", true});
  EXPECT_FALSE(board.Poll(7000u).has_value());

  EXPECT_EQ(device.Take(), "2\n");
}

/*!
 * Test that a board that cannot be opened gives the reason and stays closed.
 */
TEST(SerialBoardTest, StaysClosedWithoutADevice) {
  SerialBoard board;

  EXPECT_EQ(board.Open("/dev/no-such-port", 0u),
            std::errc::no_such_file_or_directory);

  EXPECT_FALSE(board.IsOpen());
}

}  // namespace
}  // namespace control
