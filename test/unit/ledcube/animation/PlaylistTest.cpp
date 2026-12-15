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
#include "test/support/fixtures/unit/ledcube/animation/PlaylistFixture.h"

namespace ledcube {
namespace {

// Tests the first Update(), which starts the first entry, Low.
TEST(PlaylistTest, PlaysTheFirstEntryAtTheStart) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kShow}};
  CubeFake cube;

  EXPECT_EQ(playlist.Update(cube, 1000u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0x0Fu);
}

// Tests an Update() 1 ms short of the 2 s of the first entry.
TEST(PlaylistTest, KeepsAnEntryForItsSeconds) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kShow}};
  CubeFake cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(playlist, cube, 2999u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0x0Fu);
}

// Tests an Update() at the 2 s of the first entry exactly, which starts the
// second, High.
TEST(PlaylistTest, PlaysTheNextEntryAfterItsSeconds) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kShow}};
  CubeFake cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(playlist, cube, 3000u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0xF0u);
}

// Tests the third entry, the Counter, started at 4000 ms and made anew: a
// step later it shows 1.
TEST(PlaylistTest, StartsTheNextAnimationAnew) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kShow}};
  CubeFake cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 3000u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 4000u), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(playlist, cube, 4010u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(1, 0), 1u);
}

// Tests the end of the last entry, the 3 s of the Counter, at 7000 ms, after
// which the first plays again.
TEST(PlaylistTest, StartsOverAfterTheLastEntry) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kShow}};
  CubeFake cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 3000u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 4000u), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(playlist, cube, 7000u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0x0Fu);
}

// Tests the 2 s of the first entry from 1024 ms before the clock overflows
// to 976 ms after, counted as a difference.
TEST(PlaylistTest, CountsTheSecondsAcrossTheOverflowOfTheClock) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kShow}};
  CubeFake cube;
  ASSERT_EQ(playlist.Update(cube, 0xFFFFFC00u), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(playlist, cube, 0x000003D0u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0xF0u);
}

// Tests an entry of 65535 s, the longest, 1 ms before its end: its time in
// milliseconds needs 32 bits.
TEST(PlaylistTest, KeepsAnEntryForTheLongestSeconds) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kLongest}};
  CubeFake cube;
  ASSERT_EQ(playlist.Update(cube, 0u), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(playlist, cube, 65534999u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0x0Fu);
}

// Tests an entry of 65535 s, the longest, at its end, when the next plays.
TEST(PlaylistTest, PlaysTheNextEntryAfterTheLongestSeconds) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kLongest}};
  CubeFake cube;
  ASSERT_EQ(playlist.Update(cube, 0u), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(playlist, cube, 65535000u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0xF0u);
}

// Tests an entry of no seconds and an animation never done, which plays on
// for good: still at 0xF0000000 ms.
TEST(PlaylistTest, KeepsAnEntryOfNoSecondsWhileItsAnimationRuns) {
  // Low with no limit of time, then High.
  static constexpr utl::array<PlaylistEntry, 2> kEndless PROGMEM{
      {{0u, 0u, 0u}, {1u, 1u, 0u}}};
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kEndless}};
  CubeFake cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(playlist, cube, 0xF0000000u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0x0Fu);
}

/*
 * Tests the second of the two runs of an entry, which starts Short anew.
 * - At 1020 ms Short is done, after its 2 steps.
 * - At 1030 ms its next run starts it anew, its steps at 0; High waits.
 */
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

/*
 * Tests an entry of two runs, which ends with the second.
 * - The first run of Short ends at 1020 ms, the second, from 1030, at 1050.
 * - At 1060 ms the next entry, High, starts.
 */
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

/*
 * Tests an entry played a second time, whose runs count from 0 again.
 * - The two runs of Short end at 1060 ms, and the 1 s of Low at 2060.
 * - Short starts again; its first run is done at 2080.
 * - At 2090 ms Short starts its second run, rather than Low.
 */
TEST(PlaylistTest, CountsTheRunsOfAnEntryAnewEachTimeItStarts) {
  // Short twice, then Low for 1 s, and again.
  static constexpr utl::array<PlaylistEntry, 2> kShortTwiceThenLow PROGMEM{
      {{3u, 0u, 2u}, {0u, 1u, 0u}}};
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

/*
 * Tests an entry of no runs and 1 s, which starts Short anew at each end.
 * - Short is done at 1020 ms, starts anew at 1030, and is done at 1050.
 * - At 1060 ms it starts anew once more, its steps at 0; High waits.
 */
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

// Tests an entry of no runs at the end of its 1 s, which ends it in the
// middle of a run of Short.
TEST(PlaylistTest, EndsTheRunsOfAnEntryAtItsSeconds) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kShortForASecond}};
  CubeFake cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 1010u), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(playlist, cube, 2000u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0xF0u);
}

