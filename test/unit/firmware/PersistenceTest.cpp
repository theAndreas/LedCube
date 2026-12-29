// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include <avr/eeprom.h>
#include <gtest/gtest.h>
#include <stddef.h>
#include <stdint.h>
#include <utl/status.h>

#include "extras/firmware/src/EepromStorage.h"
#include "extras/firmware/src/Settings.h"
#include "extras/firmware/src/StoredSettings.h"
#include "test/support/fixtures/unit/firmware/FirmwareFixture.h"

namespace firmware {
namespace {

/*!
 * Test that the firmware starts on its own settings where the EEPROM is new.
 */
TEST_F(FirmwareTest, StartsOnItsDefaultsFromANewEeprom) {
  EXPECT_EQ(Send("2"), "2 B=255\r\n");
  EXPECT_EQ(Send("4"), "4 A=1 M=0\r\n");
}

/*!
 * Test that a change is not written before two seconds have passed.
 */
TEST_F(FirmwareTest, WritesNothingBeforeTwoSeconds) {
  ASSERT_EQ(Send("2 -B100"), "2 B=100\r\n");

  persistence().Update(1999u);

  EXPECT_EQ(mock_eeprom.writes, 0u);
}

/*!
 * Test that a new EEPROM takes the settings the firmware starts with.
 */
TEST_F(FirmwareTest, WritesTheSettingsItStartsWith) {
  KeepAt(2000u);

  StoredSettings stored{};
  EXPECT_TRUE(ReadStored(stored));
  EXPECT_EQ(stored.brightness, 255u);
}

/*!
 * Test that the brightness set is the one after a reset.
 */
TEST_F(FirmwareTest, KeepsTheBrightness) {
  ASSERT_EQ(Send("2 -B100"), "2 B=100\r\n");
  KeepAt(2000u);

  Restart();

  EXPECT_EQ(Send("2"), "2 B=100\r\n");
  EXPECT_EQ(cube().brightness, 100u);
}

/*!
 * Test that the last of the messages of two seconds is the one kept.
 */
TEST_F(FirmwareTest, KeepsTheLastOfABurstOfMessages) {
  ASSERT_EQ(Send("2 -B100"), "2 B=100\r\n");
  persistence().Update(1000u);
  ASSERT_EQ(Send("2 -B120"), "2 B=120\r\n");
  KeepAt(2000u);

  Restart();

  EXPECT_EQ(Send("2"), "2 B=120\r\n");
}

/*!
 * Test that settings once written are not written again while unchanged.
 */
TEST_F(FirmwareTest, WritesNothingWhileTheSettingsStay) {
  ASSERT_EQ(Send("2 -B100"), "2 B=100\r\n");
  KeepAt(2000u);
  size_t const written{mock_eeprom.writes};

  KeepAt(4000u);

  EXPECT_EQ(mock_eeprom.writes, written);
}

/*!
 * Test that an update writes a byte at most, so that the show and the serial
 * port wait for no more: the write of a new block, of more than 100 bytes, is
 * begun by the first at 2 s and goes on at the next.
 */
TEST_F(FirmwareTest, WritesAByteAnUpdate) {
  persistence().Update(2000u);
  size_t const first{mock_eeprom.writes};
  persistence().Update(2001u);
  size_t const second{mock_eeprom.writes};
  KeepAt(2002u);

  EXPECT_EQ(first, 1u);
  EXPECT_EQ(second, 2u);
  EXPECT_GT(mock_eeprom.writes, 100u);
}

/*!
 * Test that an update does not wait for the EEPROM: while it is busy with the
 * byte before, it writes none, and goes on once it is ready.
 */
TEST_F(FirmwareTest, WritesNothingWhileTheEepromIsBusy) {
  persistence().Update(2000u);
  mock_eeprom.busy = true;
  persistence().Update(2001u);
  size_t const while_busy{mock_eeprom.writes};
  mock_eeprom.busy = false;
  persistence().Update(2004u);

  EXPECT_EQ(while_busy, 1u);
  EXPECT_EQ(mock_eeprom.writes, 2u);
}

/*!
 * Test that a change while a block is written is left for the next write, so
 * that each block is of one moment: the first is whole with the brightness
 * before, and the change is kept 2 s later.
 */
TEST_F(FirmwareTest, WritesABlockOfOneMoment) {
  ASSERT_EQ(Send("2 -B100"), "2 B=100\r\n");
  persistence().Update(2000u);
  ASSERT_EQ(Send("2 -B120"), "2 B=120\r\n");

  KeepAt(2001u);
  StoredSettings before{};
  bool const whole{ReadStored(before)};
  KeepAt(4000u);
  StoredSettings after{};
  bool const whole_again{ReadStored(after)};

  EXPECT_TRUE(whole);
  EXPECT_EQ(before.brightness, 100u);
  EXPECT_TRUE(whole_again);
  EXPECT_EQ(after.brightness, 120u);
}

/*!
 * Test that a write that takes longer than 2 s, as where an effect draws for
 * long, is ended before the next: the next is due at 4 s, but the first block
 * the EEPROM holds whole is still that of the brightness before the change.
 */
TEST_F(FirmwareTest, EndsALongWriteBeforeTheNext) {
  ASSERT_EQ(Send("2 -B100"), "2 B=100\r\n");
  persistence().Update(2000u);
  ASSERT_EQ(Send("2 -B120"), "2 B=120\r\n");

  StoredSettings const first{FirstWholeAt(4000u)};
  KeepAt(4000u);
  StoredSettings second{};
  bool const whole{ReadStored(second)};

  EXPECT_EQ(first.brightness, 100u);
  EXPECT_TRUE(whole);
  EXPECT_EQ(second.brightness, 120u);
}

/*!
 * Test that the action save waits for the last byte too: the EEPROM, busy
 * before, is ready once it has answered.
 */
TEST_F(FirmwareTest, AnswersTheActionSaveOnceTheEepromIsReady) {
  mock_eeprom.busy = true;

  EXPECT_EQ(Send("1 -A5"), "1 R=1\r\n");

  EXPECT_FALSE(mock_eeprom.busy);
}

/*!
 * Test that the action save ends a write under way, which would else go on to
 * write the older settings over those saved.
 */
TEST_F(FirmwareTest, SavesOverAWriteUnderWay) {
  ASSERT_EQ(Send("2 -B100"), "2 B=100\r\n");
  persistence().Update(2000u);
  ASSERT_EQ(Send("2 -B120"), "2 B=120\r\n");

  ASSERT_EQ(Send("1 -A5"), "1 R=1\r\n");
  KeepAt(2001u);
  Restart();

  EXPECT_EQ(Send("2"), "2 B=120\r\n");
}

/*!
 * Test that the time of day going on is not written, a write a minute.
 */
TEST_F(FirmwareTest, WritesNothingAsTheTimeOfDayGoesOn) {
  KeepAt(2000u);
  size_t const written{mock_eeprom.writes};
  ASSERT_EQ(show().Update(120000u), utl::Status::Ok());
  ASSERT_EQ(Send("7"), "7 H=0 M=2\r\n");

  KeepAt(122000u);

  EXPECT_EQ(mock_eeprom.writes, written);
}

/*!
 * Test that the effect played alone, and its speed, are the ones after a
 * reset.
 */
TEST_F(FirmwareTest, KeepsTheEffectPlayedAloneAndItsSpeed) {
  ASSERT_EQ(Send("3 -E5 -S40"), "3 E=5 S=40\r\n");
  KeepAt(2000u);

  Restart();

  EXPECT_EQ(Send("4"), "4 A=0 M=0\r\n");
  EXPECT_EQ(Send("3"), "3 E=5 S=40\r\n");
}

/*!
 * Test that the playlist shown again keeps the effect chosen before for
 * message 3.
 */
TEST_F(FirmwareTest, KeepsTheEffectChosenBesideThePlaylist) {
  ASSERT_EQ(Send("3 -E7"), "3 E=7 S=" + OwnSpeed(7u) + "\r\n");
  ASSERT_EQ(Send("4 -A1"), "4 A=1 M=0\r\n");
  KeepAt(2000u);

  Restart();

  EXPECT_EQ(Send("4"), "4 A=1 M=0\r\n");
  EXPECT_EQ(Send("3"), "3 E=7 S=" + OwnSpeed(7u) + "\r\n");
}

/*!
 * Test that a shuffled playlist is shuffled after a reset.
 */
TEST_F(FirmwareTest, KeepsThePlaylistShuffled) {
  ASSERT_EQ(Send("4 -M1"), "4 A=1 M=1\r\n");
  KeepAt(2000u);

  Restart();

  EXPECT_EQ(Send("4"), "4 A=1 M=1\r\n");
}

/*!
 * Test that the text and the speed of a kind of text are the ones after a
 * reset.
 */
TEST_F(FirmwareTest, KeepsTheTextAndItsSpeed) {
  ASSERT_EQ(Send("5 -K2 -S90 -THello"), "5 K=2 S=90 T=Hello\r\n");
  KeepAt(2000u);

  Restart();

  EXPECT_EQ(Send("5 -K2"), "5 K=2 S=90 T=Hello\r\n");
}

/*!
 * Test that the action save writes the settings at once.
 */
TEST_F(FirmwareTest, SavesAtTheActionSave) {
  ASSERT_EQ(Send("2 -B100"), "2 B=100\r\n");

  EXPECT_EQ(Send("1 -A5"), "1 R=1\r\n");

  Restart();
  EXPECT_EQ(Send("2"), "2 B=100\r\n");
}

/*!
 * Test that the time of day is not kept.
 */
TEST_F(FirmwareTest, KeepsNoTimeOfDay) {
  ASSERT_EQ(Send("7 -H5 -M30"), "7 H=5 M=30\r\n");
  ASSERT_EQ(Send("1 -A5"), "1 R=1\r\n");

  Restart();

  EXPECT_EQ(Send("7"), "7 H=0 M=0\r\n");
}

/*!
 * Test that a block of which a byte changed, as a write cut short by a reset
 * leaves it, is not read.
 */
TEST_F(FirmwareTest, StartsOnItsDefaultsFromADamagedBlock) {
  ASSERT_EQ(Send("2 -B100"), "2 B=100\r\n");
  ASSERT_EQ(Send("1 -A5"), "1 R=1\r\n");
  mock_eeprom.bytes[0] = static_cast<uint8_t>(mock_eeprom.bytes[0] + 1u);

  Restart();

  EXPECT_EQ(Send("2"), "2 B=255\r\n");
}

/*!
 * Test that a write cut short after any of its bytes, as by a loss of power,
 * leaves no block that is read with some settings of before and some new. Its
 * last two bytes, the playlist shown no more and shuffled, go down by 1 and up
 * by 1, so that a sum would take the block without them for the whole one.
 */
TEST_F(FirmwareTest, ReadsNoBlockOfAWriteCutShort) {
  EXPECT_EQ(CountMixedBlocks({"2 -B100", "4 -M1", "3 -E0"}), 0u);
}

/*!
 * Test that a block of another sketch, of another magic, is not read.
 */
TEST_F(FirmwareTest, StartsOnItsDefaultsFromAnotherSketch) {
  ASSERT_EQ(Send("2 -B100"), "2 B=100\r\n");
  ASSERT_EQ(Send("1 -A5"), "1 R=1\r\n");
  StoredSettings stored{};
  ASSERT_TRUE(ReadStored(stored));
  stored.magic = static_cast<uint16_t>(stored.magic + 1u);
  stored.checksum = ChecksumOf(stored);
  WriteStored(stored);

  Restart();

  EXPECT_EQ(Send("2"), "2 B=255\r\n");
}

/*!
 * Test that a block of another version of the firmware is not read.
 */
TEST_F(FirmwareTest, StartsOnItsDefaultsFromAnotherVersion) {
  ASSERT_EQ(Send("2 -B100"), "2 B=100\r\n");
  ASSERT_EQ(Send("1 -A5"), "1 R=1\r\n");
  StoredSettings stored{};
  ASSERT_TRUE(ReadStored(stored));
  stored.version = static_cast<uint8_t>(stored.version + 1u);
  stored.checksum = ChecksumOf(stored);
  WriteStored(stored);

  Restart();

  EXPECT_EQ(Send("2"), "2 B=255\r\n");
}

/*!
 * Test that a block of an effect the firmware has not is not read.
 */
TEST_F(FirmwareTest, StartsOnItsDefaultsFromAnEffectBeyondItsOwn) {
  ASSERT_EQ(Send("2 -B100"), "2 B=100\r\n");
  ASSERT_EQ(Send("1 -A5"), "1 R=1\r\n");
  StoredSettings stored{};
  ASSERT_TRUE(ReadStored(stored));
  stored.effect = kEffects;
  Seal(stored);
  WriteStored(stored);

  Restart();

  EXPECT_EQ(Send("2"), "2 B=255\r\n");
}

/*!
 * Test that a block of a text longer than its buffer is not read.
 */
TEST_F(FirmwareTest, StartsOnItsDefaultsFromATextBeyondItsBuffer) {
  ASSERT_EQ(Send("2 -B100"), "2 B=100\r\n");
  ASSERT_EQ(Send("1 -A5"), "1 R=1\r\n");
  StoredSettings stored{};
  ASSERT_TRUE(ReadStored(stored));
  stored.text_length = static_cast<uint8_t>(kTextCapacity + 1u);
  Seal(stored);
  WriteStored(stored);

  Restart();

  EXPECT_EQ(Send("2"), "2 B=255\r\n");
}

}  // namespace
}  // namespace firmware
