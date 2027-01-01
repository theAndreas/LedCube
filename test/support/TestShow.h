// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// The firmware's show as its tests drive it, compiled once for all of them.

#ifndef LEDCUBE_TEST_SUPPORT_TESTSHOW_H_
#define LEDCUBE_TEST_SUPPORT_TESTSHOW_H_

#include <stdint.h>
#include <utl/status.h>
#include <utl/string_view.h>

#include <memory>

#include "ledcube/text/TimeOfDay.h"
#include "test/support/fakes/DimmingCubeFake.h"

namespace firmware {

template <typename Cube, uint8_t CubeBrightness>
class Show;

/*
 * The Show of a DimmingCubeFake, each call handed on to it, for Messages and
 * Persistence in its place. Show.h has every effect of the library in it, which
 * takes a compiler a minute or more and 3 GB for each source that includes it:
 * here TestShow.cpp alone does, and a test that takes the show from this header
 * compiles in seconds. What a test asks of Show beyond these calls is added
 * here.
 */
class TestShow {
 public:
  TestShow() = delete;
  explicit TestShow(DimmingCubeFake& cube);
  TestShow(TestShow const&) = delete;
  TestShow& operator=(TestShow const&) & = delete;
  TestShow(TestShow&&) noexcept = delete;
  TestShow& operator=(TestShow&&) & noexcept = delete;
  // In the source, where the Show it deletes is complete.
  ~TestShow();

  utl::Status Update(uint32_t now);
  [[nodiscard]] bool IsRunning() const;
  utl::Status Run();
  utl::Status Halt();
  void Next();
  void Clear();
  [[nodiscard]] uint8_t brightness() const;
  utl::Status SetBrightness(uint8_t level);
  void PlayEffect(uint8_t effect);
  [[nodiscard]] uint8_t effect() const;
  void SetEffectSpeed(uint8_t effect, uint16_t milliseconds);
  [[nodiscard]] bool IsPlaylistShown() const;
  void ShowPlaylist();
  void ShowEffect();
  [[nodiscard]] bool IsShuffled() const;
  void Shuffle(uint32_t seed);
  void PlayInOrder();
  void PlayText(uint8_t kind);
  void SetTextSpeed(uint8_t kind, uint16_t milliseconds);
  void SetText(utl::string_view text);
  [[nodiscard]] bool GetVoxel(uint8_t x, uint8_t y, uint8_t z) const;
  void SetVoxel(uint8_t x, uint8_t y, uint8_t z, bool lit);
  [[nodiscard]] ledcube::TimeOfDay time() const;
  void SetTime(ledcube::TimeOfDay time, uint32_t now);

 private:
  std::unique_ptr<Show<DimmingCubeFake, 255u>> show_;
};

}  // namespace firmware

#endif  // LEDCUBE_TEST_SUPPORT_TESTSHOW_H_
