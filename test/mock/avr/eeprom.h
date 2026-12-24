// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*
 * avr-libc's access to the EEPROM, for the tests on the host: the EEPROM is
 * an array the tests read and change, and an address an offset into it, as
 * avr-libc takes one.
 */

#ifndef LEDCUBE_TEST_MOCK_AVR_EEPROM_H_
#define LEDCUBE_TEST_MOCK_AVR_EEPROM_H_

#include <stddef.h>
#include <stdint.h>

#include <array>

/*
 * The last address of the EEPROM, of the ATmega2560's 4 KB, as the firmware
 * that keeps its settings there runs on the Mega. avr-libc gives it in
 * avr/io.h by the part; here, beside the EEPROM's mock, which alone reads it.
 */
// NOLINTNEXTLINE(cppcoreguidelines-macro-usage,modernize-macro-to-enum)
#define E2END 0x0FFF

/*
 * The EEPROM, and the bytes written to it, which an update writes only where
 * they differ, as the cells wear by each write. A test sets `busy` for the
 * 3.4 ms the part takes to write a byte.
 */
struct MockEeprom {
  std::array<uint8_t, E2END + 1u> bytes{};
  size_t writes{0u};
  bool busy{false};

  // As a new part: every byte 0xFF, no write counted and none under way.
  void Erase();
};

/*
 * A global, as test/.clang-tidy allows, and as avr-libc's functions reach no
 * other; the firmware's code, read by the library's rules, includes it too.
 * Defined in eeprom.cpp.
 */
// NOLINTNEXTLINE(cppcoreguidelines-avoid-non-const-global-variables)
extern MockEeprom mock_eeprom;

// avr-libc's names, which the firmware calls.
// NOLINTNEXTLINE(readability-identifier-naming)
void eeprom_read_block(void* ram, void const* eeprom, size_t count);
// NOLINTNEXTLINE(readability-identifier-naming)
void eeprom_update_block(void const* ram, void* eeprom, size_t count);
// NOLINTNEXTLINE(readability-identifier-naming)
bool eeprom_is_ready();
// Ends the write under way at once: `busy` is false after it.
// NOLINTNEXTLINE(readability-identifier-naming)
void eeprom_busy_wait();
// NOLINTNEXTLINE(readability-identifier-naming)
uint8_t eeprom_read_byte(uint8_t const* eeprom);
// NOLINTNEXTLINE(readability-identifier-naming)
void eeprom_write_byte(uint8_t* eeprom, uint8_t value);

#endif  // LEDCUBE_TEST_MOCK_AVR_EEPROM_H_
