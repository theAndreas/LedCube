// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "EepromStorage.h"

#if defined(__AVR__) || !defined(ARDUINO)

#include <Utl.h>
#include <avr/eeprom.h>
#include <stddef.h>
#include <stdint.h>
#include <utl/span.h>

#include "StoredSettings.h"

namespace firmware {

namespace {

// Where the block lies in the EEPROM.
constexpr uintptr_t kAddress{0u};

static_assert(sizeof(StoredSettings) <= (E2END + 1u),
              "The settings kept do not fit the EEPROM.");

// The address avr-libc takes of the EEPROM, a number in a pointer: that of the
// byte `index` of the block.
void* Eeprom(size_t index = 0u) {
  // T-9: avr-libc's interface, which reads no RAM by it.
  // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast,performance-no-int-to-ptr)
  return reinterpret_cast<void*>(kAddress + index);
}

}  // namespace

bool ReadStored(StoredSettings& stored) {
  eeprom_read_block(&stored, Eeprom(), sizeof(stored));
  return IsReadable(stored);
}

void WriteStored(StoredSettings const& stored) {
  eeprom_update_block(&stored, Eeprom(), sizeof(stored));
  // avr-libc waits before each byte, and not after the last.
  eeprom_busy_wait();
}

void EepromStorage::Start(StoredSettings const& stored) {
  stored_ = stored;
  next_ = 0u;
}

void EepromStorage::Step() {
  if (IsDone() || !eeprom_is_ready()) {
    return;
  }
  utl::span<uint8_t const> const bytes{BytesOf(stored_)};
  bool written{false};
  while (!written && !IsDone()) {
    auto* const cell{static_cast<uint8_t*>(Eeprom(next_))};
    uint8_t const value{bytes[next_]};
    if (eeprom_read_byte(cell) != value) {
      eeprom_write_byte(cell, value);
      written = true;
    }
    next_++;
  }
}

void EepromStorage::Finish() {
  WriteStored(stored_);
  next_ = sizeof(StoredSettings);
}

}  // namespace firmware

#endif  // An AVR or the host
