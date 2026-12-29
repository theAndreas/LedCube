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
#include "ledcube/picture/Picture.h"
#include "test/support/fakes/CubeFake.h"
#include "test/support/fixtures/unit/ledcube/animation/PlaylistFixture.h"

namespace ledcube {
namespace {

/*!
 * Test that the first Update() starts the first entry, Low.
 */
TEST(PlaylistTest, PlaysTheFirstEntryAtTheStart) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kShow}};
  CubeFake cube;

  EXPECT_EQ(playlist.Update(cube, 1000u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsX(0, 0), 0x0Fu);
}

/*!
 * Test that on a cube that shows pictures the playlist plays an animation
 * that draws at levels at its levels, through its Player.
 */
TEST(PlaylistTest, PlaysAnAnimationOfLevelsAtItsLevels) {
  LevelsPlaylist playlist{utl::flash_span<PlaylistEntry>{kGlimmerThenLow}};
  PictureCubeFake cube;

  EXPECT_EQ(playlist.Update(cube, 1000u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxel(0, 0, 0), kGlimmer);
  EXPECT_EQ(cube.frame.GetVoxel(1, 0, 0), 0u);
}

/*!
 * Test that an Update() 1 ms short of the 2 s of the first entry keeps it.
 */
TEST(PlaylistTest, KeepsAnEntryForItsSeconds) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kShow}};
  CubeFake cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(playlist, cube, 2999u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsX(0, 0), 0x0Fu);
}

/*!
 * Test that an Update() at the 2 s of the first entry exactly starts the
 * second, High.
 */
TEST(PlaylistTest, PlaysTheNextEntryAfterItsSeconds) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kShow}};
  CubeFake cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(playlist, cube, 3000u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsX(0, 0), 0xF0u);
}

/*!
 * Test that the third entry, the Counter, started at 4000 ms, is made anew: a
 * step later it shows 1.
 */
TEST(PlaylistTest, StartsTheNextAnimationAnew) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kShow}};
  CubeFake cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 3000u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 4000u), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(playlist, cube, 4010u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsX(1, 0), 1u);
}

/*!
 * Test that at the end of the last entry, the 3 s of the Counter, at 7000 ms,
 * the first plays again.
 */
TEST(PlaylistTest, StartsOverAfterTheLastEntry) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kShow}};
  CubeFake cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 3000u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 4000u), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(playlist, cube, 7000u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsX(0, 0), 0x0Fu);
}

/*!
 * Test that the 2 s of the first entry, from 1024 ms before the clock overflows
 * to 976 ms after, are counted as a difference, and the second entry plays.
 */
TEST(PlaylistTest, CountsTheSecondsAcrossTheOverflowOfTheClock) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kShow}};
  CubeFake cube;
  ASSERT_EQ(playlist.Update(cube, 0xFFFFFC00u), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(playlist, cube, 0x000003D0u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsX(0, 0), 0xF0u);
}

/*!
 * Test that an entry of 65535 s, the longest, still plays 1 ms before its end:
 * its time in milliseconds needs 32 bits.
 */
TEST(PlaylistTest, KeepsAnEntryForTheLongestSeconds) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kLongest}};
  CubeFake cube;
  ASSERT_EQ(playlist.Update(cube, 0u), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(playlist, cube, 65534999u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsX(0, 0), 0x0Fu);
}

/*!
 * Test that an entry of 65535 s, the longest, gives way to the next at its end.
 */
TEST(PlaylistTest, PlaysTheNextEntryAfterTheLongestSeconds) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kLongest}};
  CubeFake cube;
  ASSERT_EQ(playlist.Update(cube, 0u), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(playlist, cube, 65535000u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsX(0, 0), 0xF0u);
}

/*!
 * Test that an entry of no seconds and an animation never done plays on for
 * good: still at 0xF0000000 ms.
 */
TEST(PlaylistTest, KeepsAnEntryOfNoSecondsWhileItsAnimationRuns) {
  // Low with no limit of time, then High.
  static constexpr utl::array<PlaylistEntry, 2> kEndless PROGMEM{
      {{0u, 0u, 0u}, {1u, 1u, 0u}}};
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kEndless}};
  CubeFake cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(playlist, cube, 0xF0000000u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsX(0, 0), 0x0Fu);
}

/*!
 * Test that the second of the two runs of an entry starts Short anew.
 *
 * - At 1020 ms Short is done, after its 2 steps.
 * - At 1030 ms its next run starts it anew, its steps at 0; High waits.
 */
TEST(PlaylistTest, StartsAnEntryAnewForItsNextRun) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kShortTwice}};
  CubeFake cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 1010u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 1020u), utl::Status::Ok());
  ASSERT_EQ(cube.frame.GetVoxelsX(2, 0), 2u);

  EXPECT_EQ(UpdateShown(playlist, cube, 1030u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsX(2, 0), 0u);
  EXPECT_EQ(cube.frame.GetVoxelsX(0, 0), 0x00u);
}

