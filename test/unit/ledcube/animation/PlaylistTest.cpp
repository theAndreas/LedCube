// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/animation/Playlist.h"

#include <Utl.h>
#include <avr/pgmspace.h>
#include <gtest/gtest.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/flash_span.h>
#include <utl/status.h>

#include "ledcube/Error.h"
#include "ledcube/Frame.h"
#include "ledcube/animation/Transition.h"
#include "test/support/fakes/CubeFake.h"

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

// Low for 1 s, then High for 1 s after a wipe along x of 0.8 s, a plane a
// 0.1 s.
constexpr utl::array<PlaylistEntry, 2> kWipeIntoHigh PROGMEM{
    {{0u, 1u, 0u}, {1u, 1u, 0u, Transition::kWipeAlongX, 8u}}};

// The Counter for 1 s after a dissolve of 1 s.
constexpr utl::array<PlaylistEntry, 1> kDissolveIntoCounter PROGMEM{
    {{2u, 1u, 0u, Transition::kDissolve, 10u}}};

// Short twice after a dissolve of 1 s, then High.
constexpr utl::array<PlaylistEntry, 2> kDissolveIntoShortTwice PROGMEM{
    {{3u, 0u, 2u, Transition::kDissolve, 10u}, {1u, 1u, 0u}}};

// Low for 1 s, then an animation the Playlist has not, after a dissolve, then
// High.
constexpr utl::array<PlaylistEntry, 3> kDissolveIntoNotGiven PROGMEM{
    {{0u, 1u, 0u}, {9u, 1u, 0u, Transition::kDissolve, 10u}, {1u, 1u, 0u}}};

// Updates `playlist` at `now` with the frame drawn before shown.
utl::Status UpdateShown(TestPlaylist& playlist, CubeFake& cube, uint32_t now) {
  cube.waiting = false;
  return playlist.Update(cube, now);
}

TEST(PlaylistTest, PlaysTheFirstEntryAtTheStart) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kShow}};
  CubeFake cube;

  EXPECT_EQ(playlist.Update(cube, 1000u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0x0Fu);
}

TEST(PlaylistTest, KeepsAnEntryForItsSeconds) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kShow}};
  CubeFake cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(playlist, cube, 2999u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0x0Fu);
}

TEST(PlaylistTest, PlaysTheNextEntryAfterItsSeconds) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kShow}};
  CubeFake cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(playlist, cube, 3000u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0xF0u);
}

TEST(PlaylistTest, StartsTheNextAnimationAnew) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kShow}};
  CubeFake cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 3000u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 4000u), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(playlist, cube, 4010u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(1, 0), 1u);
}

TEST(PlaylistTest, StartsOverAfterTheLastEntry) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kShow}};
  CubeFake cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 3000u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 4000u), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(playlist, cube, 7000u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0x0Fu);
}

TEST(PlaylistTest, CountsTheSecondsAcrossTheOverflowOfTheClock) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kShow}};
  CubeFake cube;
  ASSERT_EQ(playlist.Update(cube, 0xFFFFFC00u), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(playlist, cube, 0x000003D0u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0xF0u);
}

TEST(PlaylistTest, KeepsAnEntryForTheLongestSeconds) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kLongest}};
  CubeFake cube;
  ASSERT_EQ(playlist.Update(cube, 0u), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(playlist, cube, 65534999u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0x0Fu);
}

TEST(PlaylistTest, PlaysTheNextEntryAfterTheLongestSeconds) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kLongest}};
  CubeFake cube;
  ASSERT_EQ(playlist.Update(cube, 0u), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(playlist, cube, 65535000u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0xF0u);
}

TEST(PlaylistTest, KeepsAnEntryOfNoSecondsWhileItsAnimationRuns) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kEndless}};
  CubeFake cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(playlist, cube, 0xF0000000u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0x0Fu);
}

// Short is done at 1020 ms, after its 2 steps; the next Update() starts it
// anew, its steps at 0.
TEST(PlaylistTest, StartsAnEntryAnewForItsNextRun) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kShortTwice}};
  CubeFake cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 1010u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 1020u), utl::Status::Ok());
  ASSERT_EQ(cube.frame.GetVoxelsXFast(2, 0), 2u);

  EXPECT_EQ(UpdateShown(playlist, cube, 1030u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(2, 0), 0u);
  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0x00u);
}

