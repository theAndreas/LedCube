// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "extras/control/serial/SerialPort.h"

#include <errno.h>
#include <fcntl.h>
#include <stddef.h>
#include <sys/types.h>
#include <termios.h>
#include <unistd.h>
#include <utl/bit.h>

#include <array>
#include <optional>
#include <string>
#include <string_view>
#include <system_error>

namespace control {

namespace {

// More than arrives between two looks of the window, 115 bytes in 10 ms.
constexpr size_t kMostReadAtOnce{256u};
/*
 * Without O_NONBLOCK an open waits for a carrier, and a read for a byte;
 * O_NOCTTY keeps the port from becoming the terminal of the program.
 */
// H-9: open() takes its flags as an int, and none sets the bit of its sign.
// NOLINTNEXTLINE(bugprone-signed-bitwise)
constexpr int kOpenFlags{O_RDWR | O_NOCTTY | O_NONBLOCK | O_CLOEXEC};

std::error_code LastError() { return {errno, std::generic_category()}; }

// Sets the terminal `file` to carry bytes as they are, at 115200 baud.
bool SetUp(int file) {
  termios settings{};
  if (::tcgetattr(file, &settings) != 0) {
    return false;
  }
  ::cfmakeraw(&settings);
  using Flags = utl::Bit<tcflag_t>;
  // CLOCAL: an Arduino gives no carrier.
  Flags::SetBits(settings.c_cflag, Flags::Combine(CLOCAL, CREAD));
  Flags::ClearBits(settings.c_cflag, Flags::Combine(CSTOPB, CRTSCTS));
  // One byte at least, so that a read of none means that the device is gone,
  // and not that nothing came.
  settings.c_cc[VMIN] = 1u;
  settings.c_cc[VTIME] = 0u;
  return (::cfsetispeed(&settings, B115200) == 0) &&
         (::cfsetospeed(&settings, B115200) == 0) &&
         (::tcsetattr(file, TCSANOW, &settings) == 0) &&
         (::tcflush(file, TCIOFLUSH) == 0);
}

}  // namespace

std::error_code SerialPort::Open(std::string const& path) {
  Close();
  // NOLINTNEXTLINE(cppcoreguidelines-pro-type-vararg): POSIX declares it so
  file_ = ::open(path.c_str(), kOpenFlags);
  if (!IsOpen()) {
    return LastError();
  }
  if (!SetUp(file_)) {
    std::error_code const error{LastError()};
    Close();
    return error;
  }
  return std::error_code{};
}

void SerialPort::Close() {
  if (IsOpen()) {
    // Else the host waits for a device that takes no more bytes.
    ::tcflush(file_, TCOFLUSH);
    ::close(file_);
    file_ = -1;
  }
}

std::optional<std::string> SerialPort::Read() {
  std::array<char, kMostReadAtOnce> bytes{};
  ssize_t const count{::read(file_, bytes.data(), bytes.size())};
  if (count > 0) {
    return std::string(bytes.data(), static_cast<size_t>(count));
  }
  bool const nothing_came{(count < 0) &&
                          ((errno == EAGAIN) || (errno == EINTR))};
  if (nothing_came) {
    return "";
  }
  Close();
  return std::nullopt;
}

void SerialPort::Write(std::string_view bytes) {
  ssize_t const count{::write(file_, bytes.data(), bytes.size())};
  if (count != static_cast<ssize_t>(bytes.size())) {
    Close();
  }
}

}  // namespace control
