// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef LEDCUBE_SRC_LEDCUBE_TEXT_RING_H_
#define LEDCUBE_SRC_LEDCUBE_TEXT_RING_H_

/*!
 * \file
 * \brief kRing, the track round the cube's four side faces that the circling
 *        texts run along.
 */

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/text/TextOnTrack.h"
#include "ledcube/text/glyph.h"

namespace ledcube {
/*! \cond */
namespace internal {

// The columns at the cube's edge: each side's 8, less the 4 corners that two
// sides share.
constexpr uint8_t kRingLength{(4u * kLedsPerSide) - 4u};

/*
 * The column at `index` of the ring, below kRingLength, in the direction a
 * text reads from outside: from the right of the front, x = 0 and y = 7,
 * across the front to y = 0, the left from x = 1 to 7, the back from y = 1
 * to 7, and the right from x = 6 to 1, beside where it started.
 */
ColumnAt ColumnOnRing(uint8_t index);

constexpr Track kRing{kRingLength, &ColumnOnRing};

}  // namespace internal
/*! \endcond */
}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_TEXT_RING_H_
