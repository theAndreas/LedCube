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
#include <utl/bit.h>
#include <utl/flash_span.h>
#include <utl/status.h>

#include "ledcube/Error.h"
#include "ledcube/Frame.h"
#include "ledcube/animation/Player.h"
#include "ledcube/animation/Transition.h"
#include "ledcube/animation/TransitionRun.h"
#include "ledcube/attributes.h"
#include "ledcube/math/Xorshift32.h"

namespace ledcube {

/*!
 * \brief An entry of a playlist: which animation, how long, how often, and how
 *        the playlist passes into it.
 */
struct PlaylistEntry {
  /*!
   * \brief Makes an entry, a table of them in flash as
   *        `{{0, 30}, {1, 0, 3}, {0, 30, 0, Transition::kDissolve, 10}}`.
   *
   * The runs come after the seconds and the transition last, so that an entry
   * of an animation and its seconds alone, `{0, 30}`, plays it for its
   * seconds, anew at each end, and is passed into by a cut. A constructor
   * rather than an aggregate: one of five members of which three are left
   * out would make every sketch built with `-Wextra` warn of each.
   *
   * \param[in] animation_index As `animation`.
   * \param[in] seconds_at_most As `seconds`.
   * \param[in] run_count As `runs`.
   * \param[in] passed_into_by As `transition`.
   * \param[in] passing_tenths As `transition_tenths`.
   */
  // FN-3 asks a struct for more than 4 parameters, and FN-16 a type each for
  // neighbours a caller could swap: this constructor makes that struct, its
  // members in the order an aggregate took them. What keeps it from harm: the
  // order is the one a table of entries was written in before, and the tests
  // and SelfCheck read each member back from a table in flash.
  // NOLINTNEXTLINE(readability-function-size,bugprone-easily-swappable-parameters)
  constexpr PlaylistEntry(uint8_t animation_index, uint16_t seconds_at_most,
                          uint8_t run_count = 0u,
                          Transition passed_into_by = Transition::kCut,
                          uint8_t passing_tenths = 0u)
      : animation{animation_index},
        seconds{seconds_at_most},
        runs{run_count},
        transition{passed_into_by},
        transition_tenths{passing_tenths} {}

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
  /*!
   * \brief How the playlist passes into the entry, from the picture shown
   *        before into the animation's first; Transition::kCut, at once, if
   *        left out.
   */
  Transition transition;
  /*!
   * \brief How long the transition takes, in tenths of a second, up to 25.5 s;
   *        0 for a cut. The entry's seconds count from its end.
   */
  uint8_t transition_tenths;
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
 * never done, as SineWave, after its seconds. The table lies in flash, 6
 * bytes an entry, and the Playlist in RAM takes a Player and 38 bytes more
 * on the AVR.
 *
 * An entry's transition turns the picture shown before into the first picture
 * of its animation, which stands still until the transition is over and then
 * starts to move; it draws that picture on an empty frame of 64 bytes on the
 * stack at each Update() meanwhile, so an animation that draws on what it
 * finds goes on from its own picture on dark after a transition, where after
 * a cut it finds the picture before. The next run of an entry starts with no
 * transition. A playlist plays the transitions once UseTransitions() is
 * called, which links their code, some 700 to 800 bytes of flash on the AVR;
 * until then each entry starts by a cut.
 *
 * Shuffle() plays the entries in an order of chance instead, each once a
 * round, as a music player shuffles, for a table of up to 32 entries. It
 * takes about 800 bytes of flash on the AVR, its drawing and the division of
 * 32 bits among them, in a sketch that calls it, and none in one that does
 * not.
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
   *        first Update(), or from one drawn once Shuffle() is called.
   *
   * \param[in] entries The entries, in flash, which outlive the playlist.
   */
  constexpr explicit Playlist(utl::flash_span<PlaylistEntry> entries)
      : entries_{entries} {}

