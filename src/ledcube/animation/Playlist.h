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
#include <utl/attributes.h>
#include <utl/bitset.h>
#include <utl/flash_span.h>
#include <utl/status.h>

#include "ledcube/Error.h"
#include "ledcube/Frame.h"
#include "ledcube/animation/Player.h"
#include "ledcube/animation/Transition.h"
#include "ledcube/animation/TransitionRun.h"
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
   * seconds, anew at each end, and is passed into by a cut.
   *
   * \param[in] animation_index As `animation`.
   * \param[in] seconds_at_most As `seconds`.
   * \param[in] run_count As `runs`.
   * \param[in] passed_into_by As `transition`.
   * \param[in] passing_tenths As `transition_tenths`.
   */
  // A constructor rather than an aggregate: one of five members of which
  // three are left out would make every sketch built with -Wextra warn of
  // each. FN-3 asks a struct for more than 4 parameters, and FN-16 a type each
  // for neighbours a caller could swap: this constructor makes that struct, its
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
   *
   * The animation's first picture stands still until the transition is over
   * and then starts to move. It is drawn on an empty frame, 64 bytes on the
   * stack at each Update() meanwhile, so an animation that draws on what it
   * finds goes on from its own picture on dark after a transition, where
   * after a cut it finds the picture before. The next run of an entry starts
   * with no transition, and every entry by a cut until
   * Playlist::UseTransitions() is called.
   */
  Transition transition;
  /*!
   * \brief How long the transition takes, in tenths of a second, up to 25.5 s;
   *        0 for a cut. The entry's seconds count from its end.
   */
  uint8_t transition_tenths;
};

/*!
 * \brief The most entries of a table that Playlist::Shuffle() plays in an order
 *        of chance, and of which Playlist::SetFavourite() leaves any out.
 *
 * \code{.cpp}
 * static_assert(kShow.size() <= ledcube::kMostShuffledEntries,
 *               "a show that can be shuffled");
 * \endcode
 */
constexpr size_t kMostShuffledEntries{256u};