TEST(PlaylistTest, PlaysTheNextEntryAfterItsRuns) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kShortTwice}};
  CubeFake cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 1010u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 1020u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 1030u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 1040u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 1050u), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(playlist, cube, 1060u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0xF0u);
}

// Short's two runs end at 1060, Low's second at 2060; Short starts again
// with its runs counted anew: at 2090, a step into its second run, its first
// done at 2080.
TEST(PlaylistTest, CountsTheRunsOfAnEntryAnewEachTimeItStarts) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kShortTwiceThenLow}};
  CubeFake cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 1010u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 1020u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 1030u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 1040u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 1050u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 1060u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 2060u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 2070u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 2080u), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(playlist, cube, 2090u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(2, 0), 0u);
  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0x0Fu);
}

TEST(PlaylistTest, StartsAnEntryOfNoRunsAnewAtEachEnd) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kShortForASecond}};
  CubeFake cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 1010u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 1020u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 1030u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 1040u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 1050u), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(playlist, cube, 1060u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(2, 0), 0u);
  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0x00u);
}

TEST(PlaylistTest, EndsTheRunsOfAnEntryAtItsSeconds) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kShortForASecond}};
  CubeFake cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 1010u), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(playlist, cube, 2000u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0xF0u);
}

TEST(PlaylistTest, DrawsNothingFromAnEmptyPlaylist) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{}};
  CubeFake cube;

  EXPECT_EQ(playlist.Update(cube, 1000u), utl::Status::Ok());

  EXPECT_EQ(cube.frames_marked, 0u);
}

TEST(PlaylistTest, ReportsAnEntryOfAnAnimationItHasNot) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kNotGiven}};
  CubeFake cube;

  EXPECT_EQ(playlist.Update(cube, 1000u), Error::kOutOfRange);

  EXPECT_EQ(cube.frames_marked, 0u);
}

TEST(PlaylistTest, LeavesTheFrameBeforeForAnEntryOfAnAnimationItHasNot) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kNotGivenSecond}};
  CubeFake cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(playlist, cube, 2000u), Error::kOutOfRange);

  EXPECT_EQ(cube.frames_marked, 1u);
  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0x0Fu);
}

TEST(PlaylistTest, PlaysTheEntryAfterOneOfAnAnimationItHasNotAtTheNextUpdate) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kNotGivenSecond}};
  CubeFake cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 2000u), Error::kOutOfRange);

  EXPECT_EQ(UpdateShown(playlist, cube, 2001u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0xF0u);
}

TEST(PlaylistTest, StartsItsOnlyEntryAgainAfterItsSeconds) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kCounterAlone}};
  CubeFake cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 1500u), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(playlist, cube, 2000u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(1, 0), 0u);
}

TEST(PlaylistTest, ReportsAFrameThatWaitsToBeShown) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kShow}};
  CubeFake cube;
  cube.waiting = true;

  EXPECT_EQ(playlist.Update(cube, 1000u), Error::kWrongState);
}

// The shuffled order. Each entry marks the row at y 0 and z 0 with its own
// bit, entry i with bit i, for a second.
using MarkedPlaylist =
    Playlist<Half<0x01u>, Half<0x02u>, Half<0x04u>, Half<0x08u>>;

constexpr utl::array<PlaylistEntry, 4> kFour PROGMEM{
    {{0u, 1u, 0u}, {1u, 1u, 0u}, {2u, 1u, 0u}, {3u, 1u, 0u}}};

constexpr utl::array<PlaylistEntry, 1> kOne PROGMEM{{{0u, 1u, 0u}}};

