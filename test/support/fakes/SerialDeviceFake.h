// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// A board at a serial port, for the tests on the host.

#ifndef LEDCUBE_TEST_SUPPORT_FAKES_SERIALDEVICEFAKE_H_
#define LEDCUBE_TEST_SUPPORT_FAKES_SERIALDEVICEFAKE_H_

#include <fcntl.h>
#include <poll.h>
#include <stddef.h>
#include <stdlib.h>
#include <sys/types.h>
#include <termios.h>
#include <unistd.h>

#include <array>
#include <string>
#include <string_view>

namespace control {

// H-9: the flags of open() are ints, and none sets the bit of its sign.
// NOLINTNEXTLINE(bugprone-signed-bitwise)
constexpr int kTerminalFlags{O_RDWR | O_NOCTTY};

/*
 * The far end of a pseudo-terminal of the host, whose near end, path(), opens
 * as a serial port does. A byte written to one end reaches the other a moment
 * later, so Deliver() and Take() wait until it has, 5 s at most: a test sees
 * no time of its own.
 */
class SerialDeviceFake {
 public:
  SerialDeviceFake() : device_{::posix_openpt(kTerminalFlags)} {
    if ((::grantpt(device_) == 0) && (::unlockpt(device_) == 0)) {
      path_ = ::ptsname(device_);
      // NOLINTNEXTLINE(cppcoreguidelines-pro-type-vararg): POSIX declares it so
      port_ = ::open(path_.c_str(), kTerminalFlags);
    }
  }
  SerialDeviceFake(SerialDeviceFake const&) = delete;
  SerialDeviceFake(SerialDeviceFake&&) = delete;
  SerialDeviceFake& operator=(SerialDeviceFake const&) = delete;
  SerialDeviceFake& operator=(SerialDeviceFake&&) = delete;
  ~SerialDeviceFake() {
    Unplug();
    ::close(port_);
  }

  [[nodiscard]] std::string const& path() const& { return path_; }
  [[nodiscard]] std::string const& path() const&& = delete;

  // Sends `bytes` to the port; true once they can be read there.
  [[nodiscard]] bool Deliver(std::string_view bytes) const {
    bool const written{::write(device_, bytes.data(), bytes.size()) ==
                       static_cast<ssize_t>(bytes.size())};
    return written && WaitForInput(port_);
  }

  // What the port sent, empty where nothing comes.
  [[nodiscard]] std::string Take() const {
    std::array<char, 256> bytes{};
    if (!WaitForInput(device_)) {
      return "";
    }
    ssize_t const count{::read(device_, bytes.data(), bytes.size())};
    return (count > 0) ? std::string(bytes.data(), static_cast<size_t>(count))
                       : "";
  }

  // The settings the port was opened with.
  [[nodiscard]] termios Settings() const {
    termios settings{};
    ::tcgetattr(port_, &settings);
    return settings;
  }

  // Ends the device, as a cable pulled does.
  void Unplug() {
    if (device_ >= 0) {
      ::close(device_);
      device_ = -1;
    }
  }

 private:
  static bool WaitForInput(int file) {
    pollfd waited{file, POLLIN, 0};
    return ::poll(&waited, 1u, 5000) == 1;
  }

  int device_;
  // The port held open, so that its settings can be read, and so that a wait
  // for what it receives needs nothing of who opens it.
  int port_{-1};
  std::string path_;
};

}  // namespace control

#endif  // LEDCUBE_TEST_SUPPORT_FAKES_SERIALDEVICEFAKE_H_