  /*!
   * \brief Starts the next entry once the one it plays has had its runs or its
   *        seconds, or its animation anew for its next run, then steps and
   *        draws the animation as Player::Update() does, or draws the
   *        transition into it while that runs.
   *
   * Called often, from `loop()`, with a millisecond clock, as `millis()`; the
   * first call starts the first entry, or one drawn once Shuffle() is called.
   * The seconds are counted from the Update() that started the entry, or
   * that ended its transition, right across the clock's overflow, and a run
   * ends at the call after the one at which its animation is done.
   *
   * \tparam Cube A LedCube.
   * \param[in,out] cube The cube to draw on.
   * \param[in] now The time, in milliseconds.
   * \return Ok, also for a playlist of no entries, which draws nothing;
   *         Error::kOutOfRange at the call that starts an entry naming an
   *         animation beyond `Animations`, which draws nothing, so that the
   *         frame shown before stays, and the next entry starts at the next
   *         call; or Error::kWrongState as Player::Update() returns it.
   */
  template <typename Cube>
  LEDCUBE_NODISCARD utl::Status Update(Cube& cube, uint32_t now) {
    if (entries_.empty()) {
      return utl::Status::Ok();
    }
    Next const next{WhatNext(now)};
    if (next == Next::kNextEntry) {
      size_t const position{begun_ ? NextPosition() : FirstPosition()};
      begun_ = true;
      started_ = now;
      utl::Status const started{StartEntry(position)};
      if (!started.IsOk()) {
        return started;
      }
      PlaylistEntry const entry{entries_[position_]};
      transition_.Start(now, entry.transition, entry.transition_tenths);
    } else if (next == Next::kNextRun) {
      StartNextRun();
    } else {
      // The entry plays on.
    }
    if (IsPassing()) {
      return DrawTransition(cube, now);
    }
    return player_.Update(cube, now);
  }

  /*!
   * \brief Plays the transitions the entries name, from the next entry on;
   *        until then, each entry starts by a cut.
   *
   * The entry it plays goes on as it began, by a cut.
   *
   * Only here is their code named, as Shuffle() names its drawing: a sketch
   * that never calls it takes none of its flash.
   *
   * \code{.cpp}
   * void setup() {
   *   // ... the cube and Timer1, as the README shows
   *   playlist.UseTransitions();
   * }
   * \endcode
   */
  void UseTransitions() {
    pass_ = &Playlist::Pass;
    // A transition that began while they were off never ran: none now.
    transition_ = internal::TransitionRun{};
  }

  /*!
   * \brief From the next entry on, plays the entries in an order of chance:
   *        each once a round, in another order each round.
   *
   * The first entry of a round is never the last of the round before, where
   * there are two or more, so that none plays twice in a row. Called before
   * the first Update(), it draws the first entry too; called later, the
   * entry that plays counts as played in the round it begins. Called again, it
   * begins a round anew from its seed. The order comes from a Xorshift32 of
   * `seed`: a sketch gives it what differs from one start to the next, as the
   * noise of `analogRead()` of a pin that is not connected, in `setup()`.
   * The generator is the playlist's own, not the one SeedEffects() seeds: so
   * the order follows from `seed` alone, however many numbers the effects
   * draw meanwhile, which depends on when each frame is drawn. One noise
   * value may seed both.
   *
   * \code{.cpp}
   * void setup() {
   *   // ... the cube and Timer1, as the README shows
   *   uint32_t const noise{static_cast<uint32_t>(analogRead(A0))};
   *   ledcube::SeedEffects(noise);
   *   // Cannot fail: kShow has fewer than 33 entries.
   *   ledcube::Discard(playlist.Shuffle(noise));
   * }
   * \endcode
   *
   * \param[in] seed The seed of the order.
   * \return Ok; or Error::kOutOfRange for a table of more than 32 entries,
   *         whose order stays as it is.
   */
  LEDCUBE_NODISCARD utl::Status Shuffle(uint32_t seed) {
    if (entries_.size() > kMostShuffled) {
      return Error::kOutOfRange;
    }
    // Only here is the drawing named: a playlist never shuffled does not
    // instantiate it, and so takes none of its flash.
    draw_ = &Playlist::Draw;
    random_ = Xorshift32{seed};
    played_ = begun_ ? Mask::ToMask(static_cast<uint8_t>(position_)) : 0u;
    return utl::Status::Ok();
  }

 private:
  using Mask = utl::Bit<uint32_t>;
  // A function that draws the next entry of a shuffled playlist.
  using Drawing = size_t (*)(Playlist& playlist);
  // A function that takes a transition over a frame as far as a time.
  using Passing = void (*)(Playlist& playlist, Frame& frame, uint32_t now);

  static constexpr uint32_t kMillisecondsPerSecond{1000u};
  // The entries a shuffle takes, a bit each of played_.
  static constexpr size_t kMostShuffled{32u};

  // What the entry it plays needs at a call.
  enum class Next : uint8_t { kPlayOn, kNextRun, kNextEntry };

  Next WhatNext(uint32_t now) const {
    Next next{Next::kPlayOn};
    // While the transition into it runs, an entry has neither runs nor
    // seconds.
    bool const playing{begun_ && !IsPassing()};
    bool const over{playing && (failed_ || IsTimeUp(now))};
    if (!begun_ || over) {
      next = Next::kNextEntry;
    } else if (playing && player_.IsDone()) {
      next = IsLastRun() ? Next::kNextEntry : Next::kNextRun;
    } else {
      // Its animation runs on.
    }
    return next;
  }

