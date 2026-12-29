// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// The settings kept in the EEPROM of an AVR.

#ifndef LEDCUBE_EXTRAS_FIRMWARE_SRC_EEPROMSTORAGE_H_
#define LEDCUBE_EXTRAS_FIRMWARE_SRC_EEPROMSTORAGE_H_

// Nothing on another board; the tests on the host define no ARDUINO.
#if defined(__AVR__) || !defined(ARDUINO)

#include <Utl.h>
#include <stddef.h>
#include <utl/attributes.h>

#include "StoredSettings.h"

namespace firmware {

// Reads the block the EEPROM keeps into `stored`, and returns whether it is one
// this firmware reads.
bool ReadStored(StoredSettings& stored);

// Writes `stored` to the EEPROM, the bytes that differ alone, as each write
// wears a cell, and waits for it: 3.4 ms a byte, some 0.9 s for a whole block.
void WriteStored(StoredSettings const& stored);

/*
 * The storage of a Persistence in the EEPROM: one block, in its place, of which
 * the bytes that differ alone are written. A write waits for nothing: a byte a
 * step, so that the show goes on and the serial port is read meanwhile (H-1).
 * It keeps the block, so that what is written is of one moment.
 */
class EepromStorage {
 public:
  // Reads the block kept into `stored`, and returns whether there is one.
  static bool Read(StoredSettings& stored) { return ReadStored(stored); }

  // Begins to write `stored`, in place of a write under way.
  void Start(StoredSettings const& stored);

  // Writes the next byte that differs, if there is one, and none while the
  // EEPROM is busy with the one before.
  void Step();

  // Writes what is left of the write under way, and waits for it.
  void Finish();

  UTL_NODISCARD bool IsDone() const { return next_ == sizeof(StoredSettings); }

  // A byte of the EEPROM is written over: it never has to be erased first.
  static constexpr bool NeedsErase() { return false; }
  static void Erase() {}

 private:
  StoredSettings stored_{};
  // The index of the byte to compare next, the block's size once done.
  size_t next_{sizeof(StoredSettings)};
};

}  // namespace firmware

#endif  // An AVR or the host

#endif  // LEDCUBE_EXTRAS_FIRMWARE_SRC_EEPROMSTORAGE_H_
