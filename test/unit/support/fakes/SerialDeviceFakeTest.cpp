// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "test/support/fakes/SerialDeviceFake.h"

#include <gtest/gtest.h>

#include "extras/control/serial/SerialPort.h"

namespace control {
namespace {

/*!
 * Test that the device has a path that opens as a serial port.
 */
TEST(SerialDeviceFakeTest, OpensAsASerialPort) {
  SerialDeviceFake const device;
  SerialPort port;

  EXPECT_FALSE(port.Open(device.path()));
}

/*!
 * Test that bytes go both ways between the device and the port.
 */
TEST(SerialDeviceFakeTest, CarriesBytesBothWays) {
  SerialDeviceFake const device;
  SerialPort port;
  ASSERT_FALSE(port.Open(device.path()));

  EXPECT_TRUE(device.Deliver("to the port"));
  EXPECT_EQ(port.Read(), "to the port");

  port.Write("to the device");
  EXPECT_EQ(device.Take(), "to the device");
}

}  // namespace
}  // namespace control
