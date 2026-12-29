// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// The settings kept in flash, where a board has no EEPROM.

#ifndef LEDCUBE_EXTRAS_FIRMWARE_SRC_FLASHLOG_H_
#define LEDCUBE_EXTRAS_FIRMWARE_SRC_FLASHLOG_H_

#include <Utl.h>
#include <stddef.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/attributes.h>
#include <utl/bit.h>
#include <utl/divide_up.h>
#include <utl/reference_wrapper.h>
#include <utl/span.h>

#include "FlashAddress.h"
#include "StoredSettings.h"

namespace firmware {

/*
 * The storage of a Persistence in two sectors of flash, which can be written a
 * word at a time but only erased as a whole: that wears a sector, and takes a
 * second or two in which the controller stands still. So each block is written
 * behind the one before, a log, and a sector is erased only once the other is
 * full, after some 400 changes in 128 KB. What is kept lies in the other then,
 * so that a loss of power, whenever it comes, leaves the block before.
 *
 * A record of the log is the number of the block, counted from 1, that number
 * inverted, and the block: the whole one of the greatest number is what is
 * kept. An erase cut short only sets bits, so that a number it changed no
 * longer is the inverse of its twin.
 *
 * `Flash` is the two sectors: kWordsPerSector, in words of 32 bits;
 * Read(address); Program(address, value), of a word that is erased; and
 * Erase(sector), after which each word reads as kErasedWord.
 */
template <typename Flash>
class FlashLog {
 public:
  static constexpr uint32_t kErasedWord{0xFFFFFFFFu};
  static constexpr size_t kWordsPerBlock{
      utl::DivideUp(sizeof(StoredSettings), sizeof(uint32_t))};
  static constexpr size_t kWordsPerRecord{2u + kWordsPerBlock};
  // The records a sector takes until it is full.
  static constexpr size_t kSlots{Flash::kWordsPerSector / kWordsPerRecord};

  explicit FlashLog(Flash& flash) : flash_{flash} {}

  // Reads the block kept into `stored`, and returns whether there is one.
  // Once, before the first write, which goes behind it.
  bool Read(StoredSettings& stored) {
    for (uint8_t sector{0u}; sector < kSectors; sector++) {
      FindNewestOf(sector, stored);
    }
    free_slot_ = FindFreeSlot(sector_);
    return number_ > 0u;
  }

  /*
   * Begins to write `stored`, unless it is what is kept already. What is
   * written of a write under way stays behind as a record that is not whole.
   */
  void Start(StoredSettings const& stored) {
    if (!IsDone() && (next_ > 0u)) {
      free_slot_++;
    }
    Record const record{ToRecord(number_ + 1u, stored)};
    bool const kept{(number_ > 0u) && HoldSameBlock(record, newest_)};
    record_ = record;
    next_ = (kept || broken_) ? kWordsPerRecord : 0u;
  }

  // Writes the next word, some 16 us, unless the sector is full.
  void Step() {
    if (IsDone() || NeedsErase()) {
      return;
    }
    size_t const word{FirstWordOf(free_slot_) + next_};
    flash_.get().Program({sector_, word}, record_[next_]);
    next_++;
    if (IsDone()) {
      // Read back: a block the flash did not take is written anew by the next
      // write, into the next slot.
      if (ReadRecord(sector_, free_slot_) == record_) {
        newest_ = record_;
        number_++;
      }
      free_slot_++;
    }
  }

  // Writes what is left of the write under way.
  void Finish() {
    for (size_t left{kWordsPerRecord - next_}; left > 0u; left--) {
      Step();
    }
  }

  UTL_NODISCARD bool IsDone() const { return next_ == kWordsPerRecord; }

  // Whether the write under way waits for Erase(), as the sector is full.
  UTL_NODISCARD bool NeedsErase() const {
    return !IsDone() && (free_slot_ >= kSlots);
  }

  /*
   * Erases the other sector, which holds older blocks alone, and goes on
   * there, while the controller stands still. Where its flash is worn and not
   * all of it is erased, the write is given up, and so is each later one, as
   * each would only erase again.
   */
  void Erase() {
    uint8_t const other{static_cast<uint8_t>(kSectors - 1u - sector_)};
    flash_.get().Erase(other);
    if (FindFreeSlot(other) == 0u) {
      sector_ = other;
      free_slot_ = 0u;
    } else {
      broken_ = true;
      next_ = kWordsPerRecord;
    }
  }