/*!
 * Test that an entry of two runs ends with the second.
 *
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

  EXPECT_EQ(cube.frame.GetVoxelsX(0, 0), 0xF0u);
}

/*!
 * Test that the runs of an entry played a second time count from 0 again.
 *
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

  EXPECT_EQ(cube.frame.GetVoxelsX(2, 0), 0u);
  EXPECT_EQ(cube.frame.GetVoxelsX(0, 0), 0x0Fu);
}

/*!
 * Test that an entry of no runs and 1 s starts Short anew at each end.
 *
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

  EXPECT_EQ(cube.frame.GetVoxelsX(2, 0), 0u);
  EXPECT_EQ(cube.frame.GetVoxelsX(0, 0), 0x00u);
}

/*!
 * Test that an entry of no runs ends at the end of its 1 s, in the middle of a
 * run of Short, and High plays.
 */
TEST(PlaylistTest, EndsTheRunsOfAnEntryAtItsSeconds) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kShortForASecond}};
  CubeFake cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 1010u), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(playlist, cube, 2000u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsX(0, 0), 0xF0u);
}

/*!
 * Test that the Update() of a playlist of no entries is Ok and marks no frame.
 */
TEST(PlaylistTest, DrawsNothingFromAnEmptyPlaylist) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{}};
  CubeFake cube;

  EXPECT_EQ(playlist.Update(cube, 1000u), utl::Status::Ok());

  EXPECT_EQ(cube.frames_marked, 0u);
}

/*!
 * Test that a first entry of animation 9, beyond the 4 it has, gives
 * kOutOfRange, and no frame is marked.
 */
TEST(PlaylistTest, ReportsAnEntryOfAnAnimationItHasNot) {
  // An animation the Playlist has not.
  static constexpr utl::array<PlaylistEntry, 1> kNotGiven PROGMEM{
      {{9u, 1u, 0u}}};
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kNotGiven}};
  CubeFake cube;

  EXPECT_EQ(playlist.Update(cube, 1000u), Error::kOutOfRange);

  EXPECT_EQ(cube.frames_marked, 0u);
}

/*!
 * Test that a second entry of an animation it has not gives kOutOfRange and
 * leaves the frame of Low, marked before, as it was.
 */
TEST(PlaylistTest, LeavesTheFrameBeforeForAnEntryOfAnAnimationItHasNot) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kNotGivenSecond}};
  CubeFake cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(playlist, cube, 2000u), Error::kOutOfRange);

  EXPECT_EQ(cube.frames_marked, 1u);
  EXPECT_EQ(cube.frame.GetVoxelsX(0, 0), 0x0Fu);
}

/*!
 * Test that the Update() 1 ms after the one that refused an entry starts the
 * entry after it, High.
 */
TEST(PlaylistTest, PlaysTheEntryAfterOneOfAnAnimationItHasNotAtTheNextUpdate) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kNotGivenSecond}};
  CubeFake cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 2000u), Error::kOutOfRange);

  EXPECT_EQ(UpdateShown(playlist, cube, 2001u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsX(0, 0), 0xF0u);
}

/*!
 * Test that a playlist of one entry starts the Counter again at the end of its
 * 1 s, made anew, its steps back at 0.
 */
TEST(PlaylistTest, StartsItsOnlyEntryAgainAfterItsSeconds) {
  // The Counter alone, for 1 s each time.
  static constexpr utl::array<PlaylistEntry, 1> kCounterAlone PROGMEM{
      {{2u, 1u, 0u}}};
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kCounterAlone}};
  CubeFake cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 1500u), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(playlist, cube, 2000u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsX(1, 0), 0u);
}

/*!
 * Test that the first Update() on a cube whose frame drawn before waits returns
 * kWrongState, as the Player's does.
 */
TEST(PlaylistTest, ReportsAFrameThatWaitsToBeShown) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kShow}};
  CubeFake cube;
  cube.waiting = true;

  EXPECT_EQ(playlist.Update(cube, 1000u), Error::kWrongState);
}

/*!
 * Test that a round of four entries shuffled from the seed 0 plays each once.
 *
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

/*!
 * Test that the seed 1 plays the four entries in another order.
 *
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

/*!
 * Test that the first entry of a second round is never the last of the first.
 *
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

/*!
 * Test that Shuffle() while entry 0 plays counts it as played in the round it
 * begins.
 *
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

/*!
 * Test that Shuffle() again with the same seed begins the round anew rather
 * than going on with it.
 *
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

/*!
 * Test that a first draw, 723471715 % 4, of entry 3, whose animation it has
 * not, gives kOutOfRange, and no frame is marked.
 */