/*!
 * \brief Plays the animations of a table in flash one after another, each for
 *        the runs and seconds of its entry, and from the first again after the
 *        last.
 *
 * Each entry names an animation by its index among `Animations` and starts
 * it anew by its default constructor, as Player::StartAt() does; once the
 * animation is done, the entry starts it anew for its next run, or the next
 * entry starts. The table lies in flash, 6 bytes an entry, and the Playlist
 * in RAM takes a Player and 100 bytes more on the AVR. An entry passes into
 * its animation by a transition once UseTransitions() is called, Shuffle()
 * plays the entries in an order of chance and PlayInOrder() in the table's
 * again, SetFavourite() leaves an entry out while the playlist plays, and
 * Skip() ends the entry it plays before its time.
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
 *   utl::Discard(playlist.Update(cube, millis()));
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
  UTL_NODISCARD utl::Status Update(Cube& cube, uint32_t now) {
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
   * that calls it takes some 1400 to 1500 bytes of flash on the AVR for them,
   * one that never calls it hardly any.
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
   * \brief From the next entry on, plays the favourites in an order of chance:
   *        each once a round, in another order each round.
   *
   * The first entry of a round is never the last of the round before, where
   * there are two favourites or more, so that none plays twice in a row. Called
   * before the first Update(), it draws the first entry too; called later, the
   * entry that plays counts as played in the round it begins. Called again, it
   * begins a round anew from its seed. The order comes from a Xorshift32 of
   * `seed`: a sketch gives it what differs from one start to the next, as the
   * noise of `analogRead()` of a pin that is not connected, in `setup()`.
   * The generator is the playlist's own, not the one SeedEffects() seeds: so
   * the order follows from `seed` alone, however many numbers the effects
   * draw meanwhile, which depends on when each frame is drawn. One noise
   * value may seed both. A sketch that calls it takes about 510 bytes of
   * flash on the AVR for the drawing and its division of 32 bits, one that
   * does not none.
   *
   * \code{.cpp}
   * void setup() {
   *   // ... the cube and Timer1, as the README shows
   *   uint32_t const noise{static_cast<uint32_t>(analogRead(A0))};
   *   ledcube::SeedEffects(noise);
   *   // Cannot fail: kShow has fewer than 257 entries.
   *   utl::Discard(playlist.Shuffle(noise));
   * }
   * \endcode
   *
   * \param[in] seed The seed of the order.
   * \return Ok; or Error::kOutOfRange for a table of more than 256 entries,
   *         whose order stays as it is.
   */
  UTL_NODISCARD utl::Status Shuffle(uint32_t seed) {
    if (entries_.size() > kMostShuffledEntries) {
      return Error::kOutOfRange;
    }
    // Only here is the drawing named: a playlist never shuffled does not
    // instantiate it, and so takes none of its flash.
    draw_ = &Playlist::Draw;
    random_ = Xorshift32{seed};
    played_.reset();
    if (begun_) {
      played_.set(position_);
    }
    return utl::Status::Ok();
  }

  /*!
   * \brief Makes the entry at `position` a favourite, which the playlist plays,
   *        or leaves it out.
   *
   * Every entry is a favourite until it is left out. One left out is started
   * no more, in order or shuffled, until it is a favourite again; if it
   * plays, it plays on to its end. One favourite is left always, so that the
   * playlist has an entry to play. A sketch that calls it takes some 230
   * bytes of flash on the AVR for the walk past the entries left out.
   *
   * \code{.cpp}
   * // Cannot fail: kShow has an entry 1 and another favourite.
   * utl::Discard(playlist.SetFavourite(1, false));
   * \endcode
   *
   * \param[in] position The entry's position in the table, from 0.
   * \param[in] favourite True to play the entry, false to leave it out.
   * \return Ok; Error::kOutOfRange for a position beyond the table, or any of a
   *         table of more than 256 entries; or Error::kWrongState for the last
   *         favourite left out. The favourites then stay as they are.
   */
  UTL_NODISCARD utl::Status SetFavourite(size_t position, bool favourite) {
    bool const in_table{position < entries_.size()};
    if (!in_table || (entries_.size() > kMostShuffledEntries)) {
      return Error::kOutOfRange;
    }
    bool const left_out{!favourite && IsFavourite(position)};
    size_t const favourites{entries_.size() - skipped_.count()};
    if (left_out && (favourites == 1u)) {
      return Error::kWrongState;
    }
    // Only here is the walk past the entries left out named: a playlist
    // whose favourites are never set takes none of its flash.
    walk_ = &Playlist::Walk;
    skipped_.set(position, !favourite);
    return utl::Status::Ok();
  }

  /*!
   * \brief Returns whether the entry at `position` is a favourite, which the
   *        playlist plays.
   *
   * \param[in] position The entry's position in the table, from 0.
   * \return True unless SetFavourite() left it out; false for a position beyond
   *         the table.
   */
  bool IsFavourite(size_t position) const {
    // An entry beyond the bits, of a table of more than 256, cannot be left
    // out.
    bool const beyond_bits{position >= kMostShuffledEntries};
    bool const skipped{!beyond_bits && skipped_[position]};
    return (position < entries_.size()) && !skipped;
  }

  /*!
   * \brief Ends the entry it plays, or the transition into it, at the next
   *        Update(), which starts the next entry, in order or drawn.
   *
   * The entry ends before its runs and seconds, and the next plays its own
   * from its start. Called before the first Update(), it skips nothing: the
   * first starts the first entry, as it does without.
   *
   * \code{.cpp}
   * // An 'n' sent over the serial port goes on to the next entry.
   * if (Serial.read() == 'n') {
   *   playlist.Skip();
   * }
   * \endcode
   */
  void Skip() { ended_ = true; }

  /*!
   * \brief From the next entry on, plays the favourites in the order of the
   *        table again, from the first favourite after the entry it plays, once
   *        Shuffle() played them in an order of chance.
   *
   * Called before the first Update(), the first starts the first favourite.
   * Shuffle() shuffles them again, from its seed.
   */
  void PlayInOrder() { draw_ = nullptr; }

 private:
  // A function that draws the next entry of a shuffled playlist.
  using Drawing = size_t (*)(Playlist& playlist);
  // A function that walks from a position to the next favourite.
  using Walking = size_t (*)(Playlist const& playlist, size_t from);
  // A function that takes a transition over a frame as far as a time.
  using Passing = void (*)(Playlist& playlist, Frame& frame, uint32_t now);

  static constexpr uint32_t kMillisecondsPerSecond{1000u};
  // A bit for each entry a shuffle and the favourites take, as played_ and
  // skipped_ hold them: kept in bytes, as no integer has so many.
  using Marks = utl::bitset<kMostShuffledEntries>;

  // What the entry it plays needs at a call.
  enum class Next : uint8_t { kPlayOn, kNextRun, kNextEntry };

  Next WhatNext(uint32_t now) const {
    Next next{Next::kPlayOn};
    // While the transition into it runs, an entry has neither runs nor
    // seconds.
    bool const playing{begun_ && !IsPassing()};
    bool const over{begun_ && (ended_ || (playing && IsTimeUp(now)))};
    if (!begun_ || over) {
      next = Next::kNextEntry;
    } else if (playing && player_.IsDone()) {
      next = IsLastRun() ? Next::kNextEntry : Next::kNextRun;
    } else {
      // Its animation runs on.
    }
    return next;
  }

  /*
   * Starts the entry at `position`; one of an animation it has not is
   * ended_, and the next starts at the next call, before the Player, which
   * kept the animation before, is updated again.
   */
  utl::Status StartEntry(size_t position) {
    position_ = position;
    runs_ = 0u;
    utl::Status const started{player_.StartAt(entries_[position_].animation)};
    ended_ = !started.IsOk();
    return started;
  }

  /*
   * Whether it passes into the entry it plays: a transition runs, and
   * UseTransitions() turned them on. One that runs while they are off, as
   * its entry named one, is no more than a cut.
   */
  bool IsPassing() const {
    return (pass_ != nullptr) && transition_.IsRunning();
  }

  // Draws the transition as far as `now` on the cube's next frame; once it is
  // over, the entry's seconds count from `now`. Only while IsPassing().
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
    utl::Discard(player_.StartAt(entries_[position_].animation));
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
    return (draw_ != nullptr) ? draw_(*this) : InOrderFrom(0u);
  }

  size_t NextPosition() {
    return (draw_ != nullptr) ? draw_(*this) : InOrderFrom(position_ + 1u);
  }

  // The entry in order at `from`, past the end of the table its start, or the
  // first favourite from there once SetFavourite() was called.
  size_t InOrderFrom(size_t from) const {
    size_t const position{(from < entries_.size()) ? from : size_t{0u}};
    return (walk_ != nullptr) ? walk_(*this, position) : position;
  }

  static size_t Walk(Playlist const& playlist, size_t from) {
    return playlist.FavouriteFrom(from);
  }

  // The first favourite from `from`, an entry of the table, on, past its end
  // from its start again; one is left always, so the walk ends at an entry.
  size_t FavouriteFrom(size_t from) const {
    size_t position{from};
    while (!IsFavourite(position)) {
      size_t const next{position + 1u};
      position = (next < entries_.size()) ? next : size_t{0u};
    }
    return position;
  }

  static size_t Draw(Playlist& playlist) { return playlist.DrawPosition(); }

  // Draws the next entry of the round among the favourites not played yet,
  // and begins a round once each has played.
  size_t DrawPosition() {
    Marks left_out{PlayedOrSkipped()};
    if (left_out.count() == entries_.size()) {
      // A round that is over has played an entry, position_, which the next
      // leaves out too, unless it is the only favourite.
      played_.reset();
      Marks without_last{skipped_};
      without_last.set(position_);
      bool const after_another{without_last.count() < entries_.size()};
      left_out = after_another ? without_last : skipped_;
    }
    size_t const candidates{entries_.size() - left_out.count()};
    uint32_t const drawn{random_.Below(static_cast<uint32_t>(candidates))};
    size_t const position{NthOutside(left_out, drawn)};
    played_.set(position);
    return position;
  }

  // The entries played this round or left out: bitset has no operator|.
  Marks PlayedOrSkipped() const {
    Marks marks{played_};
    for (size_t position{0u}; position < entries_.size(); position++) {
      if (skipped_[position]) {
        marks.set(position);
      }
    }
    return marks;
  }

  /*
   * The position of the entry that is the `nth`, from 0, of those whose bit
   * `mask` does not set; `nth` lies below their number, so the walk ends at
   * an entry of the table.
   */
  static size_t NthOutside(Marks const& mask, uint32_t nth) {
    size_t position{FirstOutside(mask, 0u)};
    for (uint32_t passed{0u}; passed < nth; passed++) {
      position = FirstOutside(mask, position + 1u);
    }
    return position;
  }

  // The first position from `from` on whose bit `mask` does not set.
  static size_t FirstOutside(Marks const& mask, size_t from) {
    size_t position{from};
    while (mask[position]) {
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
  // Whether the entry it plays is over before its runs and seconds: it names
  // an animation it has not, or Skip() ended it.
  bool ended_{false};
  // What draws the next entry, once Shuffle() chose the order, from
  // random_, and the entries played in the round, a bit each.
  Drawing draw_{nullptr};
  Xorshift32 random_{0u};
  Marks played_;
  /*
   * What walks past the entries left out, once SetFavourite() is called, and
   * those entries, a bit each, none at the start: 0, so that a playlist made
   * on the stack is not copied from an image in RAM.
   */
  Walking walk_{nullptr};
  Marks skipped_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_ANIMATION_PLAYLIST_H_