// One entry more than a shuffle takes, the four in turn.
constexpr utl::array<PlaylistEntry, 33> kThirtyThree PROGMEM{
    {{0u, 1u, 0u}, {1u, 1u, 0u}, {2u, 1u, 0u}, {3u, 1u, 0u}, {0u, 1u, 0u},
     {1u, 1u, 0u}, {2u, 1u, 0u}, {3u, 1u, 0u}, {0u, 1u, 0u}, {1u, 1u, 0u},
     {2u, 1u, 0u}, {3u, 1u, 0u}, {0u, 1u, 0u}, {1u, 1u, 0u}, {2u, 1u, 0u},
     {3u, 1u, 0u}, {0u, 1u, 0u}, {1u, 1u, 0u}, {2u, 1u, 0u}, {3u, 1u, 0u},
     {0u, 1u, 0u}, {1u, 1u, 0u}, {2u, 1u, 0u}, {3u, 1u, 0u}, {0u, 1u, 0u},
     {1u, 1u, 0u}, {2u, 1u, 0u}, {3u, 1u, 0u}, {0u, 1u, 0u}, {1u, 1u, 0u},
     {2u, 1u, 0u}, {3u, 1u, 0u}, {0u, 1u, 0u}}};

// Entry 3 names an animation the playlist has not.
constexpr utl::array<PlaylistEntry, 4> kFourWithOneNotGiven PROGMEM{
    {{0u, 1u, 0u}, {1u, 1u, 0u}, {2u, 1u, 0u}, {9u, 1u, 0u}}};

// As many entries as a shuffle takes, the last alone of animation 1.
constexpr utl::array<PlaylistEntry, 32> kThirtyTwo PROGMEM{
    {{0u, 1u, 0u}, {0u, 1u, 0u}, {0u, 1u, 0u}, {0u, 1u, 0u}, {0u, 1u, 0u},
     {0u, 1u, 0u}, {0u, 1u, 0u}, {0u, 1u, 0u}, {0u, 1u, 0u}, {0u, 1u, 0u},
     {0u, 1u, 0u}, {0u, 1u, 0u}, {0u, 1u, 0u}, {0u, 1u, 0u}, {0u, 1u, 0u},
     {0u, 1u, 0u}, {0u, 1u, 0u}, {0u, 1u, 0u}, {0u, 1u, 0u}, {0u, 1u, 0u},
     {0u, 1u, 0u}, {0u, 1u, 0u}, {0u, 1u, 0u}, {0u, 1u, 0u}, {0u, 1u, 0u},
     {0u, 1u, 0u}, {0u, 1u, 0u}, {0u, 1u, 0u}, {0u, 1u, 0u}, {0u, 1u, 0u},
     {0u, 1u, 0u}, {1u, 1u, 0u}}};

// A seed of 0 takes the state of Marsaglia's paper, whose numbers are
// 723471715, 2497366906, 2064144800, 2008045182, 3532304609 and 374114282,
// each taken modulo the entries not yet played this round.
constexpr uint32_t kSeed{0u};

// The mark of the entry that plays after an Update() at `now`.
uint8_t MarkAt(MarkedPlaylist& playlist, CubeFake& cube, uint32_t now) {
  cube.waiting = false;
  utl::Status const updated{playlist.Update(cube, now)};
  EXPECT_EQ(updated, utl::Status::Ok());
  return cube.frame.GetVoxelsXFast(0, 0);
}

// 723471715 % 4 is 3; 2497366906 % 3 is 1 of 0, 1 and 2; 2064144800 % 2 is
// 0 of 0 and 2; 2 is left.
TEST(PlaylistShuffleTest, PlaysEachEntryOnceARoundInAnOrderOfChance) {
  MarkedPlaylist playlist{utl::flash_span<PlaylistEntry>{kFour}};
  CubeFake cube;
  ASSERT_EQ(playlist.Shuffle(kSeed), utl::Status::Ok());

  uint8_t const first{MarkAt(playlist, cube, 1000u)};
  uint8_t const second{MarkAt(playlist, cube, 2000u)};
  uint8_t const third{MarkAt(playlist, cube, 3000u)};
  uint8_t const fourth{MarkAt(playlist, cube, 4000u)};

  EXPECT_EQ(first, 0x08u);
  EXPECT_EQ(second, 0x02u);
  EXPECT_EQ(third, 0x01u);
  EXPECT_EQ(fourth, 0x04u);
}