TEST(PlaylistShuffleTest, ReportsADrawnEntryOfAnAnimationItHasNot) {
  MarkedPlaylist playlist{utl::flash_span<PlaylistEntry>{kFourWithOneNotGiven}};
  CubeFake cube;
  ASSERT_EQ(playlist.Shuffle(kSeed), utl::Status::Ok());

  EXPECT_EQ(playlist.Update(cube, 1000u), Error::kOutOfRange);

  EXPECT_EQ(cube.frames_marked, 0u);
}

/*!
 * Test that the draws after entry 3, of an animation it has not, count it as
 * played in its round.
 *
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

/*!
 * Test that the next round of a shuffle of one entry begins with the one that
 * played last, as there is no other.
 */
TEST(PlaylistShuffleTest, PlaysItsOnlyEntryAgainEachRound) {
  static constexpr utl::array<PlaylistEntry, 1> kOne PROGMEM{{{0u, 1u, 0u}}};
  MarkedPlaylist playlist{utl::flash_span<PlaylistEntry>{kOne}};
  CubeFake cube;
  ASSERT_EQ(playlist.Shuffle(kSeed), utl::Status::Ok());
  ASSERT_EQ(MarkAt(playlist, cube, 1000u), 0x01u);

  uint8_t const second{MarkAt(playlist, cube, 2000u)};

  EXPECT_EQ(second, 0x01u);
}

/*!
 * Test that the seed 108, whose first number, 3505976319, is 255 modulo 256,
 * draws the last of 256 entries, the highest bit of the round.
 */
TEST(PlaylistShuffleTest, DrawsTheLastOfAsManyEntriesAsItTakes) {
  MarkedPlaylist playlist{utl::flash_span<PlaylistEntry>{kMostEntries}};
  CubeFake cube;
  ASSERT_EQ(playlist.Shuffle(108u), utl::Status::Ok());

  uint8_t const first{MarkAt(playlist, cube, 1000u)};

  EXPECT_EQ(first, 0x02u);
}

/*!
 * Test that a table of 33 entries, more than the 32 of before, is shuffled:
 * Ok.
 */
TEST(PlaylistShuffleTest, ShufflesMoreThanThirtyTwoEntries) {
  MarkedPlaylist playlist{utl::flash_span<PlaylistEntry>{kThirtyThree}};

  EXPECT_EQ(playlist.Shuffle(kSeed), utl::Status::Ok());
}

/*!
 * Test that Shuffle() of a table of 257 entries, one more than the bits of a
 * round, gives kOutOfRange.
 */
TEST(PlaylistShuffleTest, RefusesToShuffleMoreEntriesThanItTakes) {
  MarkedPlaylist playlist{utl::flash_span<PlaylistEntry>{kOneTooMany}};

  EXPECT_EQ(playlist.Shuffle(kSeed), Error::kOutOfRange);
}

/*!
 * Test that a table of 257 entries after a refused Shuffle() plays its first
 * two entries in order.
 */
TEST(PlaylistShuffleTest, PlaysOnInOrderWhereItCannotShuffle) {
  MarkedPlaylist playlist{utl::flash_span<PlaylistEntry>{kOneTooMany}};
  CubeFake cube;
  ASSERT_EQ(playlist.Shuffle(kSeed), Error::kOutOfRange);

  uint8_t const first{MarkAt(playlist, cube, 1000u)};
  uint8_t const second{MarkAt(playlist, cube, 2000u)};

  EXPECT_EQ(first, 0x01u);
  EXPECT_EQ(second, 0x02u);
}

/*!
 * Test that a shuffled playlist of no entries, which has none to draw, is Ok
 * and marks no frame.
 */
TEST(PlaylistShuffleTest, DrawsNothingFromAnEmptyPlaylist) {
  MarkedPlaylist playlist{utl::flash_span<PlaylistEntry>{}};
  CubeFake cube;
  ASSERT_EQ(playlist.Shuffle(kSeed), utl::Status::Ok());

  EXPECT_EQ(playlist.Update(cube, 1000u), utl::Status::Ok());

  EXPECT_EQ(cube.frames_marked, 0u);
}

/*!
 * Test that the Update() after Skip(), 10 ms into the 2 s of Low, starts the
 * next entry, High.
 */
TEST(PlaylistSkipTest, PlaysTheNextEntryAtTheUpdateAfterSkip) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kShow}};
  CubeFake cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), utl::Status::Ok());
  playlist.Skip();

  EXPECT_EQ(UpdateShown(playlist, cube, 1010u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsX(0, 0), 0xF0u);
}

/*!
 * Test that entry 1, skipped to at 1500 ms, plays for its own 1 s from there:
 * 1 ms short of its end it still plays.
 */
