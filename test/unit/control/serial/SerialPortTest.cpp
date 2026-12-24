// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "extras/control/serial/SerialPort.h"

#include <gtest/gtest.h>
#include <termios.h>

#include <system_error>

#include "test/support/fakes/SerialDeviceFake.h"

namespace control {
namespace {

/*!
 * Test that a port is closed before Open(), and stays so where it is read or
 * written.
 */
TEST(SerialPortTest, StartsClosed) {
  SerialPort port;

  EXPECT_FALSE(port.IsOpen());
  EXPECT_FALSE(port.Read().has_value());
  port.Write("2\n");
  EXPECT_FALSE(port.IsOpen());
}

/*!
 * Test that a port is opened at the 115200 baud of the firmware, both ways.
 */
TEST(SerialPortTest, OpensAtTheBaudRateOfTheFirmware) {
  SerialDeviceFake const device;
  SerialPort port;

  ASSERT_FALSE(port.Open(device.path()));

  termios const settings{device.Settings()};
  EXPECT_TRUE(port.IsOpen());
  EXPECT_EQ(::cfgetispeed(&settings), speed_t{B115200});
  EXPECT_EQ(::cfgetospeed(&settings), speed_t{B115200});
}

/*!
 * Test that a line arrives as it was written, its LF not made a CR LF, as a
 * terminal would.
 */
TEST(SerialPortTest, WritesBytesUnchanged) {
  SerialDeviceFake const device;
  SerialPort port;
  ASSERT_FALSE(port.Open(device.path()));

  port.Write("2 -B7\n");

  EXPECT_EQ(device.Take(), "2 -B7\n");
}

/*!
 * Test that bytes are read before a line has ended, and with their CR, which
 * a terminal would hold back and change.
 */
TEST(SerialPortTest, ReadsBytesUnchanged) {
  SerialDeviceFake const device;
  SerialPort port;
  ASSERT_FALSE(port.Open(device.path()));

  ASSERT_TRUE(device.Deliver("2 B=7\r"));

  EXPECT_EQ(port.Read(), "2 B=7\r");
}

/*!
 * Test that a read of an open port with nothing received returns at once, with
 * no bytes, which is not the end of the port.
 */
TEST(SerialPortTest, ReadsNothingWhereNothingCame) {
  SerialDeviceFake const device;
  SerialPort port;
  ASSERT_FALSE(port.Open(device.path()));

  EXPECT_EQ(port.Read(), "");
}

/*!
 * Test that what came before the port was opened is dropped.
 */
TEST(SerialPortTest, DropsWhatCameBeforeItWasOpened) {
  SerialDeviceFake const device;
  ASSERT_TRUE(device.Deliver("old\n"));
  SerialPort port;

  ASSERT_FALSE(port.Open(device.path()));

  EXPECT_EQ(port.Read(), "");
}

/*!
 * Test that a port whose device is unplugged reads as gone, and is closed.
 */
TEST(SerialPortTest, TellsThatTheDeviceIsGone) {
  SerialDeviceFake device;
  SerialPort port;
  ASSERT_FALSE(port.Open(device.path()));

  device.Unplug();

  EXPECT_FALSE(port.Read().has_value());
  EXPECT_FALSE(port.IsOpen());
}

/*!
 * Test that a port is closed by a write its device is not there to take.
 */
TEST(SerialPortTest, ClosesWhereItsBytesAreNotTaken) {
  SerialDeviceFake device;
  SerialPort port;
  ASSERT_FALSE(port.Open(device.path()));
  device.Unplug();

  port.Write("2\n");

  EXPECT_FALSE(port.IsOpen());
}

/*!
 * Test that a path without a device is refused with the host's reason.
 */
TEST(SerialPortTest, RefusesAPathWithoutADevice) {
  SerialPort port;

  EXPECT_EQ(port.Open("/dev/no-such-port"),
            std::errc::no_such_file_or_directory);

  EXPECT_FALSE(port.IsOpen());
}

/*!
 * Test that a file that is no serial port is refused, and left closed.
 */
TEST(SerialPortTest, RefusesAFileThatIsNoPort) {
  SerialPort port;

  EXPECT_EQ(port.Open("/dev/null"),
            std::errc::inappropriate_io_control_operation);

  EXPECT_FALSE(port.IsOpen());
}

/*!
 * Test that a port opened while it is open goes over to the new device.
 */
TEST(SerialPortTest, GoesOverToAnotherDevice) {
  SerialDeviceFake const first;
  SerialDeviceFake const second;
  SerialPort port;
  ASSERT_FALSE(port.Open(first.path()));

  ASSERT_FALSE(port.Open(second.path()));

  port.Write("2\n");
  EXPECT_EQ(second.Take(), "2\n");
}

/*!
 * Test that a port closed is closed, also where it is closed twice.
 */
TEST(SerialPortTest, ClosesOnce) {
  SerialDeviceFake const device;
  SerialPort port;
  ASSERT_FALSE(port.Open(device.path()));

  port.Close();
  port.Close();

  EXPECT_FALSE(port.IsOpen());
}

}  // namespace
}  // namespace control
