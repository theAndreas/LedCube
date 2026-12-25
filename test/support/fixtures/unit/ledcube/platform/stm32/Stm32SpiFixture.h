// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/platform/stm32/Stm32SpiTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_PLATFORM_STM32_STM32SPIFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_PLATFORM_STM32_STM32SPIFIXTURE_H_

#include <SPI.h>
#include <gtest/gtest.h>

namespace ledcube::internal {

class Stm32SpiTest : public ::testing::Test {
 protected:
  void TearDown() override { mock_spi_bus = MockSpiBus{}; }
};

}  // namespace ledcube::internal

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_PLATFORM_STM32_STM32SPIFIXTURE_H_
