// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/hardware/ShiftRegisterChainTest.cpp
// share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_HARDWARE_SHIFTREGISTERCHAINFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_HARDWARE_SHIFTREGISTERCHAINFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include <vector>

#include "Arduino.h"
#include "avr/io.h"
#include "ledcube/hardware/ShiftRegisterChain.h"
#include "sim/Hc595Chain.h"

namespace ledcube::internal {

// Every member, not only those a test calls: gcov counts a member of a
// template only where it is instantiated (roadmap.md T-12).
template class ShiftRegisterChain<11, 13, 10>;

constexpr uint8_t kDataPin{11};
constexpr uint8_t kClockPin{13};
constexpr uint8_t kStoragePin{10};

using sim::Bytes;
using Chain = ShiftRegisterChain<kDataPin, kClockPin, kStoragePin>;

class ShiftRegisterChainTest : public ::testing::Test {
 protected:
  void TearDown() override {
    mock_pins = MockPins{};
    ResetMockSpi();
  }

  // What the shift registers took over since the last ForgetWrites().
  static std::vector<Bytes> Latched() {
    return sim::Hc595Chain<kDataPin, kClockPin, kStoragePin>{mock_pins.writes}
        .latched();
  }

  static void ForgetWrites() { mock_pins.writes.clear(); }
};

}  // namespace ledcube::internal

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_HARDWARE_SHIFTREGISTERCHAINFIXTURE_H_
