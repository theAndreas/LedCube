// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/hardware/OutputPinTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_HARDWARE_OUTPUTPINFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_HARDWARE_OUTPUTPINFIXTURE_H_

#include <gtest/gtest.h>

#include "Arduino.h"

namespace ledcube::internal {

class OutputPinTest : public ::testing::Test {
 protected:
  void TearDown() override { mock_pins = MockPins{}; }
};

}  // namespace ledcube::internal

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_HARDWARE_OUTPUTPINFIXTURE_H_
