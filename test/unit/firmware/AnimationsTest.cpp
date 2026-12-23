// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "extras/firmware/src/Animations.h"

#include <gtest/gtest.h>
#include <stddef.h>
#include <stdint.h>

#include <tuple>
#include <utility>

#include "extras/firmware/src/Settings.h"
#include "ledcube/Frame.h"
#include "test/support/fixtures/unit/firmware/FirmwareFixture.h"

namespace firmware {
namespace {

using AnimationTuple = WithAnimations<std::tuple>;

// Whether the effect of each number in `Numbers` starts at the time the
// settings as the firmware starts give it, its own.
template <size_t... Numbers>
bool StartAtTheirOwnTimes(std::index_sequence<Numbers...> /*numbers*/) {
  return (... && (typename std::tuple_element_t<Numbers, AnimationTuple>::Base{}
                      .GetMillisecondsPerStep() ==
                  DefaultSettings().effect_speeds[Numbers]));
}

// Whether any voxel of `frame` is lit.
bool IsLit(ledcube::Frame const& frame) {
  bool lit{false};
  for (uint8_t z{0u}; z < 8u; z++) {
    for (uint8_t y{0u}; y < 8u; y++) {
      lit = lit || (frame.GetVoxelsX(y, z) != 0u);
    }
  }
  return lit;
}

/*!
 * Test that the time of a step of each effect, as the firmware starts, is the
 * effect's own: the table of the settings names them in the order of the
 * animations.
 */
TEST_F(FirmwareTest, StartsEachEffectAtItsOwnTime) {
  EXPECT_TRUE(StartAtTheirOwnTimes(std::make_index_sequence<kEffects>{}));
}

/*!
 * Test that an effect starts at the time of a step the settings hold for it.
 */
TEST_F(FirmwareTest, StartsAnEffectAtTheTimeOfTheSettings) {
  settings.effect_speeds[3] = 15u;

  std::tuple_element_t<3, AnimationTuple> const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 15u);
}

/*!
 * Test that a text starts at the time of a step the settings hold for its
 * kind.
 */
TEST_F(FirmwareTest, StartsATextAtTheTimeOfItsKind) {
  settings.text_speeds[1] = 33u;

  Flying const text;

  EXPECT_EQ(text.GetMillisecondsPerStep(), 33u);
}

/*!
 * Test that a text runs on as it started, though the text of the settings
 * changes meanwhile: its first column is lit, of "L", not dark, of " ".
 */
TEST_F(FirmwareTest, RunsTheTextItStartedWith) {
  settings.text[0] = 'L';
  settings.text_length = 1u;
  Scrolling text;
  settings.text[0] = ' ';

  for (uint8_t step{0u}; step < 8u; step++) {
    text.Step();
  }
  ledcube::Frame frame{};
  text.Draw(frame);

  EXPECT_TRUE(IsLit(frame));
}

}  // namespace
}  // namespace firmware