// A seed of 1 gives 1359758873, 3761132862 and 2075758394: 1359758873 % 4
// is 1; 3761132862 % 3 is 0 of 0, 2 and 3; 2075758394 % 2 is 0 of 2 and 3;
// 3 is left.
TEST(PlaylistShuffleTest, PlaysAnotherOrderForAnotherSeed) {
  MarkedPlaylist playlist{utl::flash_span<PlaylistEntry>{kFour}};
  CubeFake cube;
  ASSERT_EQ(playlist.Shuffle(1u), utl::Status::Ok());

  uint8_t const first{MarkAt(playlist, cube, 1000u)};
  uint8_t const second{MarkAt(playlist, cube, 2000u)};
  uint8_t const third{MarkAt(playlist, cube, 3000u)};
  uint8_t const fourth{MarkAt(playlist, cube, 4000u)};

  EXPECT_EQ(first, 0x02u);
  EXPECT_EQ(second, 0x01u);
  EXPECT_EQ(third, 0x04u);
  EXPECT_EQ(fourth, 0x08u);
}

// The first round ends with entry 2. 3532304609 % 3 is 2 of 0, 1 and 3,
// which leave 2 out; 374114282 % 3 is 2 of 0, 1 and 2, as 2 is in the round
// again.
TEST(PlaylistShuffleTest, StartsTheNextRoundWithAnotherEntryThanTheLast) {
  MarkedPlaylist playlist{utl::flash_span<PlaylistEntry>{kFour}};
  CubeFake cube;
  ASSERT_EQ(playlist.Shuffle(kSeed), utl::Status::Ok());
  ASSERT_EQ(MarkAt(playlist, cube, 1000u), 0x08u);
  ASSERT_EQ(MarkAt(playlist, cube, 2000u), 0x02u);
  ASSERT_EQ(MarkAt(playlist, cube, 3000u), 0x01u);
  ASSERT_EQ(MarkAt(playlist, cube, 4000u), 0x04u);

  uint8_t const fifth{MarkAt(playlist, cube, 5000u)};
  uint8_t const sixth{MarkAt(playlist, cube, 6000u)};

  EXPECT_EQ(fifth, 0x08u);
  EXPECT_EQ(sixth, 0x04u);
}

// Entry 0 plays when the order is shuffled, and counts as played: 723471715
// % 3 is 1 of 1, 2 and 3; 2497366906 % 2 is 0 of 1 and 3; 3 is left.
TEST(PlaylistShuffleTest, CountsTheEntryItPlaysAsPlayedWhenShuffledLater) {
  MarkedPlaylist playlist{utl::flash_span<PlaylistEntry>{kFour}};
  CubeFake cube;
  ASSERT_EQ(MarkAt(playlist, cube, 1000u), 0x01u);
  ASSERT_EQ(playlist.Shuffle(kSeed), utl::Status::Ok());

  uint8_t const second{MarkAt(playlist, cube, 2000u)};
  uint8_t const third{MarkAt(playlist, cube, 3000u)};
  uint8_t const fourth{MarkAt(playlist, cube, 4000u)};

  EXPECT_EQ(second, 0x04u);
  EXPECT_EQ(third, 0x02u);
  EXPECT_EQ(fourth, 0x08u);
}

// Entries 3 and 1 have played. Shuffled again, the round begins anew from
// the seed, with entry 1, which plays, as played: 723471715 % 3 is 1 of 0, 2
// and 3. The round played on would have drawn 2064144800 % 2, 0 of 0 and 2.
TEST(PlaylistShuffleTest, BeginsTheRoundAnewWhenShuffledAgain) {
  MarkedPlaylist playlist{utl::flash_span<PlaylistEntry>{kFour}};
  CubeFake cube;
  ASSERT_EQ(playlist.Shuffle(kSeed), utl::Status::Ok());
  ASSERT_EQ(MarkAt(playlist, cube, 1000u), 0x08u);
  ASSERT_EQ(MarkAt(playlist, cube, 2000u), 0x02u);
  ASSERT_EQ(playlist.Shuffle(kSeed), utl::Status::Ok());

  uint8_t const third{MarkAt(playlist, cube, 3000u)};

  EXPECT_EQ(third, 0x04u);
}

// 723471715 % 4 draws entry 3, of an animation the playlist has not; the
// next call draws on among 0, 1 and 2, and the round passes entry 3.
TEST(PlaylistShuffleTest, ReportsADrawnEntryOfAnAnimationItHasNot) {
  MarkedPlaylist playlist{utl::flash_span<PlaylistEntry>{kFourWithOneNotGiven}};
  CubeFake cube;
  ASSERT_EQ(playlist.Shuffle(kSeed), utl::Status::Ok());

  EXPECT_EQ(playlist.Update(cube, 1000u), Error::kOutOfRange);

  EXPECT_EQ(cube.frames_marked, 0u);
}

