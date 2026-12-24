// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief What BamTimer and OeBamTimer share: the cycles their interrupts take,
 *        the time a layer is lit, and the step of a slice lit from one
 *        interrupt to the next.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_PLATFORM_AVR_BAM_H_
#define LEDCUBE_SRC_LEDCUBE_PLATFORM_AVR_BAM_H_

// Nothing on a board without an AVR; the tests on the host define no ARDUINO.
#if defined(__AVR__) || !defined(ARDUINO)

#include <Utl.h>
#include <stdint.h>
#include <utl/bit.h>

// For LEDCUBE_USE_SPI.
#include "ledcube/config.h"  // IWYU pragma: keep
#include "ledcube/picture/Picture.h"
#include "ledcube/picture/level.h"
#include "ledcube/platform/avr/layer_clock.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The cycles of the CPU the interrupts of BAM take at most, without their entry
 * and return. Measured in simavr, with a margin: 1455, 1435, 585 and 1800
 * bit-banged, each with the compare match B that AtmegaTimer sets for the next
 * slice; by the SPI estimated from simavr less its time of a byte (roadmap.md
 * D-2), some 340, 365 and 220. examples/SelfCheck checks them on the board. Of
 * LedCube::Update(), up to the end of the shift of the first plane.
 */
constexpr uint16_t kBamUpdateCycles{LEDCUBE_USE_SPI ? 400u : 1500u};
// Of a LedCube::Light() that shows a plane and shifts the next.
constexpr uint16_t kBamPlaneCycles{LEDCUBE_USE_SPI ? 400u : 1500u};
// Of the LedCube::Light() that shows the last plane and shifts the zeros.
constexpr uint16_t kBamZerosCycles{LEDCUBE_USE_SPI ? 250u : 650u};
// Of the copy of a picture.
constexpr uint16_t kBamCopyCycles{1900u};

/*
 * Besides each interrupt's own cycles: its entry and return, some 90 cycles in
 * AtmegaTimer's interrupt, counted from its code, and those by which the core's
 * interrupt of Timer0, for millis(), may hold it back (roadmap.md D-8).
 */
constexpr uint32_t kHeldBackCycles{100u + 80u};

// The count at which the slices start at the earliest: Update() has shifted
// in the first plane by then.
constexpr uint32_t kBamEarliestCount{kBamUpdateCycles + kHeldBackCycles};
static_assert(kBamEarliestCount < kCountsPerLayer,
              "bam.h: Update() takes the whole of a layer");
// The counts of a layer that its slices can light, at the full level.
constexpr uint32_t kBamLitWindow{kCountsPerLayer - kBamEarliestCount};

// The plane of the longest slice.
constexpr uint8_t kTopPlane{kBitPlanes - 1u};
// A layer's lit time in slices of plane 0: 8, 4, 2 and 1 of them.
constexpr uint8_t kSliceUnits{utl::Bit<uint8_t>::ToMask(kBitPlanes) - 1u};

// A plane lit from one interrupt to the next, and the slice of plane 0 in
// counts.
struct LongSlice {
  uint8_t plane;
  uint16_t slice_unit;
};

/*
 * Shows the plane shifted in, `slice.plane`, up to the end of its slice, which
 * Clock's interrupt of compare match B ends, and shifts in the next lower plane
 * of the layer `layer` of `picture`; returns that plane, the one that then
 * waits.
 */
template <typename Clock, typename Chain>
uint8_t ShowLongSlice(Picture const& picture, uint8_t layer, LongSlice slice) {
  Chain::Latch();
  // From the match, not from now, so that a late interrupt shortens no slice
  // after it.
  Clock::LightLate(static_cast<uint16_t>(
      Clock::LastLightPoint() +
      utl::Bit<uint16_t>::ShiftUp(slice.slice_unit, slice.plane)));
  uint8_t const next{static_cast<uint8_t>(slice.plane - 1u)};
  Chain::ShiftLayer(picture.GetBitPlane(next), layer);
  return next;
}

}  // namespace internal
/*! \endcond */

}  // namespace ledcube

#endif  // defined(__AVR__) || !defined(ARDUINO)

#endif  // LEDCUBE_SRC_LEDCUBE_PLATFORM_AVR_BAM_H_