 private:
  using Bits = utl::Bit<uint32_t>;
  using Record = utl::array<uint32_t, kWordsPerRecord>;

  static constexpr uint8_t kSectors{2u};
  static constexpr uint8_t kBitsPerByte{8u};
  static constexpr size_t kFirstOfBlock{kWordsPerRecord - kWordsPerBlock};

  static constexpr size_t FirstWordOf(size_t slot) {
    return slot * kWordsPerRecord;
  }
  // Where the byte `index` of a block lies in its record, the lowest first.
  static constexpr size_t WordOf(size_t index) {
    return kFirstOfBlock + (index / sizeof(uint32_t));
  }
  static constexpr uint8_t ShiftOf(size_t index) {
    return static_cast<uint8_t>((index % sizeof(uint32_t)) * kBitsPerByte);
  }

  static Record ToRecord(uint32_t number, StoredSettings const& stored) {
    Record record{};
    record[0] = number;
    record[1] = Bits::Invert(number);
    utl::span<uint8_t const> const bytes{BytesOf(stored)};
    for (size_t index{0u}; index < bytes.size(); index++) {
      uint32_t& word{record[WordOf(index)]};
      word += Bits::ShiftUp(bytes[index], ShiftOf(index));
    }
    return record;
  }

  static StoredSettings ToSettings(Record const& record) {
    StoredSettings stored{};
    utl::span<uint8_t> const bytes{BytesOf(stored)};
    for (size_t index{0u}; index < bytes.size(); index++) {
      uint32_t const shifted{
          Bits::ShiftDown(record[WordOf(index)], ShiftOf(index))};
      bytes[index] = static_cast<uint8_t>(shifted);
    }
    return stored;
  }

  static bool HoldSameBlock(Record const& a, Record const& b) {
    for (size_t index{kFirstOfBlock}; index < kWordsPerRecord; index++) {
      if (a[index] != b[index]) {
        return false;
      }
    }
    return true;
  }

  UTL_NODISCARD Record ReadRecord(uint8_t sector, size_t slot) const {
    Record record{};
    for (size_t index{0u}; index < kWordsPerRecord; index++) {
      record[index] = flash_.get().Read({sector, FirstWordOf(slot) + index});
    }
    return record;
  }

  UTL_NODISCARD bool IsErased(uint8_t sector, size_t slot) const {
    Record erased{};
    erased.fill(kErasedWord);
    return ReadRecord(sector, slot) == erased;
  }

  // Takes the newest block of `sector` for the one kept, and into `stored`,
  // where it is newer than that: from the end, where the newest lie.
  void FindNewestOf(uint8_t sector, StoredSettings& stored) {
    for (size_t slot{kSlots}; slot > 0u; slot--) {
      Record const record{ReadRecord(sector, slot - 1u)};
      bool const numbered{record[1] == Bits::Invert(record[0])};
      if (numbered && (record[0] > number_)) {
        StoredSettings const settings{ToSettings(record)};
        if (IsReadable(settings)) {
          stored = settings;
          newest_ = record;
          number_ = record[0];
          sector_ = sector;
        }
      }
    }
  }

  // The slot of `sector` behind the last that is not erased, kSlots where none
  // is left.
  UTL_NODISCARD size_t FindFreeSlot(uint8_t sector) const {
    for (size_t slot{kSlots}; slot > 0u; slot--) {
      if (!IsErased(sector, slot - 1u)) {
        return slot;
      }
    }
    return 0u;
  }

  utl::reference_wrapper<Flash> flash_;
  // The record to write, and the index of its next word, its size once done.
  Record record_{};
  size_t next_{kWordsPerRecord};
  // The record of the block kept, and its number, 0 where none is.
  Record newest_{};
  uint32_t number_{0u};
  // Where the next record goes, the slot kSlots once the sector is full.
  uint8_t sector_{0u};
  size_t free_slot_{0u};
  bool broken_{false};
};

}  // namespace firmware

#endif  // LEDCUBE_EXTRAS_FIRMWARE_SRC_FLASHLOG_H_
