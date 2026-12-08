// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/hardware/brightness.h"

#include <Utl.h>
#include <avr/pgmspace.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/flash_span.h>

namespace ledcube {
namespace internal {
namespace {

/*
 * The relative luminance Y of the lightness L* = 100 * level / 15 of CIE 1931,
 * times 65536 and rounded: Y = L* / 903.3 up to L* = 8, as the curve is a line
 * near black, and ((L* + 16) / 116)^3 above. The full level is 65535, the
 * greatest a uint16_t holds, as nothing darkens a layer there anyway.
 */
constexpr utl::array<uint16_t, kMaxBrightness + 1u> kLitFractions PROGMEM{
    {0u, 484u, 1060u, 1959u, 3261u, 5041u, 7373u, 10333u, 13994u, 18431u,
     23719u, 29933u, 37147u, 45435u, 54874u, 65535u}};

}  // namespace

uint16_t ToLitFraction(uint8_t level) {
  return utl::flash_span<uint16_t>{kLitFractions}[level];
}

}  // namespace internal
}  // namespace ledcube
