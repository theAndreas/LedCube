// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/animation/Playlist.h"

#include <avr/pgmspace.h>
#include <gtest/gtest.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/flash_span.h>

#include "ledcube/Error.h"
#include "ledcube/Frame.h"
#include "test/ledcube/FakeCube.h"

namespace ledcube {
namespace {

// Draws `Voxels` as the row at y 0 and z 0.
template <uint8_t Voxels>
struct Half {
  void Tick(uint32_t /*elapsed*/) {}
  void Draw(Frame& frame) const { frame.SetVoxelsXFast(0, 0, Voxels); }
};

using Low = Half<0x0Fu>;
using High = Half<0xF0u>;

// Draws the time it was last ticked with, its low byte, at y 1 and z 0.
class Clock {
 public:
  void Tick(uint32_t elapsed) { elapsed_ = elapsed; }
  void Draw(Frame& frame) const {
    frame.SetVoxelsXFast(1, 0, static_cast<uint8_t>(elapsed_));
  }

 private:
  uint32_t elapsed_{0u};
};

using TestPlaylist = Playlist<Low, High, Clock>;

// Low for 2 s, High for 1 s, the Clock for 3 s.
constexpr utl::array<PlaylistEntry, 3> kShow PROGMEM{
    {{0u, 2u}, {1u, 1u}, {2u, 3u}}};

// Low for no time, then High for 1 s.
constexpr utl::array<PlaylistEntry, 2> kNoTimeFirst PROGMEM{
    {{0u, 0u}, {1u, 1u}}};

// Low for the longest time an entry has, then High.
constexpr utl::array<PlaylistEntry, 2> kLongest PROGMEM{
    {{0u, 65535u}, {1u, 1u}}};

// An animation the Playlist has not.
constexpr utl::array<PlaylistEntry, 1> kNotGiven PROGMEM{{{3u, 1u}}};

// Low for 1 s, then for 1 s an animation the Playlist has not, then High.
constexpr utl::array<PlaylistEntry, 3> kNotGivenSecond PROGMEM{
    {{0u, 1u}, {7u, 1u}, {1u, 1u}}};

// The Clock alone, for 1 s each time.
constexpr utl::array<PlaylistEntry, 1> kClockAlone PROGMEM{{{2u, 1u}}};

// Updates `playlist` at `now` with the frame drawn before shown.
Error UpdateShown(TestPlaylist& playlist, FakeCube& cube, uint32_t now) {
  cube.waiting = false;
  return playlist.Update(cube, now);
}

TEST(PlaylistTest, PlaysTheFirstEntryAtTheStart) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kShow}};
  FakeCube cube;

  EXPECT_EQ(playlist.Update(cube, 1000u), Error::kNone);

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0x0Fu);
}

TEST(PlaylistTest, KeepsAnEntryForItsDuration) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kShow}};
  FakeCube cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), Error::kNone);

  EXPECT_EQ(UpdateShown(playlist, cube, 2999u), Error::kNone);

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0x0Fu);
}

TEST(PlaylistTest, PlaysTheNextEntryAfterItsDuration) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kShow}};
  FakeCube cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), Error::kNone);

  EXPECT_EQ(UpdateShown(playlist, cube, 3000u), Error::kNone);

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0xF0u);
}

TEST(PlaylistTest, StartsTheTimeOfTheNextAnimationAtZero) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kShow}};
  FakeCube cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), Error::kNone);
  ASSERT_EQ(UpdateShown(playlist, cube, 3000u), Error::kNone);
  ASSERT_EQ(UpdateShown(playlist, cube, 4000u), Error::kNone);

  EXPECT_EQ(UpdateShown(playlist, cube, 4042u), Error::kNone);

  EXPECT_EQ(cube.frame.GetVoxelsXFast(1, 0), 42u);
}

TEST(PlaylistTest, StartsOverAfterTheLastEntry) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kShow}};
  FakeCube cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), Error::kNone);
  ASSERT_EQ(UpdateShown(playlist, cube, 3000u), Error::kNone);
  ASSERT_EQ(UpdateShown(playlist, cube, 4000u), Error::kNone);

  EXPECT_EQ(UpdateShown(playlist, cube, 7000u), Error::kNone);

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0x0Fu);
}

