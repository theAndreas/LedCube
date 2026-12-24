// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// The serial ports of the host.

#ifndef LEDCUBE_EXTRAS_CONTROL_SERIAL_LIST_SERIAL_PORTS_H_
#define LEDCUBE_EXTRAS_CONTROL_SERIAL_LIST_SERIAL_PORTS_H_

#include <string>
#include <vector>

namespace control {

// Returns the paths of the serial ports at USB in `folder`, /dev but in a
// test, sorted: by their names, as Linux and macOS give them.
std::vector<std::string> ListSerialPorts(std::string const& folder);

}  // namespace control

#endif  // LEDCUBE_EXTRAS_CONTROL_SERIAL_LIST_SERIAL_PORTS_H_
