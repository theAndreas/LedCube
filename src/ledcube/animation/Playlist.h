// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Playlist, which plays animations one after another, each for a time.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_ANIMATION_PLAYLIST_H_
#define LEDCUBE_SRC_LEDCUBE_ANIMATION_PLAYLIST_H_

#include <Utl.h>
#include <stddef.h>
#include <stdint.h>
#include <utl/flash_span.h>

#include "ledcube/Error.h"
#include "ledcube/animation/Player.h"
#include "ledcube/attributes.h"

namespace ledcube {

/*! \brief An entry of a playlist: which animation, how long, how often. */
// No member initializers: in C++11 they would make it no aggregate, and a
// table of `{{0, 30, 0}, {1, 0, 3}}` would not compile. The runs come last,
// so that an entry of an animation and its seconds alone, `{0, 30}`, plays it
// for its seconds, anew at each end.
struct PlaylistEntry {
  uint8_t animation; /*!< Its index among the Playlist's, from 0. */
  /*!
   * \brief How long it plays at most, up to 65535 s, 18 hours; 0 for no limit,
   *        as long as its runs take.
   */
  uint16_t seconds;
  /*!
   * \brief How often it plays its animation, each time to its end, as IsDone()
   *        says; 0 to start it anew at each end until its seconds.
   *
   * An entry of 0 runs and 0 s, or of 0 s and an animation that is never
   * done, plays on for good: the Playlist moves past it no more.
   */
  uint8_t runs;
};

/*!
 * \brief Plays the animations of a table in flash one after another, each for
 *        the runs and seconds of its entry, and from the first again after the
 *        last.
 *
 * Each entry names an animation by its index among `Animations` and starts
 * it anew by its default constructor, as Player::StartAt() does; once the
 * animation is done, the entry starts it anew for its next run, or the next
 * entry starts, as Wordclock starts its animations. An entry ends after its
 * runs or its seconds, whichever come first, and one of an animation that is
 * never done, as SineWave, after its seconds. The table lies in flash, 4
 * bytes an entry, and the Playlist in RAM takes a Player and 13 bytes more
 * on the AVR.
 *
 * \code{.cpp}
 * // The wave for 30 s, then the greeting three times, and again.
 * constexpr utl::array<ledcube::PlaylistEntry, 2> kShow PROGMEM{
 *     {{0, 30, 0}, {1, 0, 3}}};
 * ledcube::Playlist<ledcube::SineWave, Greeting> playlist{
 *     utl::flash_span<ledcube::PlaylistEntry>{kShow}};
 *
 * void loop() {
 *   // kWrongState while the frame drawn before waits to be shown.
 *   ledcube::Discard(playlist.Update(cube, millis()));
 * }
 * \endcode
 *
 * \tparam Animations The animations its entries name, each with a default
 *                    constructor, as Player::StartAt() asks.
 */
template <typename... Animations>
class Playlist {
 public:
  /*!
   * \brief Makes a playlist of `entries`, which it plays from the first at its
   *        first Update().
   *
   * \param[in] entries The entries, in flash, which outlive the playlist.
   */
  constexpr explicit Playlist(utl::flash_span<PlaylistEntry> entries)
      : entries_{entries} {}

  /*!
   * \brief Starts the next entry once the one it plays has had its runs or its
   *        seconds, or its animation anew for its next run, then steps and
   *        draws the animation as Player::Update() does.
   *
   * Called often, from `loop()`, with a millisecond clock, as `millis()`; the
   * first call starts the first entry. The seconds are counted from the
   * Update() that started the entry, right across the clock's overflow, and
   * a run ends at the call after the one at which its animation is done.
   *
   * \tparam Cube A LedCube.
   * \param[in,out] cube The cube to draw on.
   * \param[in] now The time, in milliseconds.
   * \return Error::kNone, also for a playlist of no entries, which draws
   *         nothing; Error::kOutOfRange at the call that starts an entry naming
   *         an animation beyond `Animations`, which draws nothing, so that the
   *         frame shown before stays, and the next entry starts at the next
   *         call; or Error::kWrongState as Player::Update() returns it.
   */
  template <typename Cube>
  LEDCUBE_NODISCARD Error Update(Cube& cube, uint32_t now) {
    if (entries_.empty()) {
      return Error::kNone;
    }
    Next const next{WhatNext(now)};
    if (next == Next::kNextEntry) {
      size_t const position{begun_ ? NextPosition() : size_t{0u}};
      begun_ = true;
      started_ = now;
      Error const started{StartEntry(position)};
      if (started != Error::kNone) {
        return started;
      }
    } else if (next == Next::kNextRun) {
      StartNextRun();
    } else {
      // The entry plays on.
    }
    return player_.Update(cube, now);
  }

 private:
  static constexpr uint32_t kMillisecondsPerSecond{1000u};

  // What the entry it plays needs at a call.
  enum class Next : uint8_t { kPlayOn, kNextRun, kNextEntry };

  Next WhatNext(uint32_t now) const {
    Next next{Next::kPlayOn};
    if (!begun_ || failed_ || IsTimeUp(now)) {
      next = Next::kNextEntry;
    } else if (player_.IsDone()) {
      next = IsLastRun() ? Next::kNextEntry : Next::kNextRun;
    } else {
      // Its animation runs on.
    }
    return next;
  }

  // Starts the entry at `position`; one of an animation it has not is
  // failed_, and the next starts at the next call, before the Player, which
  // kept the animation before, is updated again.
  Error StartEntry(size_t position) {
    position_ = position;
    runs_ = 0u;
    Error const started{player_.StartAt(entries_[position_].animation)};
    failed_ = started != Error::kNone;
    return started;
  }

  void StartNextRun() {
    runs_ = static_cast<uint8_t>(runs_ + 1u);
    // Cannot fail: the same index started the entry.
    Discard(player_.StartAt(entries_[position_].animation));
  }

  // Whether the entry it plays has had its seconds, as a difference, which
  // holds across the clock's overflow (H-2); never for one of 0 s.
  bool IsTimeUp(uint32_t now) const {
    // Widened first: on the AVR an int of 16 bits would wrap at 66 s.
    uint32_t const seconds{entries_[position_].seconds};
    uint32_t const duration{seconds * kMillisecondsPerSecond};
    uint32_t const elapsed{now - started_};
    return (seconds != 0u) && (elapsed >= duration);
  }

  // Whether the run that ended was the entry's last; never for one of 0
  // runs, which starts anew until its seconds.
  bool IsLastRun() const {
    uint8_t const runs{entries_[position_].runs};
    uint16_t const done{static_cast<uint16_t>(runs_ + 1u)};
    return (runs != 0u) && (done >= runs);
  }

  size_t NextPosition() const {
    size_t const next{position_ + 1u};
    return (next < entries_.size()) ? next : size_t{0u};
  }

  Player<Animations...> player_{};
  utl::flash_span<PlaylistEntry> entries_;
  // When the entry it plays started, from the Update() that started it.
  uint32_t started_{0u};
  // The entry it plays, as wide as the table's size, so that it reaches
  // every entry.
  size_t position_{0u};
  // The runs of the entry that have ended, before the one that plays.
  uint8_t runs_{0u};
  // Whether the first Update() has started the first entry.
  bool begun_{false};
  // Whether the entry it plays names an animation it has not.
  bool failed_{false};
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_ANIMATION_PLAYLIST_H_
