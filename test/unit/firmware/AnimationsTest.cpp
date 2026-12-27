// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "extras/firmware/src/Animations.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include <set>
#include <tuple>
#include <utility>

#include "extras/firmware/src/Settings.h"
#include "ledcube/Frame.h"
#include "test/support/fixtures/unit/firmware/FirmwareFixture.h"

namespace firmware {
namespace {

/*!
 * Test that the time of a step of each effect, as the firmware starts, is the
 * effect's own: the table of the settings names them in the order of the
 * animations.
 */
TEST_F(FirmwareTest, StartsEachEffectAtItsOwnTime) {
  EXPECT_TRUE(StartAtTheirOwnTimes(std::make_index_sequence<kEffects>{}));
}

/*!
 * Test that the show plays the eight effects from the fireworks, 66, to the
 * radar, 73, and after them each of the five texts and both clocks, 74 to 80.
 */
TEST_F(FirmwareTest, PlaysTheLastEffectsTheTextsAndTheClocksInTheShow) {
  std::set<uint8_t> const shown{NumbersOfTheShow()};

  EXPECT_EQ(CountWithin(shown, 66u, 73u), 8u);
  EXPECT_EQ(CountWithin(shown, 74u, 80u), 7u);
}

/*!
 * Test that the show plays no animation twice and none beyond the last, so
 * that no entry was left with the number another animation had before.
 */
TEST_F(FirmwareTest, PlaysEachAnimationOfTheShowOnce) {
  std::set<uint8_t> const shown{NumbersOfTheShow()};

  EXPECT_EQ(shown.size(), 64u);
  EXPECT_EQ(CountWithin(shown, 0u, 80u), 64u);
}

/*!
 * Test that an effect starts at the time of a step the settings hold for it.
 */
TEST_F(FirmwareTest, StartsAnEffectAtTheTimeOfTheSettings) {
  TheSettings().effect_speeds[3] = 15u;

  std::tuple_element_t<3, AnimationTuple> const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 15u);
}

/*!
 * Test that a text starts at the time of a step the settings hold for its
 * kind.
 */
TEST_F(FirmwareTest, StartsATextAtTheTimeOfItsKind) {
  TheSettings().text_speeds[1] = 33u;

  Flying const text;

  EXPECT_EQ(text.GetMillisecondsPerStep(), 33u);
}

/*!
 * Test that a text runs on as it started, though the text of the settings
 * changes meanwhile: its first column is lit, of "L", not dark, of " ".
 */
TEST_F(FirmwareTest, RunsTheTextItStartedWith) {
  TheSettings().text[0] = 'L';
  TheSettings().text_length = 1u;
  Scrolling text;
  TheSettings().text[0] = ' ';

  for (uint8_t step{0u}; step < 8u; step++) {
    text.Step();
  }
  ledcube::Frame frame{};
  text.Draw(frame);

  EXPECT_TRUE(IsLit(frame));
}

}  // namespace
}  // namespace firmware
