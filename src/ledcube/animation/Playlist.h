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

/*! \brief An entry of a playlist: which animation, and for how long. */
// No member initializers: in C++11 they would make it no aggregate, and a
// table of `{{0, 30}, {1, 20}}` would not compile.
struct PlaylistEntry {
  uint8_t animation; /*!< Its index among the Playlist's, from 0. */
  uint16_t seconds;  /*!< How long it plays, up to 65535 s, 18 hours. */
};

/*!
 * \brief Plays the animations of a table in flash one after another, each for
 *        the seconds of its entry, and from the first again after the last.
 *
 * Each entry names an animation by its index among `Animations` and starts
 * it anew by its default constructor, its time at 0, as Player::StartAt()
 * does. The table lies in flash, 3 bytes an entry, and the Playlist in RAM
 * takes a Player and 11 bytes more on the AVR.
 *
 * \code{.cpp}
 * // The wave for 30 s, then the rain for 20 s, and again.
 * constexpr utl::array<ledcube::PlaylistEntry, 2> kShow PROGMEM{
 *     {{0, 30}, {1, 20}}};
 * ledcube::Playlist<ledcube::SineWave, Rain> playlist{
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
   * \brief Starts the next entry once the one it plays has had its seconds,
   *        then ticks and draws its animation as Player::Update() does.
   *
   * Called often, from `loop()`, with a millisecond clock, as `millis()`; the
   * first call starts the first entry. The seconds are counted from the
   * Update() that started the entry, right across the clock's overflow; an
   * entry of 0 s plays until the next call.
   *
   * \tparam Cube A LedCube.
   * \param[in,out] cube The cube to draw on.
   * \param[in] now The time, in milliseconds.
   * \return Error::kNone, also for a playlist of no entries, which draws
   *         nothing; Error::kOutOfRange at the call that starts an entry naming
   *         an animation beyond `Animations`, which draws nothing for its
   *         seconds, so that the frame shown before stays; or
   *         Error::kWrongState as Player::Update() returns it.
   */
  template <typename Cube>
  LEDCUBE_NODISCARD Error Update(Cube& cube, uint32_t now) {
    if (entries_.empty()) {
      return Error::kNone;
    }
    bool const due{!begun_ || IsOver(now)};
    if (due) {
      size_t const position{begun_ ? NextPosition() : size_t{0u}};
      begun_ = true;
      started_ = now;
      Error const started{StartEntry(position)};
      if (started != Error::kNone) {
        return started;
      }
    }
    return player_.Update(cube, now);
  }

 private:
  static constexpr uint32_t kMillisecondsPerSecond{1000u};

  // Starts the entry at `position`; one of an animation it has not plays
  // none.
  Error StartEntry(size_t position) {
    position_ = position;
    Error const started{player_.StartAt(entries_[position_].animation)};
    if (started != Error::kNone) {
      player_.Stop();
    }
    return started;
  }

  // Whether the entry it plays has had its seconds, as a difference, which
  // holds across the clock's overflow (H-2).
  bool IsOver(uint32_t now) const {
    // Widened first: on the AVR an int of 16 bits would wrap at 66 s.
    uint32_t const seconds{entries_[position_].seconds};
    uint32_t const duration{seconds * kMillisecondsPerSecond};
    uint32_t const elapsed{now - started_};
    return elapsed >= duration;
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
  // Whether the first Update() has started the first entry.
  bool begun_{false};
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_ANIMATION_PLAYLIST_H_
