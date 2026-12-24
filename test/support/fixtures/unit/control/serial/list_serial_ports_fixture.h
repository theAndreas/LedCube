// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/control/serial/list_serial_ports_test.cpp share:
// a folder of their own in place of /dev.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_CONTROL_SERIAL_LIST_SERIAL_PORTS_FIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_CONTROL_SERIAL_LIST_SERIAL_PORTS_FIXTURE_H_

#include <gtest/gtest.h>
#include <stdlib.h>
#include <unistd.h>

#include <fstream>
#include <string>
#include <vector>

namespace control {

class ListSerialPortsTest : public ::testing::Test {
 protected:
  void SetUp() override {
    folder_ = ::testing::TempDir() + "ledcube_ports_XXXXXX";
    ASSERT_NE(::mkdtemp(folder_.data()), nullptr);
  }

  void TearDown() override {
    for (std::string const& path : created_) {
      ::unlink(path.c_str());
    }
    ::rmdir(folder_.c_str());
  }

  [[nodiscard]] std::string folder() const { return folder_; }

  void Create(std::vector<std::string> const& names) {
    for (std::string const& path : PathsOf(names)) {
      std::ofstream const created{path};
      created_.push_back(path);
    }
  }

  [[nodiscard]] std::vector<std::string> PathsOf(
      std::vector<std::string> const& names) const {
    std::vector<std::string> paths;
    paths.reserve(names.size());
    for (std::string const& name : names) {
      paths.push_back(folder_ + "/" + name);
    }
    return paths;
  }

 private:
  std::string folder_;
  std::vector<std::string> created_;
};

}  // namespace control

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_CONTROL_SERIAL_LIST_SERIAL_PORTS_FIXTURE_H_
