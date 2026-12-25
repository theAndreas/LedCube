// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "SPI.h"

#include <stdint.h>

#include <cstdlib>

MockSpiBus mock_spi_bus;
SPIClass SPI;

void SPIClass::begin() {
  mock_spi_bus.begun = true;
  mock_spi_bus.settings = MockSpiBus{}.settings;
}

void SPIClass::beginTransaction(SPISettings settings) {
  mock_spi_bus.settings = settings;
}

uint8_t SPIClass::transfer(uint8_t data, bool /* skipReceive */) {
  if (!mock_spi_bus.begun) {
    // NOLINTNEXTLINE(bugprone-unsafe-functions): 18.5.2, a test has to fail
    std::abort();
  }
  mock_spi_bus.sent.push_back(data);
  return data;
}
