// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/TrailTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_TRAILFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_TRAILFIXTURE_H_

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/Trail.h"

namespace ledcube {

// A trail of three points that a point left on its way along x, from 0 on.
inline internal::Trail<3u> TrailAfter(uint8_t points) {
  internal::Trail<3u> trail;
  for (uint8_t x{0u}; x < points; x++) {
    trail.Add(Voxel{x, 2u, 5u});
  }
  return trail;
}

// The row of that way, x as bit x, as `trail` lights it.
inline uint8_t RowOf(internal::Trail<3u> const& trail) {
  Frame frame;
  trail.Draw(frame);
  return frame.GetVoxelsX(2u, 5u);
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_TRAILFIXTURE_H_
