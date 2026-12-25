// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief The cycles that BamTimer and OeBamTimer make their slices for on an
 *        AVR.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_PLATFORM_AVR_AVRBAMCYCLES_H_
#define LEDCUBE_SRC_LEDCUBE_PLATFORM_AVR_AVRBAMCYCLES_H_

// Nothing on a board without an AVR; the tests on the host define no ARDUINO.
#if defined(__AVR__) || !defined(ARDUINO)

#include <stdint.h>

// For LEDCUBE_USE_SPI.
#include "ledcube/config.h"  // IWYU pragma: keep
#include "ledcube/platform/avr/layer_clock.h"

namespace ledcube {
namespace internal {

/*
 * The cycles of the CPU the interrupts of BAM take at most, without their entry
 * and return. Measured in simavr, with a margin: 1455, 1435, 585 and 1800
 * bit-banged, each with the compare match B that AtmegaTimer sets for the next
 * slice; by the SPI estimated from simavr less its time of a byte (roadmap.md
 * D-2), some 340, 365 and 220. examples/SelfCheck checks them on the board.
 */
struct AvrBamCycles {
  // A plane is shifted in fast enough by the SPI and bit-banged.
  static constexpr bool kFitALayer{true};
  // Of LedCube::Update(), up to the end of the shift of the first plane.
  static constexpr uint16_t kUpdate{LEDCUBE_USE_SPI ? 400u : 1500u};
  // Of a LedCube::Light() that shows a plane and shifts the next.
  static constexpr uint16_t kPlane{LEDCUBE_USE_SPI ? 400u : 1500u};
  // Of the LedCube::Light() that shows the last plane and shifts the zeros.
  static constexpr uint16_t kZeros{LEDCUBE_USE_SPI ? 250u : 650u};
  // Of the copy of a picture.
  static constexpr uint16_t kCopy{1900u};
  /*
   * Besides each interrupt's own cycles: its entry and return, some 90 cycles
   * in AtmegaTimer's interrupt, counted from its code, and those by which the
   * core's interrupt of Timer0, for millis(), may hold it back (roadmap.md
   * D-8).
   */
  static constexpr uint32_t kHeldBack{100u + 80u};
};

static_assert((AvrBamCycles::kUpdate + AvrBamCycles::kHeldBack) <
                  kCountsPerLayer,
              "AvrBamCycles.h: Update() takes the whole of a layer");

}  // namespace internal
}  // namespace ledcube

#endif  // defined(__AVR__) || !defined(ARDUINO)

#endif  // LEDCUBE_SRC_LEDCUBE_PLATFORM_AVR_AVRBAMCYCLES_H_
