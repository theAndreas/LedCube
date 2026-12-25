// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "test/mock/util/crc16.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include <string_view>

namespace {

/*!
 * Test that the mock computes the CRC avr-libc does, by the value a CRC is told
 * by: that of the digits 1 to 9, begun at 0xFFFF, is 0x6F91.
 */
TEST(Crc16Test, GivesTheCheckValueOfAvrLibcsCrc) {
  uint16_t crc{0xFFFFu};

  for (char const digit : std::string_view{"123456789"}) {
    crc = _crc_ccitt_update(crc, static_cast<uint8_t>(digit));
  }

  EXPECT_EQ(crc, 0x6F91u);
}

}  // namespace
