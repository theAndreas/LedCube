// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// A cube at a serial port, as the control program talks to it.

#ifndef LEDCUBE_EXTRAS_CONTROL_SERIAL_SERIALBOARD_H_
#define LEDCUBE_EXTRAS_CONTROL_SERIAL_SERIALBOARD_H_

#include <stdint.h>

#include <optional>
#include <string>
#include <system_error>

#include "extras/control/serial/MessageLink.h"
#include "extras/control/serial/SerialPort.h"

namespace control {

/*
 * The firmware on a real board, by a MessageLink over a SerialPort. It never
 * waits: Poll() moves it on, called every few milliseconds with a count of
 * them.
 */
class SerialBoard {
 public:
  // Opens the port at `path`, as SerialPort::Open(), with nothing queued.
  [[nodiscard]] std::error_code Open(std::string const& path, uint32_t now);

  void Close() { port_.Close(); }

  // False as well once the device is gone, as Poll() found.
  [[nodiscard]] bool IsOpen() const { return port_.IsOpen(); }

  void Queue(Request request);

  [[nodiscard]] bool IsIdle() const { return link_.IsIdle(); }

  // As MessageLink::GiveUp(), also once the port is closed.
  std::optional<Exchange> GiveUp() { return link_.GiveUp(); }

  // Receives and sends what there is, and returns the request that is done,
  // if one is. Closes the port where its device is gone.
  std::optional<Exchange> Poll(uint32_t now);

 private:
  SerialPort port_;
  MessageLink link_{0u};
};

}  // namespace control

#endif  // LEDCUBE_EXTRAS_CONTROL_SERIAL_SERIALBOARD_H_
