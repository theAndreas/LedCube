// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "avr/eeprom.h"

#include <stddef.h>
#include <stdint.h>
#include <utl/span.h>

MockEeprom mock_eeprom;

namespace {

// The offset avr-libc takes as an address of the EEPROM.
size_t OffsetOf(void const* eeprom) {
  // T-9: the address avr-libc takes, a number in a pointer, as the number.
  // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
  return static_cast<size_t>(reinterpret_cast<uintptr_t>(eeprom));
}

}  // namespace

void MockEeprom::Erase() {
  bytes.fill(0xFFu);
  writes = 0u;
}

// avr-libc's signatures, of their order and their constness.
// NOLINTNEXTLINE(bugprone-easily-swappable-parameters)
void eeprom_read_block(void* ram, void const* eeprom, size_t count) {
  size_t const offset{OffsetOf(eeprom)};
  utl::span<uint8_t> const target{static_cast<uint8_t*>(ram), count};
  for (size_t index{0u}; index < count; index++) {
    target[index] = mock_eeprom.bytes.at(offset + index);
  }
}

// NOLINTNEXTLINE(bugprone-easily-swappable-parameters,misc-const-correctness)
void eeprom_update_block(void const* ram, void* eeprom, size_t count) {
  size_t const offset{OffsetOf(eeprom)};
  utl::span<uint8_t const> const source{static_cast<uint8_t const*>(ram),
                                        count};
  for (size_t index{0u}; index < count; index++) {
    uint8_t& cell{mock_eeprom.bytes.at(offset + index)};
    if (cell != source[index]) {
      cell = source[index];
      mock_eeprom.writes++;
    }
  }
}
