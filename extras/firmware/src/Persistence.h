// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// The settings kept across a reset, as Wordclock keeps its own.

#ifndef LEDCUBE_EXTRAS_FIRMWARE_SRC_PERSISTENCE_H_
#define LEDCUBE_EXTRAS_FIRMWARE_SRC_PERSISTENCE_H_

#include <Utl.h>
#include <stddef.h>
#include <stdint.h>
#include <utl/attributes.h>
#include <utl/reference_wrapper.h>
#include <utl/string_view.h>

#include "Settings.h"
#include "StoredSettings.h"

namespace firmware {

/*
 * Keeps the settings of a Show and of TheSettings() in `Storage`, an
 * EepromStorage or a FlashLog: they are read from where they lie, rather than
 * marked as changed, so that none is forgotten, and the storage compares them
 * with what it holds, so that what stays the same is not written again.
 */
template <typename Show, typename Storage>
class Persistence {
 public:
  Persistence(Show& show, Storage& storage) : show_{show}, storage_{storage} {}

  /*
   * Restores the settings the storage keeps, the playlist shuffled by `seed`
   * where it was; where it keeps none of this firmware, the show keeps its own.
   * Before the show's first update, with the cube begun.
   */
  void Load(uint32_t seed) {
    StoredSettings stored{};
    if (storage_.get().Read(stored)) {
      Apply(stored, seed);
    }
  }

  /*
   * Every 2 s of `now`, a time of millis(), begins to write the settings, so
   * that a burst of messages is one write, and goes on by a step an update; a
   * write that takes longer than 2 s is ended first. A new board, or one of a
   * block this firmware does not read, takes the settings it started with at
   * the first.
   */
  void Update(uint32_t now) {
    bool const due{(now - checked_) >= kMillisecondsPerCheck};
    if (due && storage_.get().IsDone()) {
      checked_ = now;
      Start();
    }
    storage_.get().Step();
  }

  // Writes the settings at once, as before the cube is unplugged, and returns
  // once they are written, so that the answer to the message says so.
  void Save() {
    Start();
    storage_.get().Finish();
  }

 private:
  static constexpr uint32_t kMillisecondsPerCheck{2000u};

  static uint8_t AsNumber(bool value) { return value ? 1u : 0u; }

  /*
   * Begins to write the settings, in place of a write under way. A storage
   * that is full is erased first, with the cube dark: the controller stands
   * still meanwhile, and would leave one layer lit all the time.
   */
  void Start() {
    Storage& storage{storage_.get()};
    storage.Start(Gather());
    if (storage.NeedsErase()) {
      Show& show{show_.get()};
      bool const running{show.IsRunning()};
      // Neither can fail: the cube is begun, and runs where the show does.
      utl::Discard(show.Halt());
      storage.Erase();
      if (running) {
        utl::Discard(show.Run());
      }
    }
  }

  UTL_NODISCARD StoredSettings Gather() const {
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
    // Cannot fail: the cube is begun, and the show takes each of 256 levels.
    utl::Discard(show.SetBrightness(stored.brightness));
    show.PlayEffect(stored.effect);
    if (stored.playlist_shown != 0u) {
      show.ShowPlaylist();
    }
    if (stored.shuffled != 0u) {
      show.Shuffle(seed);
    }
  }

  utl::reference_wrapper<Show> show_;
  utl::reference_wrapper<Storage> storage_;
  uint32_t checked_{0u};
};

}  // namespace firmware

#endif  // LEDCUBE_EXTRAS_FIRMWARE_SRC_PERSISTENCE_H_