TEST(PlaylistTest, CountsTheDurationAcrossTheOverflowOfTheClock) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kShow}};
  FakeCube cube;
  ASSERT_EQ(playlist.Update(cube, 0xFFFFFC00u), Error::kNone);

  EXPECT_EQ(UpdateShown(playlist, cube, 0x000003D0u), Error::kNone);

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0xF0u);
}

TEST(PlaylistTest, KeepsAnEntryForTheLongestDuration) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kLongest}};
  FakeCube cube;
  ASSERT_EQ(playlist.Update(cube, 0u), Error::kNone);

  EXPECT_EQ(UpdateShown(playlist, cube, 65534999u), Error::kNone);

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0x0Fu);
}

TEST(PlaylistTest, PlaysTheNextEntryAfterTheLongestDuration) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kLongest}};
  FakeCube cube;
  ASSERT_EQ(playlist.Update(cube, 0u), Error::kNone);

  EXPECT_EQ(UpdateShown(playlist, cube, 65535000u), Error::kNone);

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0xF0u);
}

TEST(PlaylistTest, MovesOnFromAnEntryOfNoTimeAtTheNextUpdate) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kNoTimeFirst}};
  FakeCube cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), Error::kNone);

  EXPECT_EQ(UpdateShown(playlist, cube, 1000u), Error::kNone);

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0xF0u);
}

TEST(PlaylistTest, DrawsNothingFromAnEmptyPlaylist) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{}};
  FakeCube cube;

  EXPECT_EQ(playlist.Update(cube, 1000u), Error::kNone);

  EXPECT_EQ(cube.frames_marked, 0u);
}

TEST(PlaylistTest, ReportsAnEntryOfAnAnimationItHasNot) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kNotGiven}};
  FakeCube cube;

  EXPECT_EQ(playlist.Update(cube, 1000u), Error::kOutOfRange);

  EXPECT_EQ(cube.frames_marked, 0u);
}

TEST(PlaylistTest, ReportsAnEntryOfAnAnimationItHasNotOnce) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kNotGivenSecond}};
  FakeCube cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), Error::kNone);

  EXPECT_EQ(UpdateShown(playlist, cube, 2000u), Error::kOutOfRange);
  EXPECT_EQ(UpdateShown(playlist, cube, 2500u), Error::kNone);
}

TEST(PlaylistTest, LeavesTheFrameBeforeForAnEntryOfAnAnimationItHasNot) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kNotGivenSecond}};
  FakeCube cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), Error::kNone);
  ASSERT_EQ(UpdateShown(playlist, cube, 2000u), Error::kOutOfRange);

  EXPECT_EQ(UpdateShown(playlist, cube, 2999u), Error::kNone);

  EXPECT_EQ(cube.frames_marked, 1u);
  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0x0Fu);
}

TEST(PlaylistTest, PlaysTheEntryAfterOneOfAnAnimationItHasNotAfterItsSeconds) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kNotGivenSecond}};
  FakeCube cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), Error::kNone);
  ASSERT_EQ(UpdateShown(playlist, cube, 2000u), Error::kOutOfRange);

  EXPECT_EQ(UpdateShown(playlist, cube, 3000u), Error::kNone);

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0xF0u);
}

TEST(PlaylistTest, StartsItsOnlyEntryAgainAfterItsSeconds) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kClockAlone}};
  FakeCube cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), Error::kNone);
  ASSERT_EQ(UpdateShown(playlist, cube, 1500u), Error::kNone);

  EXPECT_EQ(UpdateShown(playlist, cube, 2000u), Error::kNone);

  EXPECT_EQ(cube.frame.GetVoxelsXFast(1, 0), 0u);
}

TEST(PlaylistTest, ReportsAFrameThatWaitsToBeShown) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kShow}};
  FakeCube cube;
  cube.waiting = true;

  EXPECT_EQ(playlist.Update(cube, 1000u), Error::kWrongState);
}

}  // namespace
}  // namespace ledcube
