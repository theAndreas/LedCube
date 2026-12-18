// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief What Atmega328pTimer1Bam and Atmega328pTimer1OeBam share: the cycles
 *        their interrupts take, the time a layer is lit, and the step of a
 *        slice lit from one interrupt to the next.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_HARDWARE_BAM_H_
#define LEDCUBE_SRC_LEDCUBE_HARDWARE_BAM_H_

#include <Utl.h>
#include <avr/io.h>
#include <stdint.h>
#include <utl/bit.h>

// For LEDCUBE_USE_SPI.
#include "ledcube/config.h"  // IWYU pragma: keep
#include "ledcube/hardware/layer_clock.h"
#include "ledcube/math/divide_up.h"
#include "ledcube/picture/Picture.h"
#include "ledcube/picture/level.h"

namespace ledcube {

/*! \cond */
namespace internal {

// The counts of Timer1 that `cycles` take at the least.
constexpr uint32_t ToCounts(uint32_t cycles) {
  return DivideUp(cycles, kPrescaler);
}

/*
 * The cycles of the CPU the interrupts of BAM take at most, without their entry
 * and return. Measured in simavr, with a margin: 1360, 1370, 575 and 1715
 * bit-banged; by the SPI estimated from simavr less its time of a byte
 * (roadmap.md D-2), some 340, 365 and 220. examples/SelfCheck checks them on
 * the board. Of LedCube::Update(), up to the end of the shift of the first
 * plane.
 */
constexpr uint16_t kBamUpdateCycles{LEDCUBE_USE_SPI ? 400u : 1450u};
// Of a LedCube::Light() that shows a plane and shifts the next.
constexpr uint16_t kBamPlaneCycles{LEDCUBE_USE_SPI ? 400u : 1450u};
// Of the LedCube::Light() that shows the last plane and shifts the zeros.
constexpr uint16_t kBamZerosCycles{LEDCUBE_USE_SPI ? 250u : 650u};
// Of the copy of a picture.
constexpr uint16_t kBamCopyCycles{1900u};

/*
 * Besides each interrupt's own cycles: its entry and return, estimated, and
 * those by which the core's interrupt of Timer0, for millis(), may hold it
 * back (roadmap.md D-8).
 */
constexpr uint32_t kHeldBackCycles{100u + 80u};

// The count at which the slices start at the earliest: Update() has shifted
// in the first plane by then.
constexpr uint32_t kBamEarliestCount{
    ToCounts(kBamUpdateCycles + kHeldBackCycles)};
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
 * Shows the plane shifted in, `slice.plane`, up to the end of its slice, and
 * shifts in the next lower plane of the layer `layer` of `picture`; returns
 * that plane, the one that then waits.
 */
template <typename Chain>
uint8_t ShowLongSlice(Picture const& picture, uint8_t layer, LongSlice slice) {
  Chain::Latch();
  // From the match, not from now, so that a late interrupt shortens no slice
  // after it.
  OCR1B = static_cast<uint16_t>(
      OCR1B + utl::Bit<uint16_t>::ShiftUp(slice.slice_unit, slice.plane));
  uint8_t const next{static_cast<uint8_t>(slice.plane - 1u)};
  Chain::ShiftLayer(picture.GetBitPlane(next), layer);
  return next;
}

}  // namespace internal
/*! \endcond */

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_HARDWARE_BAM_H_
