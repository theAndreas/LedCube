// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "extras/firmware/src/StoredSettings.h"

#include <gtest/gtest.h>
#include <stdint.h>

namespace firmware {
namespace {

/*!
 * Test that the checksum is the CRC of CCITT as avr-libc makes it, so that a
 * block an earlier firmware wrote is still read: of a block with a speed, a
 * text and a brightness it is 0x789E, reckoned apart from this code.
 */
TEST(StoredSettingsTest, ChecksABlockByTheCrcOfAvrLibc) {
  StoredSettings stored{};
  stored.effect_speeds[0] = 30u;
  uint8_t length{0u};
  for (char const character : {'L', 'e', 'd', 'C', 'u', 'b', 'e'}) {
    stored.text[length] = character;
    length++;
  }
  stored.text_length = length;
  stored.brightness = 100u;

  EXPECT_EQ(ChecksumOf(stored), 0x789Eu);
}

}  // namespace
}  // namespace firmware
