// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/hardware/brightness_test.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_HARDWARE_BRIGHTNESS_FIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_HARDWARE_BRIGHTNESS_FIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

namespace ledcube::internal {

class FineBrightnessStepTest : public ::testing::TestWithParam<int> {};

class BrightnessStepTest : public ::testing::TestWithParam<uint8_t> {};

}  // namespace ledcube::internal

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_HARDWARE_BRIGHTNESS_FIXTURE_H_
