// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the cube shows, as the messages choose it: the playlist, an effect or a
// text alone, or voxels set one by one.

#ifndef LEDCUBE_EXTRAS_FIRMWARE_SRC_SHOW_H_
#define LEDCUBE_EXTRAS_FIRMWARE_SRC_SHOW_H_

#include <Utl.h>
#include <stddef.h>
#include <stdint.h>
#include <utl/attributes.h>
#include <utl/divide_up.h>
#include <utl/flash_span.h>
#include <utl/reference_wrapper.h>
#include <utl/status.h>
#include <utl/string_view.h>

#include "Animations.h"
#include "LedCube.h"
#include "Settings.h"
#include "ledcube/Frame.h"
#include "ledcube/animation/Playlist.h"
#include "ledcube/text/TimeOfDay.h"

namespace firmware {

// What the cube shows.
enum class Source : uint8_t { kPlaylist, kAlone, kVoxels };

/*
 * The show of the firmware on `Cube`, a LedCube that dims, or a fake of one in
 * the tests, whose full brightness is `CubeBrightness`, the kMaxBrightness of
 * its timer. It starts with the playlist, in order, and the clock at midnight.
 */
template <typename Cube, uint8_t CubeBrightness = ledcube::kMaxFineBrightness>
class Show {
 public:
  explicit Show(Cube& cube) : cube_{cube} {}

  // Plays the transitions of the playlist's entries.
  void Begin() { playlist_.UseTransitions(); }

  /*
   * Keeps the time of day on, into the settings, and, while the show runs,
   * draws what it shows at `now`, a time of millis(). Refused while the frame
   * drawn before waits to be shown, as Player::Update() is.
   */
  utl::Status Update(uint32_t now) {
    KeepTime(now);
    if (!running_) {
      return utl::Status::Ok();
    }
    utl::Status updated{utl::Status::Ok()};
    if (source_ == Source::kPlaylist) {
      updated = playlist_.Update(cube_.get(), now);
    } else if (source_ == Source::kAlone) {
      updated = UpdateAlone(now);
    } else {
      updated = DrawVoxels();
    }
    return updated;
  }

  // Message 1, the actions.
  UTL_NODISCARD bool IsRunning() const { return running_; }
  // Lights the cube again and goes on with what it showed.
  utl::Status Run() {
    utl::Status started{utl::Status::Ok()};
    if (!running_) {
      started = cube_.get().Start();
      running_ = started.IsOk();
    }
    return started;
  }
  // Darkens the cube; what it shows stands still until Run().
  utl::Status Halt() {
    utl::Status stopped{utl::Status::Ok()};
    if (running_) {
      stopped = cube_.get().Stop();
      running_ = !stopped.IsOk();
    }
    return stopped;
  }
  // Shows the playlist, from its next entry.
  void Next() {
    source_ = Source::kPlaylist;
    playlist_.Skip();
  }
  // Darkens every voxel, and shows the voxels.
  void Clear() {
    voxels_ = ledcube::Frame{};
    ShowVoxels();
  }

  // Message 2, the brightness: 0 to 255 on every cube, so that a program on the
  // PC need not know how many levels the cube has.
  UTL_NODISCARD uint8_t brightness() const { return brightness_; }
  utl::Status SetBrightness(uint8_t level) {
    utl::Status const set{cube_.get().SetBrightness(ToCubeLevel(level))};
    if (set.IsOk()) {
      brightness_ = level;
    }
    return set;
  }

  // Message 3, an effect alone, by its number below kEffects.
  void PlayEffect(uint8_t effect) { PlayAlone(effect); }
  // The effect played alone last, effect 0 before any.
  UTL_NODISCARD uint8_t effect() const { return effect_; }
  // The effect's time of a step from its next start; at once where it plays
  // alone.
  void SetEffectSpeed(uint8_t effect, uint16_t milliseconds) {
    TheSettings().effect_speeds[effect] = milliseconds;
    RestartIfAlone(effect);
  }

  // Message 4, the playlist.
  UTL_NODISCARD bool IsPlaylistShown() const {
    return source_ == Source::kPlaylist;
  }
  void ShowPlaylist() { source_ = Source::kPlaylist; }
  // Shows the effect played alone last, the first before any.
  void ShowEffect() { PlayAlone(effect_); }
  UTL_NODISCARD bool IsShuffled() const { return shuffled_; }
  // From the playlist's next entry on, in an order of chance from `seed`.
  void Shuffle(uint32_t seed) {
    static_assert(kShow.size() <= ledcube::kMostShuffledEntries,
                  "a show that can be shuffled");
    // Cannot fail, as the table is no longer than a shuffle takes.
    utl::Discard(playlist_.Shuffle(seed));
    shuffled_ = true;
  }
  void PlayInOrder() {
    playlist_.PlayInOrder();
    shuffled_ = false;
  }

