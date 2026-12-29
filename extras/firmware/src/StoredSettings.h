// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// The settings as they are kept across a reset, a block that tells whether it
// is whole and of this firmware, wherever the board keeps it.

#ifndef LEDCUBE_EXTRAS_FIRMWARE_SRC_STOREDSETTINGS_H_
#define LEDCUBE_EXTRAS_FIRMWARE_SRC_STOREDSETTINGS_H_

#include <Utl.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/span.h>

#include "Settings.h"

namespace firmware {

/*
 * What is kept: the brightness, what the cube shows, the playlist or
 * the effect chosen alone, whether the playlist is shuffled, the speeds and
 * the text. Not the time of day, which would be a write a minute, nor the
 * playlist's favourites, which no message changes.
 *
 * One block of a fixed size, the text in the full size of its buffer, so that
 * it is compared and checked as bytes. The widest members first, so that it has
 * no padding but at its end; each is made of zeros first, so that the padding
 * is a value too.
 */
struct StoredSettings {
  utl::array<uint16_t, kEffects> effect_speeds;
  utl::array<uint16_t, kTextKinds> text_speeds;
  uint16_t magic;
  uint16_t checksum;
  utl::array<char, kTextCapacity> text;
  uint8_t version;
  uint8_t text_length;
  uint8_t brightness;
  uint8_t playlist_shown;  // 1 for the playlist, 0 for the effect alone
  uint8_t shuffled;
  uint8_t effect;
};

// The bytes of `stored`, its padding among them, as a byte may read any
// object.
utl::span<uint8_t const> BytesOf(StoredSettings const& stored);
utl::span<uint8_t> BytesOf(StoredSettings& stored);

/*
 * The CRC of 16 bits of the bytes of `stored` but the checksum's own, which
 * tells a block of a write cut short, some bytes new and some of before: all
 * but one in 65536 of them, where a sum of the bytes misses each change that
 * another makes up for.
 */
uint16_t ChecksumOf(StoredSettings const& stored);

// Marks `stored` as a block of this firmware: its magic, its version and its
// checksum.
void Seal(StoredSettings& stored);

// Whether `stored` is a block this firmware sealed, of its version, whole, and
// of an effect and a length of the text it has.
bool IsReadable(StoredSettings const& stored);

}  // namespace firmware

#endif  // LEDCUBE_EXTRAS_FIRMWARE_SRC_STOREDSETTINGS_H_
