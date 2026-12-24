// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "extras/control/serial/list_serial_ports.h"

#include <gtest/gtest.h>

#include "test/support/fixtures/unit/control/serial/list_serial_ports_fixture.h"

namespace control {
namespace {

/*!
 * Test that the ports of USB adapters and boards are listed in order, by their
 * whole path, and the other devices of a host are not.
 *
 * - Linux names them ttyUSB and ttyACM, macOS cu.usbserial and cu.usbmodem.
 * - ttyS0 is a port of the board of a PC, tty.usbmodem1 macOS's second name of
 *   a port, which waits for a carrier.
 */
TEST_F(ListSerialPortsTest, ListsThePortsOfUsb) {
  Create({"ttyUSB0", "ttyACM0", "cu.usbserial-10", "cu.usbmodem1", "ttyS0",
          "tty.usbmodem1", "null"});

  EXPECT_EQ(ListSerialPorts(folder()),
            PathsOf({"cu.usbmodem1", "cu.usbserial-10", "ttyACM0", "ttyUSB0"}));
}

/*!
 * Test that a folder without a port gives an empty list.
 */
TEST_F(ListSerialPortsTest, ListsNoneWhereThereIsNone) {
  EXPECT_TRUE(ListSerialPorts(folder()).empty());
}

/*!
 * Test that a folder that is not there gives an empty list.
 */
TEST_F(ListSerialPortsTest, ListsNoneWithoutTheFolder) {
  EXPECT_TRUE(ListSerialPorts(folder() + "/missing").empty());
}

}  // namespace
}  // namespace control