// 2497366906 % 3 is 1 of 0, 1 and 2; 2064144800 % 2 is 0 of 0 and 2; 2 is
// left, and entry 3 is not drawn again.
TEST(PlaylistShuffleTest, DrawsOnPastAnEntryOfAnAnimationItHasNot) {
  MarkedPlaylist playlist{utl::flash_span<PlaylistEntry>{kFourWithOneNotGiven}};
  CubeFake cube;
  ASSERT_EQ(playlist.Shuffle(kSeed), utl::Status::Ok());
  ASSERT_EQ(playlist.Update(cube, 1000u), Error::kOutOfRange);

  uint8_t const second{MarkAt(playlist, cube, 1001u)};
  uint8_t const third{MarkAt(playlist, cube, 2001u)};
  uint8_t const fourth{MarkAt(playlist, cube, 3001u)};

  EXPECT_EQ(second, 0x02u);
  EXPECT_EQ(third, 0x01u);
  EXPECT_EQ(fourth, 0x04u);
}

TEST(PlaylistShuffleTest, PlaysItsOnlyEntryAgainEachRound) {
  MarkedPlaylist playlist{utl::flash_span<PlaylistEntry>{kOne}};
  CubeFake cube;
  ASSERT_EQ(playlist.Shuffle(kSeed), utl::Status::Ok());
  ASSERT_EQ(MarkAt(playlist, cube, 1000u), 0x01u);

  uint8_t const second{MarkAt(playlist, cube, 2000u)};

  EXPECT_EQ(second, 0x01u);
}

// A seed of 19 gives 2653139167 first, which is 31 modulo 32: the last
// entry, the highest bit of the round.
TEST(PlaylistShuffleTest, DrawsTheLastOfThirtyTwoEntries) {
  MarkedPlaylist playlist{utl::flash_span<PlaylistEntry>{kThirtyTwo}};
  CubeFake cube;
  ASSERT_EQ(playlist.Shuffle(19u), utl::Status::Ok());

  uint8_t const first{MarkAt(playlist, cube, 1000u)};

  EXPECT_EQ(first, 0x02u);
}

TEST(PlaylistShuffleTest, RefusesToShuffleMoreThanThirtyTwoEntries) {
  MarkedPlaylist playlist{utl::flash_span<PlaylistEntry>{kThirtyThree}};

  EXPECT_EQ(playlist.Shuffle(kSeed), Error::kOutOfRange);
}

TEST(PlaylistShuffleTest, PlaysOnInOrderWhereItCannotShuffle) {
  MarkedPlaylist playlist{utl::flash_span<PlaylistEntry>{kThirtyThree}};
  CubeFake cube;
  ASSERT_EQ(playlist.Shuffle(kSeed), Error::kOutOfRange);

  uint8_t const first{MarkAt(playlist, cube, 1000u)};
  uint8_t const second{MarkAt(playlist, cube, 2000u)};

  EXPECT_EQ(first, 0x01u);
  EXPECT_EQ(second, 0x02u);
}

TEST(PlaylistShuffleTest, DrawsNothingFromAnEmptyPlaylist) {
  MarkedPlaylist playlist{utl::flash_span<PlaylistEntry>{}};
  CubeFake cube;
  ASSERT_EQ(playlist.Shuffle(kSeed), utl::Status::Ok());

  EXPECT_EQ(playlist.Update(cube, 1000u), utl::Status::Ok());

  EXPECT_EQ(cube.frames_marked, 0u);
}

TEST(PlaylistTest, KeepsThePictureBeforeAtTheStartOfATransition) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kWipeIntoHigh}};
  playlist.UseTransitions();
  CubeFake cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(playlist, cube, 2000u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0x0Fu);
}

TEST(PlaylistTest, TakesOverTheNextEntrysPictureAsItsTransitionGoes) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kWipeIntoHigh}};
  playlist.UseTransitions();
  CubeFake cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 2000u), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(playlist, cube, 2100u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0x0Eu);
}