  // Message 5, the text: in a kind, below kTextKinds, alone.
  void PlayText(uint8_t kind) { PlayAlone(TextOf(kind)); }
  void SetTextSpeed(uint8_t kind, uint16_t milliseconds) {
    TheSettings().text_speeds[kind] = milliseconds;
    RestartIfAlone(TextOf(kind));
  }
  // The text, cut to kTextCapacity; a text that plays shows it from its next
  // start, one alone at once.
  void SetText(utl::string_view text) {
    size_t const length{(text.size() < kTextCapacity) ? text.size()
                                                      : kTextCapacity};
    for (size_t index{0u}; index < length; index++) {
      TheSettings().text[index] = text[index];
    }
    TheSettings().text_length = static_cast<uint8_t>(length);
    bool const text_alone{(source_ == Source::kAlone) &&
                          (alone_ >= kFirstText)};
    if (text_alone && (alone_ < kFirstClock)) {
      RestartAlone();
    }
  }

  // Message 6, the voxels, at x, y and z below 8.
  UTL_NODISCARD bool GetVoxel(uint8_t x, uint8_t y, uint8_t z) const {
    return voxels_.GetVoxel(x, y, z) != 0u;
  }
  // Lights or darkens a voxel, and shows the voxels.
  void SetVoxel(uint8_t x, uint8_t y, uint8_t z, bool lit) {
    voxels_.WriteVoxel(x, y, z, lit);
    ShowVoxels();
  }

  // Message 7, the time of day, as Update() keeps it on.
  UTL_NODISCARD ledcube::TimeOfDay time() const { return TheSettings().time; }
  // The time of day at `now`, with its hours below 24 and its minutes below 60.
  void SetTime(ledcube::TimeOfDay time, uint32_t now) {
    TheSettings().time = time;
    minute_began_ = now;
  }

 private:
  // The level of the cube for `level` of 0 to 255: the next above, so that only
  // 0 is dark.
  static constexpr uint8_t ToCubeLevel(uint8_t level) {
    if constexpr (CubeBrightness == ledcube::kMaxFineBrightness) {
      return level;
    } else {
      static_assert((ledcube::kMaxFineBrightness % CubeBrightness) == 0u,
                    "The full brightness has to be a level of the cube.");
      constexpr uint8_t kStep{ledcube::kMaxFineBrightness / CubeBrightness};
      return static_cast<uint8_t>(utl::DivideUp(level, kStep));
    }
  }

  static constexpr uint32_t kMillisecondsPerMinute{60000u};
  static constexpr uint8_t kMinutesPerHour{60u};
  static constexpr uint8_t kHoursPerDay{24u};
  static constexpr uint8_t kFirstClock{kFirstText + kTextKinds};

  static uint8_t TextOf(uint8_t kind) {
    return static_cast<uint8_t>(kFirstText + kind);
  }

  /*
   * Moves the time of day on by each whole minute since minute_began_, so that
   * the difference stays below a minute and holds across the overflow of
   * millis() (H-2).
   */
  void KeepTime(uint32_t now) {
    while ((now - minute_began_) >= kMillisecondsPerMinute) {
      minute_began_ += kMillisecondsPerMinute;
      AddMinute();
    }
  }

  static void AddMinute() {
    ledcube::TimeOfDay& time{TheSettings().time};
    time.minutes = static_cast<uint8_t>(time.minutes + 1u);
    if (time.minutes == kMinutesPerHour) {
      time.minutes = 0u;
      time.hours = static_cast<uint8_t>(time.hours + 1u);
    }
    if (time.hours == kHoursPerDay) {
      time.hours = 0u;
    }
  }

  void PlayAlone(uint8_t animation) {
    source_ = Source::kAlone;
    alone_ = animation;
    if (animation < kEffects) {
      effect_ = animation;
    }
    RestartAlone();
  }

  void RestartIfAlone(uint8_t animation) {
    if ((source_ == Source::kAlone) && (alone_ == animation)) {
      RestartAlone();
    }
  }

  void RestartAlone() {
    // Cannot fail: every number given is one of the animations.
    utl::Discard(alone_player_.StartAt(alone_));
  }

  // Plays the animation alone, anew once it is done.
  utl::Status UpdateAlone(uint32_t now) {
    if (alone_player_.IsDone()) {
      RestartAlone();
    }
    return alone_player_.Update(cube_.get(), now);
  }

  void ShowVoxels() {
    source_ = Source::kVoxels;
    voxels_drawn_ = false;
  }

  // Draws the voxels once after each change.
  utl::Status DrawVoxels() {
    if (voxels_drawn_) {
      return utl::Status::Ok();
    }
    ledcube::Frame const& voxels{voxels_};
    utl::Status const drawn{
        cube_.get().Draw([&voxels](ledcube::Frame& frame) { frame = voxels; })};
    if (!drawn.IsOk()) {
      return drawn;
    }
    voxels_drawn_ = true;
    return cube_.get().SetNextFrameReady();
  }

  utl::reference_wrapper<Cube> cube_;
  WithAnimations<ledcube::Playlist> playlist_{
      utl::flash_span<ledcube::PlaylistEntry>{kShow}};
  WithAnimations<ledcube::Player> alone_player_{};
  ledcube::Frame voxels_{};
  uint32_t minute_began_{0u};
  Source source_{Source::kPlaylist};
  // The animation played alone, and the effect played alone last.
  uint8_t alone_{0u};
  uint8_t effect_{0u};
  uint8_t brightness_{ledcube::kMaxFineBrightness};
  bool running_{true};
  bool shuffled_{false};
  bool voxels_drawn_{false};
};

}  // namespace firmware

#endif  // LEDCUBE_EXTRAS_FIRMWARE_SRC_SHOW_H_
