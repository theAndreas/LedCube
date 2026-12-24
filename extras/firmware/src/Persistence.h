// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// The settings kept in the EEPROM across a reset, as Wordclock keeps its own.

#ifndef LEDCUBE_EXTRAS_FIRMWARE_SRC_PERSISTENCE_H_
#define LEDCUBE_EXTRAS_FIRMWARE_SRC_PERSISTENCE_H_

#include <Utl.h>
#include <stddef.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/reference_wrapper.h>
#include <utl/string_view.h>

#include "Settings.h"
#include "ledcube/attributes.h"

namespace firmware {

/*
 * What the EEPROM keeps: the brightness, what the cube shows, the playlist or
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

/*
 * Reads the block the EEPROM keeps into `stored`. Whether it is one this
 * firmware sealed, of its version, whole, and of an effect and a length of the
 * text it has.
 */
bool ReadStored(StoredSettings& stored);

// Writes `stored` to the EEPROM, the bytes that differ alone, as each write
// wears a cell, and waits for it: 3.4 ms a byte, some 0.7 s for a whole block.
void WriteStored(StoredSettings const& stored);

/*
 * A write of a block that waits for nothing: a byte a step, so that the show
 * goes on and the serial port is read meanwhile (H-1). It keeps the block, so
 * that what is written is of one moment.
 */
class StoredWrite {
 public:
  // Begins to write `stored`, in place of a write under way.
  void Start(StoredSettings const& stored);

  // Writes the next byte that differs, if there is one, and none while the
  // EEPROM is busy with the one before.
  void Step();

  // Leaves what is not yet written of a write under way.
  void Stop() { next_ = sizeof(StoredSettings); }

  LEDCUBE_NODISCARD bool IsDone() const {
    return next_ == sizeof(StoredSettings);
  }

 private:
  StoredSettings stored_{};
  // The index of the byte to compare next, the block's size once done.
  size_t next_{sizeof(StoredSettings)};
};

/*
 * Keeps the settings of a Show and of TheSettings() in the EEPROM: they are
 * read from where they are kept, rather than marked as changed, so that none
 * is forgotten, and compared with what the EEPROM holds, so that the bytes
 * that differ alone are written. It takes 206 bytes of RAM on the AVR, 198 of
 * them the block of a write under way.
 */
template <typename Show>
class Persistence {
 public:
  explicit Persistence(Show& show) : show_{show} {}

  /*
   * Restores the settings the EEPROM keeps, the playlist shuffled by `seed`
   * where it was; where it keeps none of this firmware, the show keeps its own.
   * Before the show's first update, with the cube begun.
   */
  void Load(uint32_t seed) {
    StoredSettings stored{};
    if (ReadStored(stored)) {
      Apply(stored, seed);
    }
  }

  /*
   * Every 2 s of `now`, a time of millis(), begins to write the settings, so
   * that a burst of messages is one write, and goes on by a byte an update; a
   * write that takes longer than 2 s is ended first. A new EEPROM, or one of a
   * block this firmware does not read, takes the settings it started with at
   * the first.
   */
  void Update(uint32_t now) {
    bool const due{(now - checked_) >= kMillisecondsPerCheck};
    if (due && write_.IsDone()) {
      checked_ = now;
      write_.Start(Gather());
    }
    write_.Step();
  }

  // Writes the settings at once, as before the cube is unplugged, and returns
  // once they are written, so that the answer to the message says so.
  void Save() {
    write_.Stop();
    WriteStored(Gather());
  }

 private:
  static constexpr uint32_t kMillisecondsPerCheck{2000u};

  static uint8_t AsNumber(bool value) { return value ? 1u : 0u; }

  LEDCUBE_NODISCARD StoredSettings Gather() const {
    Settings const& settings{TheSettings()};
    Show const& show{show_.get()};
    StoredSettings stored{};
    stored.effect_speeds = settings.effect_speeds;
    stored.text_speeds = settings.text_speeds;
    // The text alone, the rest of the buffer zeros, so that a byte left of a
    // longer text before is no difference.
    for (size_t index{0u}; index < settings.text_length; index++) {
      stored.text[index] = settings.text[index];
    }
    stored.text_length = settings.text_length;
    stored.brightness = show.brightness();
    stored.playlist_shown = AsNumber(show.IsPlaylistShown());
    stored.shuffled = AsNumber(show.IsShuffled());
    stored.effect = show.effect();
    Seal(stored);
    return stored;
  }

  void Apply(StoredSettings const& stored, uint32_t seed) {
    Settings& settings{TheSettings()};
    Show& show{show_.get()};
    settings.effect_speeds = stored.effect_speeds;
    settings.text_speeds = stored.text_speeds;
    show.SetText(utl::string_view{stored.text.data(), stored.text_length});
    // Cannot fail: the cube is begun, and dims in 256 levels by OE.
    ledcube::Discard(show.SetBrightness(stored.brightness));
    show.PlayEffect(stored.effect);
    if (stored.playlist_shown != 0u) {
      show.ShowPlaylist();
    }
    if (stored.shuffled != 0u) {
      show.Shuffle(seed);
    }
  }

  utl::reference_wrapper<Show> show_;
  uint32_t checked_{0u};
  StoredWrite write_;
};

}  // namespace firmware

#endif  // LEDCUBE_EXTRAS_FIRMWARE_SRC_PERSISTENCE_H_
