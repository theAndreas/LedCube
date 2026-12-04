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

// A step each 10 ms, for each of the animations below.
constexpr uint16_t kStepTime{10u};

// Draws `Voxels` as the row at y 0 and z 0; never done.
template <uint8_t Voxels>
struct Half {
  void Step() {}
  void Draw(Frame& frame) const { frame.SetVoxelsXFast(0, 0, Voxels); }
  [[nodiscard]] static bool IsDone() { return false; }
  [[nodiscard]] static uint16_t GetMillisecondsPerStep() { return kStepTime; }
};

using Low = Half<0x0Fu>;
using High = Half<0xF0u>;

// Draws how many steps it made, as the row at y 1 and z 0; never done.
class Counter {
 public:
  void Step() { ++steps_; }
  void Draw(Frame& frame) const { frame.SetVoxelsXFast(1, 0, steps_); }
  [[nodiscard]] static bool IsDone() { return false; }
  [[nodiscard]] static uint16_t GetMillisecondsPerStep() { return kStepTime; }

 private:
  uint8_t steps_{0u};
};

// Draws how many steps it made, as the row at y 2 and z 0; done after 2.
class Short {
 public:
  void Step() { ++steps_; }
  void Draw(Frame& frame) const { frame.SetVoxelsXFast(2, 0, steps_); }
  [[nodiscard]] bool IsDone() const { return steps_ == 2u; }
  [[nodiscard]] static uint16_t GetMillisecondsPerStep() { return kStepTime; }

 private:
  uint8_t steps_{0u};
};

using TestPlaylist = Playlist<Low, High, Counter, Short>;

// Low for 2 s, High for 1 s, the Counter for 3 s.
constexpr utl::array<PlaylistEntry, 3> kShow PROGMEM{
    {{0u, 2u, 0u}, {1u, 1u, 0u}, {2u, 3u, 0u}}};

// Low with no limit of time, then High.
constexpr utl::array<PlaylistEntry, 2> kEndless PROGMEM{
    {{0u, 0u, 0u}, {1u, 1u, 0u}}};

// Low for the longest time an entry has, then High.
constexpr utl::array<PlaylistEntry, 2> kLongest PROGMEM{
    {{0u, 65535u, 0u}, {1u, 1u, 0u}}};

// Short twice, each to its end, then High.
constexpr utl::array<PlaylistEntry, 2> kShortTwice PROGMEM{
    {{3u, 0u, 2u}, {1u, 1u, 0u}}};

// Short twice, then Low for 1 s, and again.
constexpr utl::array<PlaylistEntry, 2> kShortTwiceThenLow PROGMEM{
    {{3u, 0u, 2u}, {0u, 1u, 0u}}};

// Short anew at each end, for 1 s, then High.
constexpr utl::array<PlaylistEntry, 2> kShortForASecond PROGMEM{
    {{3u, 1u, 0u}, {1u, 1u, 0u}}};

// An animation the Playlist has not.
constexpr utl::array<PlaylistEntry, 1> kNotGiven PROGMEM{{{9u, 1u, 0u}}};

// Low for 1 s, then an animation the Playlist has not, then High.
constexpr utl::array<PlaylistEntry, 3> kNotGivenSecond PROGMEM{
    {{0u, 1u, 0u}, {9u, 1u, 0u}, {1u, 1u, 0u}}};

// The Counter alone, for 1 s each time.
constexpr utl::array<PlaylistEntry, 1> kCounterAlone PROGMEM{{{2u, 1u, 0u}}};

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

TEST(PlaylistTest, KeepsAnEntryForItsSeconds) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kShow}};
  FakeCube cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), Error::kNone);

  EXPECT_EQ(UpdateShown(playlist, cube, 2999u), Error::kNone);

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0x0Fu);
}

TEST(PlaylistTest, PlaysTheNextEntryAfterItsSeconds) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kShow}};
  FakeCube cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), Error::kNone);

  EXPECT_EQ(UpdateShown(playlist, cube, 3000u), Error::kNone);

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0xF0u);
}

TEST(PlaylistTest, StartsTheNextAnimationAnew) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kShow}};
  FakeCube cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), Error::kNone);
  ASSERT_EQ(UpdateShown(playlist, cube, 3000u), Error::kNone);
  ASSERT_EQ(UpdateShown(playlist, cube, 4000u), Error::kNone);

  EXPECT_EQ(UpdateShown(playlist, cube, 4010u), Error::kNone);

  EXPECT_EQ(cube.frame.GetVoxelsXFast(1, 0), 1u);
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

TEST(PlaylistTest, CountsTheSecondsAcrossTheOverflowOfTheClock) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kShow}};
  FakeCube cube;
  ASSERT_EQ(playlist.Update(cube, 0xFFFFFC00u), Error::kNone);

  EXPECT_EQ(UpdateShown(playlist, cube, 0x000003D0u), Error::kNone);

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0xF0u);
}

TEST(PlaylistTest, KeepsAnEntryForTheLongestSeconds) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kLongest}};
  FakeCube cube;
  ASSERT_EQ(playlist.Update(cube, 0u), Error::kNone);

  EXPECT_EQ(UpdateShown(playlist, cube, 65534999u), Error::kNone);

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0x0Fu);
}

TEST(PlaylistTest, PlaysTheNextEntryAfterTheLongestSeconds) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kLongest}};
  FakeCube cube;
  ASSERT_EQ(playlist.Update(cube, 0u), Error::kNone);

  EXPECT_EQ(UpdateShown(playlist, cube, 65535000u), Error::kNone);

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0xF0u);
}

