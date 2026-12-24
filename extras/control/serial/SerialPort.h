// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// A serial port of the host.

#ifndef LEDCUBE_EXTRAS_CONTROL_SERIAL_SERIALPORT_H_
#define LEDCUBE_EXTRAS_CONTROL_SERIAL_SERIALPORT_H_

#include <optional>
#include <string>
#include <string_view>
#include <system_error>

namespace control {

/*
 * A serial port by the terminals of POSIX, as Linux and macOS have them, at
 * the 115200 baud of the firmware, 8 bits, no parity, one stop bit. It carries
 * the bytes unchanged and never waits. Closed when it is destroyed.
 */
class SerialPort {
 public:
  SerialPort() = default;
  SerialPort(SerialPort const&) = delete;
  SerialPort(SerialPort&&) = delete;
  SerialPort& operator=(SerialPort const&) = delete;
  SerialPort& operator=(SerialPort&&) = delete;
  ~SerialPort() { Close(); }

  /*
   * Opens the port at `path`, as /dev/ttyACM0, after closing the one open
   * before, and drops what it received until then. Returns the host's reason
   * where it cannot, and the port is closed then.
   */
  [[nodiscard]] std::error_code Open(std::string const& path);

  void Close();

  [[nodiscard]] bool IsOpen() const { return file_ >= 0; }

  /*
   * Returns what was received since the last call, empty where nothing was;
   * none where the port is closed, as it is from here on once its device is
   * gone.
   */
  std::optional<std::string> Read();

  // Sends `bytes`; closes the port where it does not take them all.
  void Write(std::string_view bytes);

 private:
  int file_{-1};
};

}  // namespace control

#endif  // LEDCUBE_EXTRAS_CONTROL_SERIAL_SERIALPORT_H_