TEST(PlaylistSkipTest, PlaysTheEntrySkippedToForItsSeconds) {
  MarkedPlaylist playlist{utl::flash_span<PlaylistEntry>{kFour}};
  CubeFake cube;
  ASSERT_EQ(MarkAt(playlist, cube, 1000u), 0x01u);
  playlist.Skip();
  ASSERT_EQ(MarkAt(playlist, cube, 1500u), 0x02u);

  uint8_t const later{MarkAt(playlist, cube, 2499u)};

  EXPECT_EQ(later, 0x02u);
}

/*!
 * Test that entry 1, skipped to at 1500 ms, gives way to entry 2 at the end
 * of its 1 s, at 2500 ms.
 */
TEST(PlaylistSkipTest, PlaysTheEntryAfterTheOneSkippedToAtItsEnd) {
  MarkedPlaylist playlist{utl::flash_span<PlaylistEntry>{kFour}};
  CubeFake cube;
  ASSERT_EQ(MarkAt(playlist, cube, 1000u), 0x01u);
  playlist.Skip();
  ASSERT_EQ(MarkAt(playlist, cube, 1500u), 0x02u);

  uint8_t const next{MarkAt(playlist, cube, 2500u)};

  EXPECT_EQ(next, 0x04u);
}

/*!
 * Test that Skip() before the first Update() skips nothing: the first starts
 * Low, which still plays at the next.
 */
TEST(PlaylistSkipTest, StartsWithTheFirstEntryWhenSkippedBeforeTheStart) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kShow}};
  CubeFake cube;
  playlist.Skip();
  ASSERT_EQ(playlist.Update(cube, 1000u), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(playlist, cube, 1010u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsX(0, 0), 0x0Fu);
}

/*!
 * Test that Skip() during the wipe into High, at 2100 ms, ends it and starts
 * the next entry, Low, by its cut.
 */
TEST(PlaylistSkipTest, SkipsAnEntryDuringItsTransition) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kWipeIntoHigh}};
  playlist.UseTransitions();
  CubeFake cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 2000u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 2100u), utl::Status::Ok());
  playlist.Skip();

  EXPECT_EQ(UpdateShown(playlist, cube, 2200u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsX(0, 0), 0x0Fu);
}

/*!
 * Test that Skip() of a shuffled playlist draws the next entry: from the seed
 * 0, entry 1 after entry 3.
 */
TEST(PlaylistSkipTest, DrawsTheNextEntryOfAShuffledPlaylist) {
  MarkedPlaylist playlist{utl::flash_span<PlaylistEntry>{kFour}};
  CubeFake cube;
  ASSERT_EQ(playlist.Shuffle(kSeed), utl::Status::Ok());
  ASSERT_EQ(MarkAt(playlist, cube, 1000u), 0x08u);
  playlist.Skip();

  uint8_t const second{MarkAt(playlist, cube, 1010u)};

  EXPECT_EQ(second, 0x02u);
}

/*!
 * Test that Skip() plays past an entry left out: entry 2 after entry 0, as 1
 * is left out.
 */
TEST(PlaylistSkipTest, SkipsPastAnEntryLeftOut) {
  MarkedPlaylist playlist{utl::flash_span<PlaylistEntry>{kFour}};
  CubeFake cube;
  ASSERT_EQ(playlist.SetFavourite(1u, false), utl::Status::Ok());
  ASSERT_EQ(MarkAt(playlist, cube, 1000u), 0x01u);
  playlist.Skip();

  uint8_t const second{MarkAt(playlist, cube, 1010u)};

  EXPECT_EQ(second, 0x04u);
}

/*!
 * Test that Skip() of a playlist of no entries leaves it drawing nothing.
 */
TEST(PlaylistSkipTest, DrawsNothingFromAnEmptyPlaylist) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{}};
  CubeFake cube;
  playlist.Skip();

  EXPECT_EQ(playlist.Update(cube, 1000u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsX(0, 0), 0u);
}

/*!
 * Test that PlayInOrder() while entry 1, drawn from the seed 0, plays goes on
 * in the order of the table: entry 2, then 3.
 */
TEST(PlaylistInOrderTest, PlaysOnInTheOrderOfTheTable) {
  MarkedPlaylist playlist{utl::flash_span<PlaylistEntry>{kFour}};
  CubeFake cube;
  ASSERT_EQ(playlist.Shuffle(kSeed), utl::Status::Ok());
  ASSERT_EQ(MarkAt(playlist, cube, 1000u), 0x08u);
  ASSERT_EQ(MarkAt(playlist, cube, 2000u), 0x02u);
  playlist.PlayInOrder();

  uint8_t const third{MarkAt(playlist, cube, 3000u)};
  uint8_t const fourth{MarkAt(playlist, cube, 4000u)};

  EXPECT_EQ(third, 0x04u);
  EXPECT_EQ(fourth, 0x08u);
}

/*!
 * Test that PlayInOrder() after Shuffle(), before the first Update(), starts
 * with the first entry, not the one the seed 0 draws, entry 3.
 */
