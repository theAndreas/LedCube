// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief What the timers that show a Picture by bit angle modulation share on
 *        every controller: the time a layer is lit, and the step of a slice lit
 *        from one interrupt to the next.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_HARDWARE_BAM_H_
#define LEDCUBE_SRC_LEDCUBE_HARDWARE_BAM_H_

#include <Utl.h>
#include <stdint.h>
#include <utl/bit.h>

#include "ledcube/hardware/layer_state.h"
#include "ledcube/picture/Picture.h"
#include "ledcube/picture/level.h"

namespace ledcube {

/*! \cond */
namespace internal {

// The plane of the longest slice.
constexpr uint8_t kTopPlane{kBitPlanes - 1u};
// A layer's lit time in slices of plane 0: 8, 4, 2 and 1 of them.
constexpr uint8_t kSliceUnits{utl::Bit<uint8_t>::ToMask(kBitPlanes) - 1u};

/*
 * The count of `Clock` at which the slices start at the earliest: Update() has
 * shifted in the first plane by then, in the cycles `Cycles` gives it.
 */
template <typename Clock, typename Cycles>
constexpr uint32_t BamEarliestCount() {
  return Clock::ToCounts(Cycles::kUpdate + Cycles::kHeldBack);
}

/*
 * The slice of plane 0, in counts of `Clock`, where the slices light
 * `lit_fraction`, in kFractionsPerLayer, of the time after BamEarliestCount():
 * a fifteenth of it.
 */
template <typename Clock, typename Cycles>
uint16_t ToSliceUnit(uint16_t lit_fraction) {
  uint32_t const window{Clock::CountsPerLayer() -
                        BamEarliestCount<Clock, Cycles>()};
  uint_fast32_t const lit_counts{(lit_fraction * window) / kFractionsPerLayer};
  return static_cast<uint16_t>(lit_counts / kSliceUnits);
}

// A plane lit from one interrupt to the next, and the slice of plane 0 in
// counts.
struct LongSlice {
  uint8_t plane;
  uint16_t slice_unit;
};

/*
 * Shows the plane shifted in, `slice.plane`, up to the end of its slice, which
 * Clock's interrupt of the compare ends, and shifts in the next lower plane of
 * the layer `layer` of `picture`; returns that plane, the one that then waits.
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

#endif  // LEDCUBE_SRC_LEDCUBE_HARDWARE_BAM_H_
