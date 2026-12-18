// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/picture/level.h"

#include <Utl.h>
#include <avr/pgmspace.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/flash_span.h>

namespace ledcube {
namespace internal {
namespace {

/*
 * The 16 levels of kMaxBrightness, their share of the time times 15 rounded to
 * a code, those that come out alike taken once (roadmap.md D-12): 0, 0.1, 0.2
 * and 0.4 are 0, 0.7 and 1.2 are 1, 1.7 and 2.4 are 2, and 3.2, 4.2, 5.4, 6.8,
 * 8.5, 10.4, 12.6 and 15 the rest.
 */
constexpr utl::array<uint8_t, kMaxLevel + 1u> kCodes PROGMEM{
    {0u, 1u, 2u, 3u, 4u, 5u, 7u, 9u, 10u, 13u, 15u}};

}  // namespace

uint8_t ToCode(uint8_t level) {
  return utl::flash_span<uint8_t>{kCodes}[level];
}

uint8_t ToLevel(uint8_t code) {
  uint_fast8_t level{0u};
  // The codes rise with the level, so the first that reaches `code` is it.
  while ((level < kMaxLevel) && (ToCode(static_cast<uint8_t>(level)) < code)) {
    level++;
  }
  return static_cast<uint8_t>(level);
}

}  // namespace internal
}  // namespace ledcube