TEST(PlaylistInOrderTest, StartsWithTheFirstEntryWhenInOrderBeforeTheStart) {
  MarkedPlaylist playlist{utl::flash_span<PlaylistEntry>{kFour}};
  CubeFake cube;
  ASSERT_EQ(playlist.Shuffle(kSeed), utl::Status::Ok());
  playlist.PlayInOrder();

  uint8_t const first{MarkAt(playlist, cube, 1000u)};

  EXPECT_EQ(first, 0x01u);
}

/*!
 * Test that Shuffle() after PlayInOrder() shuffles again, from its seed: entry
 * 3 first.
 */
TEST(PlaylistInOrderTest, ShufflesAgainOnceShuffledAnew) {
  MarkedPlaylist playlist{utl::flash_span<PlaylistEntry>{kFour}};
  CubeFake cube;
  ASSERT_EQ(playlist.Shuffle(kSeed), utl::Status::Ok());
  playlist.PlayInOrder();
  ASSERT_EQ(playlist.Shuffle(kSeed), utl::Status::Ok());

  uint8_t const first{MarkAt(playlist, cube, 1000u)};

  EXPECT_EQ(first, 0x08u);
}

/*!
 * Test that each of the four entries of a new playlist is a favourite, the
 * first and the last among them.
 */
TEST(PlaylistFavouriteTest, MakesEveryEntryAFavourite) {
  MarkedPlaylist const playlist{utl::flash_span<PlaylistEntry>{kFour}};

  EXPECT_TRUE(playlist.IsFavourite(0u));
  EXPECT_TRUE(playlist.IsFavourite(3u));
}

/*!
 * Test that entry 1, left out, is no favourite, and that the playlist in
 * order plays 0, then 2.
 */
TEST(PlaylistFavouriteTest, PlaysPastAnEntryLeftOut) {
  MarkedPlaylist playlist{utl::flash_span<PlaylistEntry>{kFour}};
  CubeFake cube;

  EXPECT_EQ(playlist.SetFavourite(1u, false), utl::Status::Ok());

  EXPECT_FALSE(playlist.IsFavourite(1u));
  EXPECT_EQ(MarkAt(playlist, cube, 1000u), 0x01u);
  EXPECT_EQ(MarkAt(playlist, cube, 2000u), 0x04u);
}

/*!
 * Test that with entry 0 left out before the first Update(), the playlist
 * starts with entry 1, the first favourite.
 */
TEST(PlaylistFavouriteTest, StartsWithTheFirstFavourite) {
  MarkedPlaylist playlist{utl::flash_span<PlaylistEntry>{kFour}};
  CubeFake cube;
  ASSERT_EQ(playlist.SetFavourite(0u, false), utl::Status::Ok());

  uint8_t const first{MarkAt(playlist, cube, 1000u)};

  EXPECT_EQ(first, 0x02u);
}

/*!
 * Test that with the last entry, 3, left out, entry 2 is followed by entry 0:
 * the walk past the end of the table begins at its start.
 */
TEST(PlaylistFavouriteTest, StartsOverPastALastEntryLeftOut) {
  MarkedPlaylist playlist{utl::flash_span<PlaylistEntry>{kFour}};
  CubeFake cube;
  ASSERT_EQ(playlist.SetFavourite(3u, false), utl::Status::Ok());
  ASSERT_EQ(MarkAt(playlist, cube, 1000u), 0x01u);
  ASSERT_EQ(MarkAt(playlist, cube, 2000u), 0x02u);
  ASSERT_EQ(MarkAt(playlist, cube, 3000u), 0x04u);

  uint8_t const fourth{MarkAt(playlist, cube, 4000u)};

  EXPECT_EQ(fourth, 0x01u);
}

/*!
 * Test that entry 1, left out and taken back before it would play, plays
 * after entry 0 again.
 */
TEST(PlaylistFavouriteTest, PlaysAnEntryTakenBack) {
  MarkedPlaylist playlist{utl::flash_span<PlaylistEntry>{kFour}};
  CubeFake cube;
  ASSERT_EQ(playlist.SetFavourite(1u, false), utl::Status::Ok());
  ASSERT_EQ(MarkAt(playlist, cube, 1000u), 0x01u);

  EXPECT_EQ(playlist.SetFavourite(1u, true), utl::Status::Ok());

  EXPECT_TRUE(playlist.IsFavourite(1u));
  EXPECT_EQ(MarkAt(playlist, cube, 2000u), 0x02u);
}

/*!
 * Test that entry 0, left out while it plays, plays on to the end of its
 * second, 1999 ms, and entry 1 follows at 2000 ms.
 */