// Tests a playlist of no entries, whose Update() is Ok and marks no frame.
TEST(PlaylistTest, DrawsNothingFromAnEmptyPlaylist) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{}};
  CubeFake cube;

  EXPECT_EQ(playlist.Update(cube, 1000u), utl::Status::Ok());

  EXPECT_EQ(cube.frames_marked, 0u);
}

// Tests a first entry of animation 9, beyond the 4 it has: kOutOfRange, and
// no frame marked.
TEST(PlaylistTest, ReportsAnEntryOfAnAnimationItHasNot) {
  // An animation the Playlist has not.
  static constexpr utl::array<PlaylistEntry, 1> kNotGiven PROGMEM{
      {{9u, 1u, 0u}}};
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kNotGiven}};
  CubeFake cube;

  EXPECT_EQ(playlist.Update(cube, 1000u), Error::kOutOfRange);

  EXPECT_EQ(cube.frames_marked, 0u);
}

// Tests a second entry of an animation it has not, which leaves the frame of
// Low, marked before, as it was.
TEST(PlaylistTest, LeavesTheFrameBeforeForAnEntryOfAnAnimationItHasNot) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kNotGivenSecond}};
  CubeFake cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(playlist, cube, 2000u), Error::kOutOfRange);

  EXPECT_EQ(cube.frames_marked, 1u);
  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0x0Fu);
}

// Tests the Update() 1 ms after the one that refused an entry, which starts
// the entry after it, High.
TEST(PlaylistTest, PlaysTheEntryAfterOneOfAnAnimationItHasNotAtTheNextUpdate) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kNotGivenSecond}};
  CubeFake cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 2000u), Error::kOutOfRange);

  EXPECT_EQ(UpdateShown(playlist, cube, 2001u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0xF0u);
}

// Tests a playlist of one entry at the end of its 1 s: the Counter starts
// again, made anew, its steps back at 0.
TEST(PlaylistTest, StartsItsOnlyEntryAgainAfterItsSeconds) {
  // The Counter alone, for 1 s each time.
  static constexpr utl::array<PlaylistEntry, 1> kCounterAlone PROGMEM{
      {{2u, 1u, 0u}}};
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kCounterAlone}};
  CubeFake cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 1500u), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(playlist, cube, 2000u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(1, 0), 0u);
}

// Tests a cube whose frame drawn before waits: the first Update() returns
// kWrongState, as the Player's does.
TEST(PlaylistTest, ReportsAFrameThatWaitsToBeShown) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kShow}};
  CubeFake cube;
  cube.waiting = true;

  EXPECT_EQ(playlist.Update(cube, 1000u), Error::kWrongState);
}

/*
 * Tests a round of four entries shuffled from the seed 0, each played once.
 * - 723471715 % 4 is 3: entry 3 first.
 * - 2497366906 % 3 is 1, of 0, 1 and 2: entry 1.
 * - 2064144800 % 2 is 0, of 0 and 2: entry 0; 2 is left.
 */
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

/*
 * Tests the seed 1, which plays the four entries in another order.
 * - 1359758873 % 4 is 1: entry 1 first.
 * - 3761132862 % 3 is 0, of 0, 2 and 3: entry 0.
 * - 2075758394 % 2 is 0, of 2 and 3: entry 2; 3 is left.
 */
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

/*
 * Tests the first entry of a second round, never the last of the first.
 * - The first round, from the seed 0, ends with entry 2.
 * - 3532304609 % 3 is 2, of 0, 1 and 3, which leave 2 out: entry 3.
 * - 374114282 % 3 is 2, of 0, 1 and 2, as 2 is in the round again.
 */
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

/*
 * Tests Shuffle() while entry 0 plays, which counts it as played in the
 * round it begins.
 * - 723471715 % 3 is 1, of 1, 2 and 3: entry 2.
 * - 2497366906 % 2 is 0, of 1 and 3: entry 1; 3 is left.
 */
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

/*
 * Tests Shuffle() again with the same seed, which begins the round anew
 * rather than going on with it.
 * - Entries 3 and 1 have played; 1, which plays, counts as played.
 * - 723471715 % 3 is 1, of 0, 2 and 3: entry 2.
 * - The round played on would have drawn 2064144800 % 2, 0 of 0 and 2.
 */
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

// Tests a first draw, 723471715 % 4, of entry 3, whose animation it has
// not: kOutOfRange, and no frame marked.
TEST(PlaylistShuffleTest, ReportsADrawnEntryOfAnAnimationItHasNot) {
  MarkedPlaylist playlist{utl::flash_span<PlaylistEntry>{kFourWithOneNotGiven}};
  CubeFake cube;
  ASSERT_EQ(playlist.Shuffle(kSeed), utl::Status::Ok());

  EXPECT_EQ(playlist.Update(cube, 1000u), Error::kOutOfRange);

  EXPECT_EQ(cube.frames_marked, 0u);
}

