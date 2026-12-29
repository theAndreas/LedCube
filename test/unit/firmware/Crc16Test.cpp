// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "extras/firmware/src/Crc16.h"

#include <gtest/gtest.h>
#include <stdint.h>

namespace firmware {
namespace {

/*!
 * Test that the CRC of the digits 1 to 9 is 0x6F91, its check value, as
 * avr-libc's gives it: so the settings an earlier firmware saved by that are
 * still read.
 */
TEST(Crc16Test, GivesTheCheckValueOfAvrLibc) {
  Crc16 crc;
  for (char const digit : {'1', '2', '3', '4', '5', '6', '7', '8', '9'}) {
    crc.Update(static_cast<uint8_t>(digit));
  }

  EXPECT_EQ(crc.value(), 0x6F91u);
}

}  // namespace
}  // namespace firmware