TEST(PlaylistFavouriteTest, PlaysOnTheEntryLeftOutWhileItPlays) {
  MarkedPlaylist playlist{utl::flash_span<PlaylistEntry>{kFour}};
  CubeFake cube;
  ASSERT_EQ(MarkAt(playlist, cube, 1000u), 0x01u);

  EXPECT_EQ(playlist.SetFavourite(0u, false), utl::Status::Ok());

  EXPECT_EQ(MarkAt(playlist, cube, 1999u), 0x01u);
  EXPECT_EQ(MarkAt(playlist, cube, 2000u), 0x02u);
}

/*!
 * Test that entry 0, the only favourite left, starts anew after its second,
 * as no other is there to follow it: its animation is made anew, so the
 * frame is marked again.
 */
TEST(PlaylistFavouriteTest, PlaysItsOnlyFavouriteAgain) {
  MarkedPlaylist playlist{utl::flash_span<PlaylistEntry>{kFour}};
  CubeFake cube;
  ASSERT_EQ(playlist.SetFavourite(1u, false), utl::Status::Ok());
  ASSERT_EQ(playlist.SetFavourite(2u, false), utl::Status::Ok());
  ASSERT_EQ(playlist.SetFavourite(3u, false), utl::Status::Ok());
  ASSERT_EQ(MarkAt(playlist, cube, 1000u), 0x01u);

  uint8_t const second{MarkAt(playlist, cube, 2000u)};

  EXPECT_EQ(second, 0x01u);
}

/*!
 * Test that entry 3, once 0, 1 and 2 are left out, is the last favourite and
 * cannot be left out too: kWrongState, and it stays a favourite.
 */
TEST(PlaylistFavouriteTest, RefusesToLeaveOutTheLastFavourite) {
  MarkedPlaylist playlist{utl::flash_span<PlaylistEntry>{kFour}};
  ASSERT_EQ(playlist.SetFavourite(0u, false), utl::Status::Ok());
  ASSERT_EQ(playlist.SetFavourite(1u, false), utl::Status::Ok());
  ASSERT_EQ(playlist.SetFavourite(2u, false), utl::Status::Ok());

  EXPECT_EQ(playlist.SetFavourite(3u, false), Error::kWrongState);

  EXPECT_TRUE(playlist.IsFavourite(3u));
}

/*!
 * Test that entry 0, left out already, is left out again while entry 3 is the
 * only favourite: it is not the last favourite, so Ok.
 */
TEST(PlaylistFavouriteTest, LeavesOutAnEntryLeftOutAlready) {
  MarkedPlaylist playlist{utl::flash_span<PlaylistEntry>{kFour}};
  ASSERT_EQ(playlist.SetFavourite(0u, false), utl::Status::Ok());
  ASSERT_EQ(playlist.SetFavourite(1u, false), utl::Status::Ok());
  ASSERT_EQ(playlist.SetFavourite(2u, false), utl::Status::Ok());

  EXPECT_EQ(playlist.SetFavourite(0u, false), utl::Status::Ok());

  EXPECT_FALSE(playlist.IsFavourite(0u));
}

/*!
 * Test that position 4, one beyond the four entries, gives kOutOfRange, and
 * is no favourite.
 */
TEST(PlaylistFavouriteTest, RefusesAPositionBeyondTheTable) {
  MarkedPlaylist playlist{utl::flash_span<PlaylistEntry>{kFour}};

  EXPECT_EQ(playlist.SetFavourite(4u, false), Error::kOutOfRange);

  EXPECT_FALSE(playlist.IsFavourite(4u));
}

/*!
 * Test that in a table of 257 entries, one more than the bits of the
 * favourites, none can be left out, entry 0 among them: kOutOfRange, and it
 * stays a favourite.
 */
TEST(PlaylistFavouriteTest, RefusesAFavouriteOfMoreEntriesThanItTakes) {
  MarkedPlaylist playlist{utl::flash_span<PlaylistEntry>{kOneTooMany}};

  EXPECT_EQ(playlist.SetFavourite(0u, false), Error::kOutOfRange);

  EXPECT_TRUE(playlist.IsFavourite(0u));
}

/*!
 * Test that entry 255 of a table of 256, the last bit of the favourites, is
 * left out.
 */
TEST(PlaylistFavouriteTest, LeavesOutTheLastOfAsManyEntriesAsItTakes) {
  MarkedPlaylist playlist{utl::flash_span<PlaylistEntry>{kMostEntries}};

  EXPECT_EQ(playlist.SetFavourite(255u, false), utl::Status::Ok());

  EXPECT_FALSE(playlist.IsFavourite(255u));
}

/*!
 * Test that entry 256 of a table of 257, beyond the bits of the favourites, is
 * a favourite.
 */
TEST(PlaylistFavouriteTest, MakesAnEntryBeyondThoseItTakesAFavourite) {
  MarkedPlaylist const playlist{utl::flash_span<PlaylistEntry>{kOneTooMany}};

  EXPECT_TRUE(playlist.IsFavourite(256u));
}

/*!
 * Test that entry 32 of a table of 33, beyond what 32 bits hold, is left out.
 */
