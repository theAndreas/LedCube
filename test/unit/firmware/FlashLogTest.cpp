// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include <gtest/gtest.h>
#include <stddef.h>
#include <stdint.h>
#include <utl/status.h>

#include "extras/firmware/src/Persistence.h"
#include "extras/firmware/src/StoredSettings.h"
#include "test/support/TestShow.h"
#include "test/support/fakes/DimmingCubeFake.h"
#include "test/support/fakes/FlashFake.h"
#include "test/support/fixtures/unit/firmware/FlashLogFixture.h"

namespace firmware {
namespace {

/*!
 * Test that erased sectors keep no block.
 */
TEST_F(FlashLogTest, FindsNothingInErasedSectors) {
  EXPECT_EQ(KeptAfterAReset(), kNothing);
}

/*!
 * Test that the block written last is the one kept, of one, two and three that
 * lie in a sector.
 */
TEST_F(FlashLogTest, KeepsTheBlockWrittenLast) {
  TestLog log{flash()};

  Write(log, 10u);
  EXPECT_EQ(KeptAfterAReset(), 10u);
  Write(log, 20u);
  EXPECT_EQ(KeptAfterAReset(), 20u);
  Write(log, 30u);
  EXPECT_EQ(KeptAfterAReset(), 30u);

  EXPECT_EQ(flash().erased, 0u);
}

/*!
 * Test that a block that is kept already is not written again, nor after a
 * reset, once the log has read it.
 */
TEST_F(FlashLogTest, WritesNothingThatIsKeptAlready) {
  TestLog before{flash()};
  Write(before, 10u);
  Write(before, 10u);
  TestLog after{flash()};
  StoredSettings stored{};
  ASSERT_TRUE(after.Read(stored));

  Write(after, 10u);

  EXPECT_EQ(flash().programmed, TestLog::kWordsPerRecord);
}

/*!
 * Test that a step writes a word, so that the show and the serial port wait
 * for no more.
 */
TEST_F(FlashLogTest, WritesAWordAStep) {
  TestLog log{flash()};
  log.Start(BlockOf(10u));

  log.Step();
  EXPECT_EQ(flash().programmed, 1u);
  log.Step();
  EXPECT_EQ(flash().programmed, 2u);

  EXPECT_FALSE(log.IsDone());
}

/*!
 * Test that a write cut short after any of its words, as by a loss of power,
 * leaves the block before as the one kept, and that the next write goes behind
 * it, no word programmed twice.
 */
TEST_F(FlashLogTest, KeepsTheBlockBeforeAWriteCutShort) {
  for (size_t words{1u}; words < TestLog::kWordsPerRecord; words++) {
    flash() = FlashFake{};
    TestLog cut{flash()};
    Write(cut, 10u);
    cut.Start(BlockOf(20u));
    for (size_t word{0u}; word < words; word++) {
      cut.Step();
    }

    TestLog after{flash()};
    StoredSettings stored{};
    ASSERT_TRUE(after.Read(stored)) << words;
    EXPECT_EQ(stored.brightness, 10u) << words;
    Write(after, 30u);

    EXPECT_EQ(KeptAfterAReset(), 30u) << words;
    EXPECT_EQ(flash().programmed_twice, 0u) << words;
  }
}

/*!
 * Test that a block started over one under way is written behind what is there
 * of that, and is the one kept.
 */
TEST_F(FlashLogTest, WritesBehindAWriteItGivesUp) {
  TestLog log{flash()};
  log.Start(BlockOf(10u));
  log.Step();

  Write(log, 20u);

  EXPECT_EQ(KeptAfterAReset(), 20u);
  EXPECT_EQ(flash().programmed_twice, 0u);
}

/*!
 * Test that the log goes on in the other sector once one is full, each time
 * after an erase, and that the block written last is the one kept throughout.
 */
TEST_F(FlashLogTest, TakesTheSectorsInTurn) {
  TestLog log{flash()};

  for (uint8_t brightness{1u}; brightness <= 10u; brightness++) {
    Write(log, brightness);
    EXPECT_EQ(KeptAfterAReset(), brightness);
  }

  // Three blocks in each: before the 4th, the 7th and the 10th.
  EXPECT_EQ(flash().erased, 3u);
  EXPECT_EQ(flash().programmed_twice, 0u);
}

/*!
 * Test that a full log is written to only once it is erased.
 */
TEST_F(FlashLogTest, WaitsForTheErase) {
  TestLog log{flash()};
  Write(log, 10u);
  Write(log, 20u);
  Write(log, 30u);
  size_t const programmed{flash().programmed};

  log.Start(BlockOf(40u));
  log.Finish();

  EXPECT_TRUE(log.NeedsErase());
  EXPECT_EQ(flash().programmed, programmed);
}

/*!
 * Test that an erase cut short by a loss of power, after any of its words,
 * leaves the block before as the one kept, not one of the older blocks in the
 * sector erased, and that the log goes on from there.
 */
TEST_F(FlashLogTest, KeepsTheBlockBeforeAnEraseCutShort) {
  for (size_t words{0u}; words <= FlashFake::kWordsPerSector; words++) {
    flash() = FlashFake{};
    TestLog cut{flash()};
    for (uint8_t brightness{1u}; brightness <= 6u; brightness++) {
      Write(cut, brightness);
    }
    flash().erased_words = words;
    cut.Start(BlockOf(7u));
    cut.Erase();
    flash().erased_words = FlashFake::kWordsPerSector;

    TestLog after{flash()};
    StoredSettings stored{};
    ASSERT_TRUE(after.Read(stored)) << words;
    EXPECT_EQ(stored.brightness, 6u) << words;
    Write(after, 8u);

    EXPECT_EQ(KeptAfterAReset(), 8u) << words;
    EXPECT_EQ(flash().programmed_twice, 0u) << words;
  }
}

/*!
 * Test that a record whose number no longer is the inverse of its twin, as an
 * erase cut short may leave it, is not taken for the newest.
 */
TEST_F(FlashLogTest, ReadsNoRecordOfADamagedNumber) {
  TestLog log{flash()};
  Write(log, 10u);
  Write(log, 20u);
  flash().sectors[0][0] = 0xFFu;

  EXPECT_EQ(KeptAfterAReset(), 20u);
}

/*!
 * Test that sectors full of what another sketch left keep nothing, and that one
 * is erased for the first block.
 */
TEST_F(FlashLogTest, ErasesWhatAnotherSketchLeft) {
  flash().sectors[0].fill(0x12345678u);
  flash().sectors[1].fill(0x12345678u);
  TestLog log{flash()};
  StoredSettings stored{};
  EXPECT_FALSE(log.Read(stored));

  Write(log, 10u);

  EXPECT_EQ(flash().erased, 1u);
  EXPECT_EQ(KeptAfterAReset(), 10u);
}

/*!
 * Test that a whole record of a block this firmware does not read, as of
 * another version, is not the one kept.
 */
TEST_F(FlashLogTest, ReadsNoBlockOfAnotherVersion) {
  TestLog log{flash()};
  Write(log, 10u);
  StoredSettings other{BlockOf(20u)};
  other.version = static_cast<uint8_t>(other.version + 1u);
  other.checksum = ChecksumOf(other);

  log.Start(other);
  log.Finish();

  EXPECT_EQ(KeptAfterAReset(), 10u);
}

/*!
 * Test that a block the flash did not take is written again by the next write,
 * and the one before is kept until then.
 */
TEST_F(FlashLogTest, WritesABlockAgainThatTheFlashDidNotTake) {
  TestLog log{flash()};
  Write(log, 10u);
  flash().takes_words = false;
  Write(log, 20u);
  uint8_t const after_the_failure{KeptAfterAReset()};
  flash().takes_words = true;

  Write(log, 20u);

  EXPECT_EQ(after_the_failure, 10u);
  EXPECT_EQ(KeptAfterAReset(), 20u);
}

/*!
 * Test that a sector that no longer erases is erased once and then left alone,
 * as each time would darken the cube again, and that its last block stays.
 */
TEST_F(FlashLogTest, GivesUpOnASectorThatDoesNotErase) {
  TestLog log{flash()};
  Write(log, 10u);
  Write(log, 20u);
  Write(log, 30u);
  flash().sectors[1].fill(0u);
  flash().erased_words = 0u;

  Write(log, 40u);
  Write(log, 50u);

  EXPECT_TRUE(log.IsDone());
  EXPECT_EQ(flash().erased, 1u);
  EXPECT_EQ(KeptAfterAReset(), 30u);
}

/*!
 * Test that the settings are the ones after a reset, written within some
 * updates from two seconds on, as they are in the EEPROM.
 */
TEST_F(FlashPersistenceTest, KeepsTheSettings) {
  ASSERT_EQ(show().SetBrightness(100u), utl::Status::Ok());
  for (size_t update{0u}; update < TestLog::kWordsPerRecord; update++) {
    persistence().Update(2000u);
  }

  DimmingCubeFake cube;
  TestShow show{cube};
  TestLog log{flash()};
  Persistence<TestShow, TestLog> after{show, log};
  after.Load(1u);

  EXPECT_EQ(show.brightness(), 100u);
}

/*!
 * Test that the cube is dark while a full log is erased, as the controller
 * stands still and would leave a layer lit, and lights again after it.
 */
TEST_F(FlashPersistenceTest, DarkensTheCubeWhileTheLogIsErased) {
  FillTheLog();
  bool lit_meanwhile{true};
  flash().on_erase = [this, &lit_meanwhile] { lit_meanwhile = cube().running; };

  persistence().Update(2000u);

  EXPECT_EQ(flash().erased, 1u);
  EXPECT_FALSE(lit_meanwhile);
  EXPECT_TRUE(cube().running);
  EXPECT_TRUE(show().IsRunning());
}

/*!
 * Test that a cube that was stopped stays dark once the log is erased, here for
 * the action save.
 */
TEST_F(FlashPersistenceTest, LeavesAStoppedCubeDark) {
  FillTheLog();
  ASSERT_EQ(show().Halt(), utl::Status::Ok());
  ASSERT_EQ(show().SetBrightness(100u), utl::Status::Ok());

  persistence().Save();

  EXPECT_EQ(flash().erased, 1u);
  EXPECT_FALSE(cube().running);
  EXPECT_EQ(KeptAfterAReset(), 100u);
}

}  // namespace
}  // namespace firmware