/*
 * Tests the draws after entry 3, of an animation it has not, which counts as
 * played in its round.
 * - 2497366906 % 3 is 1, of 0, 1 and 2: entry 1.
 * - 2064144800 % 2 is 0, of 0 and 2: entry 0; 2 is left, 3 not drawn.
 */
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

// Tests a shuffle of one entry, whose next round begins with the one that
// played last, as there is no other.
TEST(PlaylistShuffleTest, PlaysItsOnlyEntryAgainEachRound) {
  static constexpr utl::array<PlaylistEntry, 1> kOne PROGMEM{{{0u, 1u, 0u}}};
  MarkedPlaylist playlist{utl::flash_span<PlaylistEntry>{kOne}};
  CubeFake cube;
  ASSERT_EQ(playlist.Shuffle(kSeed), utl::Status::Ok());
  ASSERT_EQ(MarkAt(playlist, cube, 1000u), 0x01u);

  uint8_t const second{MarkAt(playlist, cube, 2000u)};

  EXPECT_EQ(second, 0x01u);
}

// Tests the seed 19, whose first number, 2653139167, is 31 modulo 32: the
// last of 32 entries, the highest bit of the round.
TEST(PlaylistShuffleTest, DrawsTheLastOfThirtyTwoEntries) {
  // As many entries as a shuffle takes, the last alone of animation 1.
  static constexpr utl::array<PlaylistEntry, 32> kThirtyTwo PROGMEM{
      {{0u, 1u, 0u}, {0u, 1u, 0u}, {0u, 1u, 0u}, {0u, 1u, 0u}, {0u, 1u, 0u},
       {0u, 1u, 0u}, {0u, 1u, 0u}, {0u, 1u, 0u}, {0u, 1u, 0u}, {0u, 1u, 0u},
       {0u, 1u, 0u}, {0u, 1u, 0u}, {0u, 1u, 0u}, {0u, 1u, 0u}, {0u, 1u, 0u},
       {0u, 1u, 0u}, {0u, 1u, 0u}, {0u, 1u, 0u}, {0u, 1u, 0u}, {0u, 1u, 0u},
       {0u, 1u, 0u}, {0u, 1u, 0u}, {0u, 1u, 0u}, {0u, 1u, 0u}, {0u, 1u, 0u},
       {0u, 1u, 0u}, {0u, 1u, 0u}, {0u, 1u, 0u}, {0u, 1u, 0u}, {0u, 1u, 0u},
       {0u, 1u, 0u}, {1u, 1u, 0u}}};
  MarkedPlaylist playlist{utl::flash_span<PlaylistEntry>{kThirtyTwo}};
  CubeFake cube;
  ASSERT_EQ(playlist.Shuffle(19u), utl::Status::Ok());

  uint8_t const first{MarkAt(playlist, cube, 1000u)};

  EXPECT_EQ(first, 0x02u);
}

// Tests a table of 33 entries, one more than the bits of a round.
TEST(PlaylistShuffleTest, RefusesToShuffleMoreThanThirtyTwoEntries) {
  MarkedPlaylist playlist{utl::flash_span<PlaylistEntry>{kThirtyThree}};

  EXPECT_EQ(playlist.Shuffle(kSeed), Error::kOutOfRange);
}

// Tests a table of 33 entries after a refused Shuffle(): its first two
// entries play in order.
TEST(PlaylistShuffleTest, PlaysOnInOrderWhereItCannotShuffle) {
  MarkedPlaylist playlist{utl::flash_span<PlaylistEntry>{kThirtyThree}};
  CubeFake cube;
  ASSERT_EQ(playlist.Shuffle(kSeed), Error::kOutOfRange);

  uint8_t const first{MarkAt(playlist, cube, 1000u)};
  uint8_t const second{MarkAt(playlist, cube, 2000u)};

  EXPECT_EQ(first, 0x01u);
  EXPECT_EQ(second, 0x02u);
}

// Tests a shuffled playlist of no entries, which has none to draw: Ok, and
// no frame marked.
TEST(PlaylistShuffleTest, DrawsNothingFromAnEmptyPlaylist) {
  MarkedPlaylist playlist{utl::flash_span<PlaylistEntry>{}};
  CubeFake cube;
  ASSERT_EQ(playlist.Shuffle(kSeed), utl::Status::Ok());

  EXPECT_EQ(playlist.Update(cube, 1000u), utl::Status::Ok());

  EXPECT_EQ(cube.frames_marked, 0u);
}