TEST(PlaylistFavouriteTest, LeavesOutAnEntryBeyondThirtyTwo) {
  MarkedPlaylist playlist{utl::flash_span<PlaylistEntry>{kThirtyThree}};

  EXPECT_EQ(playlist.SetFavourite(32u, false), utl::Status::Ok());

  EXPECT_FALSE(playlist.IsFavourite(32u));
}

/*!
 * Test that a shuffle of the four entries from the seed 0, with entry 3 left
 * out, draws among 0, 1 and 2 alone.
 *
 * - 723471715 % 3 is 1, of 0, 1 and 2: entry 1 first.
 * - 2497366906 % 2 is 0, of 0 and 2: entry 0; 2 is left.
 */
TEST(PlaylistFavouriteTest, ShufflesTheFavouritesAlone) {
  MarkedPlaylist playlist{utl::flash_span<PlaylistEntry>{kFour}};
  CubeFake cube;
  ASSERT_EQ(playlist.SetFavourite(3u, false), utl::Status::Ok());
  ASSERT_EQ(playlist.Shuffle(kSeed), utl::Status::Ok());

  uint8_t const first{MarkAt(playlist, cube, 1000u)};
  uint8_t const second{MarkAt(playlist, cube, 2000u)};
  uint8_t const third{MarkAt(playlist, cube, 3000u)};

  EXPECT_EQ(first, 0x02u);
  EXPECT_EQ(second, 0x01u);
  EXPECT_EQ(third, 0x04u);
}

/*!
 * Test that a shuffle with entry 3 left out begins the next round once the
 * three favourites have played, without the last of them.
 *
 * - The first round, from the seed 0, plays 1, 0 and 2.
 * - 2008045182 % 2 is 0, of 0 and 1, which leave 2 and 3 out: entry 0.
 */
TEST(PlaylistFavouriteTest, BeginsTheNextShuffledRoundAfterTheFavourites) {
  MarkedPlaylist playlist{utl::flash_span<PlaylistEntry>{kFour}};
  CubeFake cube;
  ASSERT_EQ(playlist.SetFavourite(3u, false), utl::Status::Ok());
  ASSERT_EQ(playlist.Shuffle(kSeed), utl::Status::Ok());
  ASSERT_EQ(MarkAt(playlist, cube, 1000u), 0x02u);
  ASSERT_EQ(MarkAt(playlist, cube, 2000u), 0x01u);
  ASSERT_EQ(MarkAt(playlist, cube, 3000u), 0x04u);

  uint8_t const fourth{MarkAt(playlist, cube, 4000u)};

  EXPECT_EQ(fourth, 0x01u);
}

/*!
 * Test that a shuffle of one favourite, entry 2, plays it each round, though
 * it was the last of the round before.
 */
TEST(PlaylistFavouriteTest, ShufflesItsOnlyFavouriteEachRound) {
  MarkedPlaylist playlist{utl::flash_span<PlaylistEntry>{kFour}};
  CubeFake cube;
  ASSERT_EQ(playlist.SetFavourite(0u, false), utl::Status::Ok());
  ASSERT_EQ(playlist.SetFavourite(1u, false), utl::Status::Ok());
  ASSERT_EQ(playlist.SetFavourite(3u, false), utl::Status::Ok());
  ASSERT_EQ(playlist.Shuffle(kSeed), utl::Status::Ok());
  ASSERT_EQ(MarkAt(playlist, cube, 1000u), 0x04u);

  uint8_t const second{MarkAt(playlist, cube, 2000u)};

  EXPECT_EQ(second, 0x04u);
}

/*!
 * Test that the Update() that starts the wipe into High, at 2000 ms, has
 * reached no plane yet: the row of Low stays.
 */
TEST(PlaylistTest, KeepsThePictureBeforeAtTheStartOfATransition) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kWipeIntoHigh}};
  playlist.UseTransitions();
  CubeFake cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(playlist, cube, 2000u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsX(0, 0), 0x0Fu);
}

/*!
 * Test that the wipe along x after its first plane, 0.1 s, makes the voxel at x
 * 0 the dark one of High and leaves the rest of Low: 0x0E.
 */
TEST(PlaylistTest, TakesOverTheNextEntrysPictureAsItsTransitionGoes) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kWipeIntoHigh}};
  playlist.UseTransitions();
  CubeFake cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 2000u), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(playlist, cube, 2100u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsX(0, 0), 0x0Eu);
}

/*!
 * Test that at the end of the wipe, 0.8 s after it began, High shows.
 */
TEST(PlaylistTest, ShowsTheNextEntryOnceItsTransitionIsOver) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kWipeIntoHigh}};
  playlist.UseTransitions();
  CubeFake cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 2000u), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(playlist, cube, 2800u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsX(0, 0), 0xF0u);
}

