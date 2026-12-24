// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "extras/control/serial/list_serial_ports.h"

#include <dirent.h>

#include <algorithm>
#include <array>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace control {

namespace {

/*
 * How the ports of USB begin: on Linux of a board with USB of its own, as the
 * Mega, and of an adapter, as a copy of it has; then the same on macOS, the
 * last by the driver of the CH340.
 */
constexpr std::array<std::string_view, 5> kPrefixes{
    "ttyACM", "ttyUSB", "cu.usbmodem", "cu.usbserial", "cu.wchusbserial"};

bool IsSerialPort(std::string_view name) {
  return std::any_of(kPrefixes.begin(), kPrefixes.end(),
                     [name](std::string_view prefix) {
                       return name.substr(0u, prefix.size()) == prefix;
                     });
}

}  // namespace

std::vector<std::string> ListSerialPorts(std::string const& folder) {
  std::vector<std::string> ports;
  DIR* const listed{::opendir(folder.c_str())};
  if (listed == nullptr) {
    return ports;
  }
  dirent const* entry{::readdir(listed)};
  while (entry != nullptr) {
    std::string const name{static_cast<char const*>(entry->d_name)};
    if (IsSerialPort(name)) {
      std::string path{folder};
      path += '/';
      path += name;
      ports.push_back(std::move(path));
    }
    entry = ::readdir(listed);
  }
  ::closedir(listed);
  std::sort(ports.begin(), ports.end());
  return ports;
}

}  // namespace control