TEST(PlaylistTest, ShowsTheNextEntryOnceItsTransitionIsOver) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kWipeIntoHigh}};
  playlist.UseTransitions();
  CubeFake cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 2000u), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(playlist, cube, 2800u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0xF0u);
}

TEST(PlaylistTest, KeepsAnEntryForItsSecondsAfterItsTransition) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kWipeIntoHigh}};
  playlist.UseTransitions();
  CubeFake cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 2000u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 2800u), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(playlist, cube, 3799u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0xF0u);
}

TEST(PlaylistTest, PlaysTheNextEntryAfterTheSecondsAfterItsTransition) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kWipeIntoHigh}};
  playlist.UseTransitions();
  CubeFake cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 2000u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 2800u), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(playlist, cube, 3800u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0x0Fu);
}

TEST(PlaylistTest, HoldsTheNextAnimationStillDuringItsTransition) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kDissolveIntoCounter}};
  playlist.UseTransitions();
  CubeFake cube;
  ASSERT_EQ(playlist.Update(cube, 0u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 500u), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(playlist, cube, 1000u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(1, 0), 0u);
}

TEST(PlaylistTest, StepsTheNextAnimationOnceItsTransitionIsOver) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kDissolveIntoCounter}};
  playlist.UseTransitions();
  CubeFake cube;
  ASSERT_EQ(playlist.Update(cube, 0u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 1000u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 1010u), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(playlist, cube, 1020u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(1, 0), 1u);
}

TEST(PlaylistTest, StartsTheNextRunOfAnEntryWithoutItsTransition) {
  TestPlaylist playlist{
      utl::flash_span<PlaylistEntry>{kDissolveIntoShortTwice}};
  playlist.UseTransitions();
  CubeFake cube;
  ASSERT_EQ(playlist.Update(cube, 0u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 1000u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 1010u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 1020u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 1030u), utl::Status::Ok());
  ASSERT_EQ(cube.frame.GetVoxelsXFast(2, 0), 2u);

  EXPECT_EQ(UpdateShown(playlist, cube, 1040u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(2, 0), 0u);
}

TEST(PlaylistTest, DrawsNoTransitionWhileTheFrameDrawnBeforeWaits) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kWipeIntoHigh}};
  playlist.UseTransitions();
  CubeFake cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 2000u), utl::Status::Ok());

  EXPECT_EQ(playlist.Update(cube, 2100u), Error::kWrongState);

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0x0Fu);
}

TEST(PlaylistTest, CutsIntoAnEntryOfATransitionUnlessTurnedOn) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kWipeIntoHigh}};
  CubeFake cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(playlist, cube, 2000u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0xF0u);
}

TEST(PlaylistTest, PlaysTheTransitionsFromTheNextEntryOnOnceTurnedOn) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kWipeIntoHigh}};
  CubeFake cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 2000u), utl::Status::Ok());
  playlist.UseTransitions();

  EXPECT_EQ(UpdateShown(playlist, cube, 3000u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0x0Fu);
}

TEST(PlaylistTest, StepsTheEntryItPlaysOnOnceTransitionsAreTurnedOn) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kDissolveIntoCounter}};
  CubeFake cube;
  ASSERT_EQ(playlist.Update(cube, 0u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 10u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 20u), utl::Status::Ok());
  playlist.UseTransitions();

  EXPECT_EQ(UpdateShown(playlist, cube, 30u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(1, 0), 3u);
}

TEST(PlaylistTest, StartsNoTransitionIntoAnEntryItCannotPlay) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kDissolveIntoNotGiven}};
  playlist.UseTransitions();
  CubeFake cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 2000u), Error::kOutOfRange);

  EXPECT_EQ(UpdateShown(playlist, cube, 2010u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0xF0u);
}

TEST(PlaylistTest, CatchesUpOnATransitionAfterARefusedFrame) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kWipeIntoHigh}};
  playlist.UseTransitions();
  CubeFake cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 2000u), utl::Status::Ok());
  ASSERT_EQ(playlist.Update(cube, 2100u), Error::kWrongState);

  EXPECT_EQ(UpdateShown(playlist, cube, 2200u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0x0Cu);
}

}  // namespace
}  // namespace ledcube