/*!
 * Test that the 1 s of High counts from the end of its transition at 2800 ms: 1
 * ms short of its end High still shows.
 */
TEST(PlaylistTest, KeepsAnEntryForItsSecondsAfterItsTransition) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kWipeIntoHigh}};
  playlist.UseTransitions();
  CubeFake cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 2000u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 2800u), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(playlist, cube, 3799u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsX(0, 0), 0xF0u);
}

/*!
 * Test that at the end of the 1 s of High after its transition, at 3800 ms, Low
 * plays again, by a cut.
 */
TEST(PlaylistTest, PlaysTheNextEntryAfterTheSecondsAfterItsTransition) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kWipeIntoHigh}};
  playlist.UseTransitions();
  CubeFake cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 2000u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 2800u), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(playlist, cube, 3800u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsX(0, 0), 0x0Fu);
}

/*!
 * Test that the picture of the Counter stands still during the dissolve into
 * it, with no step made by its end, 1 s.
 */
TEST(PlaylistTest, HoldsTheNextAnimationStillDuringItsTransition) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kDissolveIntoCounter}};
  playlist.UseTransitions();
  CubeFake cube;
  ASSERT_EQ(playlist.Update(cube, 0u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 500u), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(playlist, cube, 1000u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsX(1, 0), 0u);
}

/*!
 * Test that the Counter steps after the dissolve into it, which ends at 1000
 * ms.
 *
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

  EXPECT_EQ(cube.frame.GetVoxelsX(1, 0), 1u);
}

/*!
 * Test that the second run of an entry of a dissolve starts by a cut.
 *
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
  ASSERT_EQ(cube.frame.GetVoxelsX(2, 0), 2u);

  EXPECT_EQ(UpdateShown(playlist, cube, 1040u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsX(2, 0), 0u);
}

/*!
 * Test that an Update() at 2100 ms while the frame drawn before waits gives
 * kWrongState and does not draw the first plane of the wipe.
 */
TEST(PlaylistTest, DrawsNoTransitionWhileTheFrameDrawnBeforeWaits) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kWipeIntoHigh}};
  playlist.UseTransitions();
  CubeFake cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 2000u), utl::Status::Ok());

  EXPECT_EQ(playlist.Update(cube, 2100u), Error::kWrongState);

  EXPECT_EQ(cube.frame.GetVoxelsX(0, 0), 0x0Fu);
}

/*!
 * Test that an entry of a wipe without UseTransitions() starts High by a cut,
 * at once.
 */
TEST(PlaylistTest, CutsIntoAnEntryOfATransitionUnlessTurnedOn) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kWipeIntoHigh}};
  CubeFake cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(playlist, cube, 2000u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsX(0, 0), 0xF0u);
}

/*!
 * Test that UseTransitions() while High, begun by a cut, plays lets it end
 * after its 1 s, and Low plays at 3000 ms.
 */
TEST(PlaylistTest, PlaysTheTransitionsFromTheNextEntryOnOnceTurnedOn) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kWipeIntoHigh}};
  CubeFake cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 2000u), utl::Status::Ok());
  playlist.UseTransitions();

  EXPECT_EQ(UpdateShown(playlist, cube, 3000u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsX(0, 0), 0x0Fu);
}

/*!
 * Test that UseTransitions() while the Counter, begun by a cut, plays lets it
 * step on, not held by the dissolve its entry names.
 */
TEST(PlaylistTest, StepsTheEntryItPlaysOnOnceTransitionsAreTurnedOn) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kDissolveIntoCounter}};
  CubeFake cube;
  ASSERT_EQ(playlist.Update(cube, 0u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 10u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 20u), utl::Status::Ok());
  playlist.UseTransitions();

  EXPECT_EQ(UpdateShown(playlist, cube, 30u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsX(1, 0), 3u);
}

/*!
 * Test that an entry of a dissolve and an animation it has not, refused at 2000
 * ms, starts no dissolve, and High plays by a cut at 2010.
 */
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

  EXPECT_EQ(cube.frame.GetVoxelsX(0, 0), 0xF0u);
}

/*!
 * Test that the wipe after a frame refused at 2100 ms draws at 2200 both planes
 * it has reached, x 0 and 1: 0x0C.
 */
TEST(PlaylistTest, CatchesUpOnATransitionAfterARefusedFrame) {
  TestPlaylist playlist{utl::flash_span<PlaylistEntry>{kWipeIntoHigh}};
  playlist.UseTransitions();
  CubeFake cube;
  ASSERT_EQ(playlist.Update(cube, 1000u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(playlist, cube, 2000u), utl::Status::Ok());
  ASSERT_EQ(playlist.Update(cube, 2100u), Error::kWrongState);

  EXPECT_EQ(UpdateShown(playlist, cube, 2200u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsX(0, 0), 0x0Cu);
}

}  // namespace
}  // namespace ledcube
