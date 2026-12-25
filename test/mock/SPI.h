// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*
 * What the library uses of the SPI library of STM32duino, core 3.1.0: what it
 * does to the bus is kept in mock_spi_bus, where a test reads it. The SPI of an
 * AVR, by its registers, is in avr/io.h.
 */

#ifndef LEDCUBE_TEST_MOCK_SPI_H_
#define LEDCUBE_TEST_MOCK_SPI_H_

#include <stdint.h>

#include <vector>

// The core's names, of which the library uses these alone, and its values.
// NOLINTNEXTLINE(cppcoreguidelines-use-enum-class,readability-identifier-naming)
enum BitOrder : uint8_t { LSBFIRST = 0, MSBFIRST = 1 };
// NOLINTNEXTLINE(cppcoreguidelines-use-enum-class,readability-identifier-naming)
enum SPIMode : uint8_t { SPI_MODE0, SPI_MODE1, SPI_MODE2, SPI_MODE3 };
// NOLINTNEXTLINE(cppcoreguidelines-macro-usage)
#define SPI_TRANSMITONLY true

// As the core's, whose clock is the greatest it may take, in Hz: the bus runs
// at the next lower one its divider gives.
// NOLINTNEXTLINE(readability-identifier-naming)
struct SPISettings {
  constexpr SPISettings(uint32_t max_clock, BitOrder order, SPIMode mode)
      : clock{max_clock}, bit_order{order}, data_mode{mode} {}

  uint32_t clock;
  BitOrder bit_order;
  SPIMode data_mode;
};

// The bus as the library left it, at the core's settings until it sets others.
struct MockSpiBus {
  bool begun{false};
  SPISettings settings{4000000u, MSBFIRST, SPI_MODE0};
  std::vector<uint8_t> sent;  // Each byte sent, in order
};

// A global, as test/.clang-tidy allows.
extern MockSpiBus mock_spi_bus;

/*
 * As the core's: begin() sets the settings back to its own, and transfer()
 * takes a bus that is begun, or the program ends, as the core then writes
 * through a null pointer.
 */
// NOLINTNEXTLINE(readability-identifier-naming)
class SPIClass {
 public:
  void begin();
  // NOLINTNEXTLINE(readability-identifier-naming)
  void beginTransaction(SPISettings settings);
  // NOLINTNEXTLINE(readability-identifier-naming)
  uint8_t transfer(uint8_t data, bool skipReceive);
};

// The core's name for it; a global, as test/.clang-tidy allows.
extern SPIClass SPI;  // NOLINT(readability-identifier-naming)

#endif  // LEDCUBE_TEST_MOCK_SPI_H_