  // Starts the entry at `position`; one of an animation it has not is
  // failed_, and the next starts at the next call, before the Player, which
  // kept the animation before, is updated again.
  utl::Status StartEntry(size_t position) {
    position_ = position;
    runs_ = 0u;
    utl::Status const started{player_.StartAt(entries_[position_].animation)};
    failed_ = !started.IsOk();
    return started;
  }

  // Whether it passes into the entry it plays: a transition runs, and
  // UseTransitions() turned them on. One that runs while they are off, as
  // its entry named one, is no more than a cut.
  bool IsPassing() const {
    return (pass_ != nullptr) && transition_.IsRunning();
  }

  // Draws the transition as far as `now` on the cube's next frame, which
  // holds the picture before where it has not reached; once it is over, the
  // entry's seconds count from `now`. Only while IsPassing().
  template <typename Cube>
  utl::Status DrawTransition(Cube& cube, uint32_t now) {
    Playlist& playlist{*this};
    utl::Status const drawn{cube.Draw([&playlist, now](Frame& frame) {
      playlist.pass_(playlist, frame, now);
    })};
    if (!drawn.IsOk()) {
      return drawn;
    }
    if (!IsPassing()) {
      started_ = now;
    }
    return cube.SetNextFrameReady();
  }

  // Takes the transition over `frame` as far as `now`, from the first picture
  // of the animation, which it does not step.
  static void Pass(Playlist& playlist, Frame& frame, uint32_t now) {
    Frame picture{};
    playlist.player_.Draw(picture);
    playlist.transition_.Apply(frame, picture, now);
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

  size_t FirstPosition() {
    return (draw_ != nullptr) ? draw_(*this) : size_t{0u};
  }

  size_t NextPosition() {
    size_t const next{position_ + 1u};
    size_t const in_order{(next < entries_.size()) ? next : size_t{0u}};
    return (draw_ != nullptr) ? draw_(*this) : in_order;
  }

  static size_t Draw(Playlist& playlist) { return playlist.DrawPosition(); }

  // Draws the next entry of the round among those not played yet, and
  // begins a round once each has played, without the one that played last.
  size_t DrawPosition() {
    uint32_t left_out{played_};
    if (CountIn(played_) == entries_.size()) {
      // A round that is over has played an entry, position_.
      played_ = 0u;
      bool const after_another{entries_.size() > 1u};
      left_out =
          after_another ? Mask::ToMask(static_cast<uint8_t>(position_)) : 0u;
    }
    size_t const candidates{entries_.size() - CountIn(left_out)};
    uint32_t const drawn{random_.Below(static_cast<uint32_t>(candidates))};
    size_t const position{NthOutside(Mask{left_out}, drawn)};
    played_ = Mask::SetBit(played_, static_cast<uint8_t>(position));
    return position;
  }

  // The entries of the table whose bit `mask` sets.
  size_t CountIn(uint32_t mask) const {
    size_t count{0u};
    for (size_t position{0u}; position < entries_.size(); position++) {
      if (Mask::ReadBit(mask, static_cast<uint8_t>(position))) {
        count++;
      }
    }
    return count;
  }

  // The position of the entry that is the `nth`, from 0, of those whose bit
  // `mask` does not set; `nth` lies below their number, so the walk ends at
  // an entry of the table.
  static size_t NthOutside(Mask mask, uint32_t nth) {
    size_t position{FirstOutside(mask, 0u)};
    for (uint32_t passed{0u}; passed < nth; passed++) {
      position = FirstOutside(mask, position + 1u);
    }
    return position;
  }

  // The first position from `from` on whose bit `mask` does not set.
  static size_t FirstOutside(Mask mask, size_t from) {
    size_t position{from};
    while (mask[static_cast<uint8_t>(position)]) {
      position++;
    }
    return position;
  }

  Player<Animations...> player_{};
  // The transition into the entry it plays, while it runs, and what takes it
  // over a frame, once UseTransitions() turned them on.
  internal::TransitionRun transition_{};
  Passing pass_{nullptr};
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
  // What draws the next entry, once Shuffle() chose the order, from
  // random_, and the entries played in the round, a bit each.
  Drawing draw_{nullptr};
  Xorshift32 random_{0u};
  uint32_t played_{0u};

  static constexpr size_t kBitsPerByte{8u};
  static_assert(kMostShuffled == (sizeof(played_) * kBitsPerByte),
                "a shuffle takes as many entries as played_ has bits");
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_ANIMATION_PLAYLIST_H_
