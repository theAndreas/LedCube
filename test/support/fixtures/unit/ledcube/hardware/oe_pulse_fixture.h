// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/hardware/oe_pulse_test.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_HARDWARE_OE_PULSE_FIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_HARDWARE_OE_PULSE_FIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include <string>
#include <vector>

#include "Arduino.h"

namespace ledcube::internal {

// The steps of a pulse, in order, as the fakes below and the test's wait
// record them.
inline std::vector<std::string>& PulseSteps() {
  static std::vector<std::string> steps{};
  return steps;
}

// A chain that records what the pulse asks of it.
struct PulseRecordingChain {
  static void Show() { PulseSteps().emplace_back("show"); }
  static void Darken() { PulseSteps().emplace_back("darken"); }
};

// A pin at OE that records the levels written to it.
struct RecordingOutputEnable {
  static void Write(uint8_t level) {
    PulseSteps().emplace_back((level == HIGH) ? "OE high" : "OE low");
  }
};

class OePulseTest : public ::testing::Test {
 protected:
  void TearDown() override { PulseSteps().clear(); }
};

}  // namespace ledcube::internal

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_HARDWARE_OE_PULSE_FIXTURE_H_