TEST(PlaylistTest, KeepsAnEntryOfNoSecondsWhileItsAnimationRuns) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kEndless}};
  FakeCube cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), Error::kNone);

  EXPECT_EQ(UpdateShown(playlist, cube, 0xF0000000u), Error::kNone);

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0x0Fu);
}

// Short is done at 1020 ms, after its 2 steps; the next Update() starts it
// anew, its steps at 0.
TEST(PlaylistTest, StartsAnEntryAnewForItsNextRun) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kShortTwice}};
  FakeCube cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), Error::kNone);
  ASSERT_EQ(UpdateShown(playlist, cube, 1010u), Error::kNone);
  ASSERT_EQ(UpdateShown(playlist, cube, 1020u), Error::kNone);
  ASSERT_EQ(cube.frame.GetVoxelsXFast(2, 0), 2u);

  EXPECT_EQ(UpdateShown(playlist, cube, 1030u), Error::kNone);

  EXPECT_EQ(cube.frame.GetVoxelsXFast(2, 0), 0u);
  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0x00u);
}

TEST(PlaylistTest, PlaysTheNextEntryAfterItsRuns) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kShortTwice}};
  FakeCube cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), Error::kNone);
  ASSERT_EQ(UpdateShown(playlist, cube, 1010u), Error::kNone);
  ASSERT_EQ(UpdateShown(playlist, cube, 1020u), Error::kNone);
  ASSERT_EQ(UpdateShown(playlist, cube, 1030u), Error::kNone);
  ASSERT_EQ(UpdateShown(playlist, cube, 1040u), Error::kNone);
  ASSERT_EQ(UpdateShown(playlist, cube, 1050u), Error::kNone);

  EXPECT_EQ(UpdateShown(playlist, cube, 1060u), Error::kNone);

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0xF0u);
}

// Short's two runs end at 1060, Low's second at 2060; Short starts again
// with its runs counted anew: at 2090, a step into its second run, its first
// done at 2080.
TEST(PlaylistTest, CountsTheRunsOfAnEntryAnewEachTimeItStarts) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kShortTwiceThenLow}};
  FakeCube cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), Error::kNone);
  ASSERT_EQ(UpdateShown(playlist, cube, 1010u), Error::kNone);
  ASSERT_EQ(UpdateShown(playlist, cube, 1020u), Error::kNone);
  ASSERT_EQ(UpdateShown(playlist, cube, 1030u), Error::kNone);
  ASSERT_EQ(UpdateShown(playlist, cube, 1040u), Error::kNone);
  ASSERT_EQ(UpdateShown(playlist, cube, 1050u), Error::kNone);
  ASSERT_EQ(UpdateShown(playlist, cube, 1060u), Error::kNone);
  ASSERT_EQ(UpdateShown(playlist, cube, 2060u), Error::kNone);
  ASSERT_EQ(UpdateShown(playlist, cube, 2070u), Error::kNone);
  ASSERT_EQ(UpdateShown(playlist, cube, 2080u), Error::kNone);

  EXPECT_EQ(UpdateShown(playlist, cube, 2090u), Error::kNone);

  EXPECT_EQ(cube.frame.GetVoxelsXFast(2, 0), 0u);
  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0x0Fu);
}

TEST(PlaylistTest, StartsAnEntryOfNoRunsAnewAtEachEnd) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kShortForASecond}};
  FakeCube cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), Error::kNone);
  ASSERT_EQ(UpdateShown(playlist, cube, 1010u), Error::kNone);
  ASSERT_EQ(UpdateShown(playlist, cube, 1020u), Error::kNone);
  ASSERT_EQ(UpdateShown(playlist, cube, 1030u), Error::kNone);
  ASSERT_EQ(UpdateShown(playlist, cube, 1040u), Error::kNone);
  ASSERT_EQ(UpdateShown(playlist, cube, 1050u), Error::kNone);

  EXPECT_EQ(UpdateShown(playlist, cube, 1060u), Error::kNone);

  EXPECT_EQ(cube.frame.GetVoxelsXFast(2, 0), 0u);
  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0x00u);
}

TEST(PlaylistTest, EndsTheRunsOfAnEntryAtItsSeconds) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kShortForASecond}};
  FakeCube cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), Error::kNone);
  ASSERT_EQ(UpdateShown(playlist, cube, 1010u), Error::kNone);

  EXPECT_EQ(UpdateShown(playlist, cube, 2000u), Error::kNone);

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

TEST(PlaylistTest, LeavesTheFrameBeforeForAnEntryOfAnAnimationItHasNot) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kNotGivenSecond}};
  FakeCube cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), Error::kNone);

  EXPECT_EQ(UpdateShown(playlist, cube, 2000u), Error::kOutOfRange);

  EXPECT_EQ(cube.frames_marked, 1u);
  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0x0Fu);
}

TEST(PlaylistTest, PlaysTheEntryAfterOneOfAnAnimationItHasNotAtTheNextUpdate) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kNotGivenSecond}};
  FakeCube cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), Error::kNone);
  ASSERT_EQ(UpdateShown(playlist, cube, 2000u), Error::kOutOfRange);

  EXPECT_EQ(UpdateShown(playlist, cube, 2001u), Error::kNone);

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0xF0u);
}

TEST(PlaylistTest, StartsItsOnlyEntryAgainAfterItsSeconds) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kCounterAlone}};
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
