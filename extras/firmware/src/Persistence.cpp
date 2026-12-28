// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Persistence.h"

#include <Utl.h>
#include <avr/eeprom.h>
#include <stddef.h>
#include <stdint.h>
#include <util/crc16.h>
#include <utl/span.h>

#include "Settings.h"

namespace firmware {

namespace {

// 'L' and 'C': with the version, it tells a block of this firmware from what
// a new part or another sketch leaves in the EEPROM.
constexpr uint16_t kMagic{0x4C43u};
/*
 * Raised with each change of StoredSettings, so that a block of another
 * layout is not read as this one; the firmware then starts on its own
 * settings, as it has no way to convert one.
 *   1  the first layout
 *   2  the speeds of 66 effects, no longer 38
 *   3  a CRC of 16 bits, no longer a sum of 8
 *   4  the speeds of 74 effects, no longer 66
 *   5  the speeds of 79 effects, no longer 74
 *   6  the speeds of 84 effects, no longer 79
 *   7  the speeds of 92 effects, no longer 84
 *   8  the speeds of 98 effects, no longer 92
 *   9  the speeds of 102 effects, no longer 98
 *   10  the speeds of 106 effects, no longer 102
 *   11  the speeds of 110 effects, no longer 106
 */
constexpr uint8_t kVersion{11u};

// Where avr-libc begins its CRC, so that zeros at the front count too.
constexpr uint16_t kCrcStart{0xFFFFu};

// Where the block lies in the EEPROM.
constexpr uintptr_t kAddress{0u};

static_assert(sizeof(StoredSettings) <= (E2END + 1u),
              "The settings kept do not fit the EEPROM.");

// The bytes of `stored`, its padding among them, as a byte may read any
// object.
utl::span<uint8_t const> BytesOf(StoredSettings const& stored) {
  // T-9: the block as the bytes it is kept in, a struct of plain values.
  // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
  return {reinterpret_cast<uint8_t const*>(&stored), sizeof(stored)};
}

// The address avr-libc takes of the EEPROM, a number in a pointer: that of the
// byte `index` of the block.
void* Eeprom(size_t index = 0u) {
  // T-9: avr-libc's interface, which reads no RAM by it.
  // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast,performance-no-int-to-ptr)
  return reinterpret_cast<void*>(kAddress + index);
}

}  // namespace

uint16_t ChecksumOf(StoredSettings const& stored) {
  constexpr size_t kFirst{offsetof(StoredSettings, checksum)};
  constexpr size_t kBehind{kFirst + sizeof(stored.checksum)};
  utl::span<uint8_t const> const bytes{BytesOf(stored)};
  uint16_t crc{kCrcStart};
  for (size_t index{0u}; index < bytes.size(); index++) {
    bool const own{(index >= kFirst) && (index < kBehind)};
    if (!own) {
      crc = _crc_ccitt_update(crc, bytes[index]);
    }
  }
  return crc;
}

void Seal(StoredSettings& stored) {
  stored.magic = kMagic;
  stored.version = kVersion;
  stored.checksum = ChecksumOf(stored);
}

bool ReadStored(StoredSettings& stored) {
  eeprom_read_block(&stored, Eeprom(), sizeof(stored));
  bool const sealed{(stored.magic == kMagic) && (stored.version == kVersion)};
  bool const whole{stored.checksum == ChecksumOf(stored)};
  bool const in_range{(stored.effect < kEffects) &&
                      (stored.text_length <= kTextCapacity)};
  return sealed && whole && in_range;
}

void WriteStored(StoredSettings const& stored) {
  eeprom_update_block(&stored, Eeprom(), sizeof(stored));
  // avr-libc waits before each byte, and not after the last.
  eeprom_busy_wait();
}

void StoredWrite::Start(StoredSettings const& stored) {
  stored_ = stored;
  next_ = 0u;
}

void StoredWrite::Step() {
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

}  // namespace firmware
