// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include <gtest/gtest.h>
#include <utl/status.h>

#include <string>

#include "extras/firmware/src/Settings.h"
#include "extras/firmware/src/Version.h"
#include "ledcube/Frame.h"
#include "test/support/fixtures/unit/firmware/FirmwareFixture.h"
#include "test/support/frames.h"

namespace firmware {
namespace {

/*!
 * Test that message 1 without an option answers that the show runs.
 */
TEST_F(FirmwareTest, AnswersThatTheShowRuns) {
  EXPECT_EQ(Send("1"), "1 R=1\r\n");
}

/*!
 * Test that the action stop darkens the cube().
 */
TEST_F(FirmwareTest, StopsTheShow) {
  EXPECT_EQ(Send("1 -A2"), "1 R=0\r\n");

  EXPECT_FALSE(cube().running);
}

/*!
 * Test that the action start lights the cube again after a stop.
 */
TEST_F(FirmwareTest, StartsTheShowAgain) {
  ASSERT_EQ(Send("1 -A2"), "1 R=0\r\n");

  EXPECT_EQ(Send("1 -A1"), "1 R=1\r\n");

  EXPECT_TRUE(cube().running);
}

/*!
 * Test that an action of no number answers that it is out of range.
 */
TEST_F(FirmwareTest, RefusesAnUnknownAction) {
  EXPECT_EQ(Send("1 -A6"), "1 Error=4:A R=1\r\n");
}

/*!
 * Test that the action next goes back to the playlist from an effect alone.
 */
TEST_F(FirmwareTest, ShowsThePlaylistAtTheActionNext) {
  ASSERT_EQ(Send("3 -E5"), "3 E=5 S=" + OwnSpeed(5u) + "\r\n");

  ASSERT_EQ(Send("1 -A3"), "1 R=1\r\n");

  EXPECT_EQ(Send("4"), "4 A=1 M=0\r\n");
}

/*!
 * Test that the action clear darkens a voxel set before.
 */
TEST_F(FirmwareTest, ClearsTheVoxels) {
  ASSERT_EQ(Send("6 -X1 -Y2 -Z3 -L1"), "6 X=1 Y=2 Z=3 L=1\r\n");

  ASSERT_EQ(Send("1 -A4"), "1 R=1\r\n");

  EXPECT_EQ(Send("6"), "6 X=1 Y=2 Z=3 L=0\r\n");
}

/*!
 * Test that message 2 sets the brightness of the cube().
 */
TEST_F(FirmwareTest, SetsTheBrightness) {
  EXPECT_EQ(Send("2 -B100"), "2 B=100\r\n");

  EXPECT_EQ(cube().brightness, 100u);
}

/*!
 * Test that message 2 without an option answers the full brightness at the
 * start.
 */
TEST_F(FirmwareTest, AnswersTheBrightness) {
  EXPECT_EQ(Send("2"), "2 B=255\r\n");
}

/*!
 * Test that message 3 without an option answers effect 0 at its own time.
 */
TEST_F(FirmwareTest, AnswersTheFirstEffect) {
  EXPECT_EQ(Send("3"), "3 E=0 S=" + OwnSpeed(0u) + "\r\n");
}

/*!
 * Test that message 3 plays an effect alone and sets its time of a step.
 */
TEST_F(FirmwareTest, PlaysAnEffectAloneAtItsTime) {
  EXPECT_EQ(Send("3 -E5 -S40"), "3 E=5 S=40\r\n");

  EXPECT_EQ(TheSettings().effect_speeds[5], 40u);
  EXPECT_FALSE(show().IsPlaylistShown());
}

/*!
 * Test that a time of a step alone sets it for the effect played alone.
 */
TEST_F(FirmwareTest, SetsTheTimeOfTheEffectPlayedAlone) {
  ASSERT_EQ(Send("3 -E5"), "3 E=5 S=" + OwnSpeed(5u) + "\r\n");

  EXPECT_EQ(Send("3 -S30"), "3 E=5 S=30\r\n");
}

/*!
 * Test that a time of a step beyond 65535 ms is refused, and the time stays.
 */
TEST_F(FirmwareTest, RefusesATimeOfAStepBeyondSixteenBits) {
  EXPECT_EQ(Send("3 -S65536"), "3 Error=4:S E=0 S=" + OwnSpeed(0u) + "\r\n");
}

/*!
 * Test that effect 130, beyond the last, is refused, and effect 0 stays.
 */
TEST_F(FirmwareTest, RefusesAnEffectBeyondTheLast) {
  EXPECT_EQ(Send("3 -E130"), "3 Error=4:E E=0 S=" + OwnSpeed(0u) + "\r\n");

  EXPECT_TRUE(show().IsPlaylistShown());
}

/*!
 * Test that message 4 shuffles the playlist.
 */
TEST_F(FirmwareTest, ShufflesThePlaylist) {
  EXPECT_EQ(Send("4 -M1"), "4 A=1 M=1\r\n");
}

/*!
 * Test that a shuffled playlist starts with another entry than one in order,
 * which starts with the same each time.
 */
TEST_F(FirmwareTest, PlaysAShuffledPlaylistInAnotherOrder) {
  ledcube::Frame const in_order{FirstPicture()};
  Restart();
  ASSERT_EQ(ledcube::CountDiffering(in_order, FirstPicture()), 0u);

  Restart();
  ASSERT_EQ(Send("4 -M1"), "4 A=1 M=1\r\n");

  EXPECT_NE(ledcube::CountDiffering(in_order, FirstPicture()), 0u);
}

/*!
 * Test that message 4 plays a shuffled playlist in order again.
 */
TEST_F(FirmwareTest, PlaysThePlaylistInOrderAgain) {
  ASSERT_EQ(Send("4 -M1"), "4 A=1 M=1\r\n");

  EXPECT_EQ(Send("4 -M0"), "4 A=1 M=0\r\n");
}

/*!
 * Test that message 4 turns the playlist off, for the effect played last, and
 * on again.
 */
TEST_F(FirmwareTest, TurnsThePlaylistOffAndOn) {
  ASSERT_EQ(Send("4 -A0"), "4 A=0 M=0\r\n");

  EXPECT_EQ(Send("4 -A1"), "4 A=1 M=0\r\n");
}

/*!
 * Test that a mode of 2 is refused.
 */
TEST_F(FirmwareTest, RefusesAModeBeyondShuffled) {
  EXPECT_EQ(Send("4 -M2"), "4 Error=4:M A=1 M=0\r\n");
}

/*!
 * Test that message 5 without an option answers the text as the firmware
 * starts, scrolling at 80 ms.
 */
TEST_F(FirmwareTest, AnswersTheText) {
  EXPECT_EQ(Send("5"), "5 K=0 S=80 T=LedCube\r\n");
}

/*!
 * Test that message 5 plays a text alone, circling, at its time, and keeps it.
 */
TEST_F(FirmwareTest, PlaysATextAlone) {
  EXPECT_EQ(Send("5 -K2 -S70 -THallo"), "5 K=2 S=70 T=Hallo\r\n");

  EXPECT_EQ(TheSettings().text_speeds[2], 70u);
  EXPECT_FALSE(show().IsPlaylistShown());
}

/*!
 * Test that an empty text is kept as one.
 */
TEST_F(FirmwareTest, KeepsAnEmptyText) {
  EXPECT_EQ(Send("5 -T"), "5 K=0 S=80 T=\r\n");
}

/*!
 * Test that kind 5, beyond arriving, is refused.
 */
TEST_F(FirmwareTest, RefusesAKindBeyondTheLast) {
  EXPECT_EQ(Send("5 -K5"), "5 Error=4:K K=0 S=80 T=LedCube\r\n");
}

/*!
 * Test that message 6 lights a voxel, which the next update shows.
 */
TEST_F(FirmwareTest, LightsAVoxel) {
  ASSERT_EQ(Send("6 -X1 -Y2 -Z3 -L1"), "6 X=1 Y=2 Z=3 L=1\r\n");

  EXPECT_EQ(show().Update(0u), utl::Status::Ok());

  EXPECT_EQ(cube().frame.GetVoxel(1u, 2u, 3u), 1u);
}

/*!
 * Test that a position of 8 is refused, and the voxel chosen stays.
 */
TEST_F(FirmwareTest, RefusesAVoxelBeyondTheCube) {
  EXPECT_EQ(Send("6 -X8"), "6 Error=4:X X=0 Y=0 Z=0 L=0\r\n");
}

/*!
 * Test that a voxel lit by 2 is refused.
 */
TEST_F(FirmwareTest, RefusesALightBeyondOn) {
  EXPECT_EQ(Send("6 -L2"), "6 Error=4:L X=0 Y=0 Z=0 L=0\r\n");
}

/*!
 * Test that message 7 sets the time of day.
 */
TEST_F(FirmwareTest, SetsTheTime) {
  EXPECT_EQ(Send("7 -H12 -M34"), "7 H=12 M=34\r\n");
}

/*!
 * Test that hour 24 is refused, and the minutes given are set.
 */
TEST_F(FirmwareTest, RefusesAnHourBeyondTheDay) {
  EXPECT_EQ(Send("7 -H24 -M5"), "7 Error=4:H H=0 M=5\r\n");
}

/*!
 * Test that minute 60 is refused.
 */
TEST_F(FirmwareTest, RefusesAMinuteBeyondTheHour) {
  EXPECT_EQ(Send("7 -M60"), "7 Error=4:M H=0 M=0\r\n");
}

/*!
 * Test that the time set at 12:59 is 13:00 a minute later.
 */
TEST_F(FirmwareTest, KeepsTheTimeOn) {
  ASSERT_EQ(Send("7 -H12 -M59", 1000u), "7 H=12 M=59\r\n");

  ASSERT_EQ(show().Update(61000u), utl::Status::Ok());

  EXPECT_EQ(Send("7"), "7 H=13 M=0\r\n");
}

/*!
 * Test that the time set at 23:59 is midnight a minute later, across the
 * overflow of millis().
 */
TEST_F(FirmwareTest, KeepsTheTimeOnPastMidnight) {
  ASSERT_EQ(Send("7 -H23 -M59", 0xFFFFFF00u), "7 H=23 M=59\r\n");

  ASSERT_EQ(show().Update(0x0000EA60u), utl::Status::Ok());

  EXPECT_EQ(Send("7"), "7 H=0 M=0\r\n");
}

/*!
 * Test that message 8 answers the version, the seconds since the start and the
 * free memory.
 */
TEST_F(FirmwareTest, AnswersTheStatus) {
  std::string const version{LEDCUBE_FIRMWARE_VERSION};

  EXPECT_EQ(Send("8", 12345u), "8 V=" + version + " U=12 F=345\r\n");
}

/*!
 * Test that an option of message 8 is refused, as it takes none.
 */
TEST_F(FirmwareTest, RefusesAnOptionOfTheStatus) {
  std::string const version{LEDCUBE_FIRMWARE_VERSION};

  EXPECT_EQ(Send("8 -X1"), "8 Error=3:X V=" + version + " U=0 F=345\r\n");
}

/*!
 * Test that message 9, beyond the last, is answered as unknown.
 */
TEST_F(FirmwareTest, RefusesAnUnknownMessage) {
  EXPECT_EQ(Send("9 -A1"), "Error=2\r\n");
}

/*!
 * Test that a line cut as too long is answered so.
 */
TEST_F(FirmwareTest, RefusesALineTooLong) {
  EXPECT_EQ(SendTooLong("5 -T"), "Error=1\r\n");
}

}  // namespace
}  // namespace firmware
