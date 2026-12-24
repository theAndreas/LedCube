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

// The levels of kMaxFineBrightness from one of the 16 to the next.
constexpr uint8_t kFineSteps{kMaxFineBrightness / kMaxBrightness};
static_assert((kFineSteps * kMaxBrightness) == kMaxFineBrightness,
              "brightness: the full level of the 256 is that of the 16");

}  // namespace

uint16_t ToLitFraction(uint8_t level) {
  return utl::flash_span<uint16_t>{kLitFractions}[level];
}

uint16_t ToFineLitFraction(uint8_t level) {
  uint_fast8_t const level_below{static_cast<uint_fast8_t>(level / kFineSteps)};
  uint_fast8_t const steps_above{static_cast<uint_fast8_t>(level % kFineSteps)};
  uint16_t const below{ToLitFraction(static_cast<uint8_t>(level_below))};
  if (steps_above == 0u) {
    // The full level among them, which has no level above.
    return below;
  }
  uint16_t const above{ToLitFraction(static_cast<uint8_t>(level_below + 1u))};
  uint_fast32_t const rise{static_cast<uint_fast32_t>(above) - below};
  return static_cast<uint16_t>(below + ((rise * steps_above) / kFineSteps));
}

}  // namespace internal
}  // namespace ledcube
