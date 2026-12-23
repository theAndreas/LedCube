// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "extras/firmware/src/Persistence.h"

#include <avr/eeprom.h>
#include <gtest/gtest.h>
#include <stddef.h>
#include <stdint.h>
#include <utl/status.h>

#include "extras/firmware/src/Settings.h"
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
  persistence().Update(2000u);

  StoredSettings stored{};
  EXPECT_TRUE(ReadStored(stored));
  EXPECT_EQ(stored.brightness, 255u);
}

/*!
 * Test that the brightness set is the one after a reset.
 */
TEST_F(FirmwareTest, KeepsTheBrightness) {
  ASSERT_EQ(Send("2 -B100"), "2 B=100\r\n");
  persistence().Update(2000u);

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
  persistence().Update(2000u);

  Restart();

  EXPECT_EQ(Send("2"), "2 B=120\r\n");
}

/*!
 * Test that settings once written are not written again while unchanged.
 */
TEST_F(FirmwareTest, WritesNothingWhileTheSettingsStay) {
  ASSERT_EQ(Send("2 -B100"), "2 B=100\r\n");
  persistence().Update(2000u);
  size_t const written{mock_eeprom.writes};

  persistence().Update(4000u);

  EXPECT_EQ(mock_eeprom.writes, written);
}

/*!
 * Test that the time of day going on is not written, a write a minute.
 */
TEST_F(FirmwareTest, WritesNothingAsTheTimeOfDayGoesOn) {
  persistence().Update(2000u);
  size_t const written{mock_eeprom.writes};
  ASSERT_EQ(show().Update(120000u), utl::Status::Ok());
  ASSERT_EQ(Send("7"), "7 H=0 M=2\r\n");

  persistence().Update(122000u);

  EXPECT_EQ(mock_eeprom.writes, written);
}

/*!
 * Test that the effect played alone, and its speed, are the ones after a
 * reset.
 */
TEST_F(FirmwareTest, KeepsTheEffectPlayedAloneAndItsSpeed) {
  ASSERT_EQ(Send("3 -E5 -S40"), "3 E=5 S=40\r\n");
  persistence().Update(2000u);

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
  persistence().Update(2000u);

  Restart();

  EXPECT_EQ(Send("4"), "4 A=1 M=0\r\n");
  EXPECT_EQ(Send("3"), "3 E=7 S=" + OwnSpeed(7u) + "\r\n");
}

/*!
 * Test that a shuffled playlist is shuffled after a reset.
 */
TEST_F(FirmwareTest, KeepsThePlaylistShuffled) {
  ASSERT_EQ(Send("4 -M1"), "4 A=1 M=1\r\n");
  persistence().Update(2000u);

  Restart();

  EXPECT_EQ(Send("4"), "4 A=1 M=1\r\n");
}

/*!
 * Test that the text and the speed of a kind of text are the ones after a
 * reset.
 */
TEST_F(FirmwareTest, KeepsTheTextAndItsSpeed) {
  ASSERT_EQ(Send("5 -K2 -S90 -THello"), "5 K=2 S=90 T=Hello\r\n");
  persistence().Update(2000u);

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
 * Test that a block of another sketch, of another magic, is not read.
 */
TEST_F(FirmwareTest, StartsOnItsDefaultsFromAnotherSketch) {
  ASSERT_EQ(Send("2 -B100"), "2 B=100\r\n");
  ASSERT_EQ(Send("1 -A5"), "1 R=1\r\n");
  StoredSettings stored{};
  ASSERT_TRUE(ReadStored(stored));
  // The checksum, a sum of the bytes, follows the magic's lower byte.
  stored.magic = static_cast<uint16_t>(stored.magic + 1u);
  stored.checksum = static_cast<uint8_t>(stored.checksum + 1u);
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
  // The checksum, a sum of the bytes, follows the version.
  stored.version = static_cast<uint8_t>(stored.version + 1u);
  stored.checksum = static_cast<uint8_t>(stored.checksum + 1u);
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
