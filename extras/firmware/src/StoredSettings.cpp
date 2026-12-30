// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "StoredSettings.h"

#include <Utl.h>
#include <stddef.h>
#include <stdint.h>
#include <utl/span.h>

#include "Crc16.h"
#include "Settings.h"

namespace firmware {

namespace {

// 'L' and 'C': with the version, it tells a block of this firmware from what
// a new part or another sketch leaves where it lies.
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
 *   12  the speeds of 114 effects, no longer 110
 *   13  the speeds of 118 effects, no longer 114
 *   14  the speeds of 122 effects, no longer 118
 *   15  the speeds of 126 effects, no longer 122
 *   16  the speeds of 130 effects, no longer 126
 *   17  the speeds of 134 effects, no longer 130
 *   18  the speeds of 138 effects, no longer 134
 *   19  the speeds of 142 effects, no longer 138
 *   20  the speeds of 146 effects, no longer 142
 *   21  the speeds of 150 effects, no longer 146
 *   22  the speeds of 154 effects, no longer 150
 *   23  the speeds of 158 effects, no longer 154
 *   24  the speeds of 162 effects, no longer 158
 *   25  the speeds of 164 effects, no longer 162
 *   26  the speeds of 168 effects, no longer 164
 */
constexpr uint8_t kVersion{26u};

}  // namespace

utl::span<uint8_t const> BytesOf(StoredSettings const& stored) {
  // T-9: the block as the bytes it is kept in, a struct of plain values.
  // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
  return {reinterpret_cast<uint8_t const*>(&stored), sizeof(stored)};
}

utl::span<uint8_t> BytesOf(StoredSettings& stored) {
  // T-9: as above; each pattern of bits is a value of its members.
  // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
  return {reinterpret_cast<uint8_t*>(&stored), sizeof(stored)};
}

uint16_t ChecksumOf(StoredSettings const& stored) {
  constexpr size_t kFirst{offsetof(StoredSettings, checksum)};
  constexpr size_t kBehind{kFirst + sizeof(stored.checksum)};
  utl::span<uint8_t const> const bytes{BytesOf(stored)};
  Crc16 crc;
  for (size_t index{0u}; index < bytes.size(); index++) {
    bool const own{(index >= kFirst) && (index < kBehind)};
    if (!own) {
      crc.Update(bytes[index]);
    }
  }
  return crc.value();
}

void Seal(StoredSettings& stored) {
  stored.magic = kMagic;
  stored.version = kVersion;
  stored.checksum = ChecksumOf(stored);
}

bool IsReadable(StoredSettings const& stored) {
  bool const sealed{(stored.magic == kMagic) && (stored.version == kVersion)};
  bool const whole{stored.checksum == ChecksumOf(stored)};
  bool const in_range{(stored.effect < kEffects) &&
                      (stored.text_length <= kTextCapacity)};
  return sealed && whole && in_range;
}

}  // namespace firmware