// Tests the Update() that starts the wipe into High, at 2000 ms: no plane
// reached yet, the row of Low stays.
TEST(PlaylistTest, KeepsThePictureBeforeAtTheStartOfATransition) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kWipeIntoHigh}};
  playlist.UseTransitions();
  CubeFake cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(playlist, cube, 2000u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0x0Fu);
}

// Tests the wipe along x after its first plane, 0.1 s: the voxel at x 0 is
// the dark one of High, the rest of Low: 0x0E.
TEST(PlaylistTest, TakesOverTheNextEntrysPictureAsItsTransitionGoes) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kWipeIntoHigh}};
  playlist.UseTransitions();
  CubeFake cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 2000u), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(playlist, cube, 2100u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0x0Eu);
}

// Tests the end of the wipe, 0.8 s after it began, when High shows.
TEST(PlaylistTest, ShowsTheNextEntryOnceItsTransitionIsOver) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kWipeIntoHigh}};
  playlist.UseTransitions();
  CubeFake cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 2000u), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(playlist, cube, 2800u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0xF0u);
}

// Tests the 1 s of High, counted from the end of its transition at 2800 ms,
// 1 ms short of its end.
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

// Tests the end of the 1 s of High after its transition, at 3800 ms, when
// Low plays again, by a cut.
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

// Tests the Counter at the end of the dissolve into it, 1 s: its picture
// stood still meanwhile, with no step made.
TEST(PlaylistTest, HoldsTheNextAnimationStillDuringItsTransition) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kDissolveIntoCounter}};
  playlist.UseTransitions();
  CubeFake cube;
  ASSERT_EQ(playlist.Update(cube, 0u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 500u), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(playlist, cube, 1000u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(1, 0), 0u);
}

/*
 * Tests the Counter after the dissolve into it, which ends at 1000 ms.
 * - At 1010 ms the first Update() of the Player sets the time of the steps.
 * - At 1020 ms the Counter makes its first step.
 */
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

/*
 * Tests the second run of an entry of a dissolve, which starts by a cut.
 * - The dissolve ends at 1000 ms, and the first run of Short at 1030.
 * - At 1040 ms its second run starts, drawn at once, its steps at 0.
 */
TEST(PlaylistTest, StartsTheNextRunOfAnEntryWithoutItsTransition) {
  // Short twice after a dissolve of 1 s, then High.
  static constexpr utl::array<PlaylistEntry, 2> kDissolveIntoShortTwice PROGMEM{
      {{3u, 0u, 2u, Transition::kDissolve, 10u}, {1u, 1u, 0u}}};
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

// Tests an Update() at 2100 ms while the frame drawn before waits: the first
// plane of the wipe is not drawn.
TEST(PlaylistTest, DrawsNoTransitionWhileTheFrameDrawnBeforeWaits) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kWipeIntoHigh}};
  playlist.UseTransitions();
  CubeFake cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 2000u), utl::Status::Ok());

  EXPECT_EQ(playlist.Update(cube, 2100u), Error::kWrongState);

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0x0Fu);
}

// Tests an entry of a wipe without UseTransitions(), which starts High by a
// cut, at once.
TEST(PlaylistTest, CutsIntoAnEntryOfATransitionUnlessTurnedOn) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kWipeIntoHigh}};
  CubeFake cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(playlist, cube, 2000u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0xF0u);
}

// Tests UseTransitions() while High, begun by a cut, plays: it ends after
// its 1 s, and Low plays at 3000 ms.
TEST(PlaylistTest, PlaysTheTransitionsFromTheNextEntryOnOnceTurnedOn) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kWipeIntoHigh}};
  CubeFake cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 2000u), utl::Status::Ok());
  playlist.UseTransitions();

  EXPECT_EQ(UpdateShown(playlist, cube, 3000u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0x0Fu);
}

// Tests UseTransitions() while the Counter, begun by a cut, plays: it steps
// on, not held by the dissolve its entry names.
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

// Tests an entry of a dissolve and an animation it has not: refused at
// 2000 ms, it starts no dissolve, and High plays by a cut at 2010.
TEST(PlaylistTest, StartsNoTransitionIntoAnEntryItCannotPlay) {
  // Low for 1 s, then an animation the Playlist has not, after a dissolve, then
  // High.
  static constexpr utl::array<PlaylistEntry, 3> kDissolveIntoNotGiven PROGMEM{
      {{0u, 1u, 0u}, {9u, 1u, 0u, Transition::kDissolve, 10u}, {1u, 1u, 0u}}};
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kDissolveIntoNotGiven}};
  playlist.UseTransitions();
  CubeFake cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 2000u), Error::kOutOfRange);

  EXPECT_EQ(UpdateShown(playlist, cube, 2010u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0xF0u);
}

// Tests the wipe after a frame refused at 2100 ms: at 2200 it draws both
// planes it has reached, x 0 and 1: 0x0C.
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
