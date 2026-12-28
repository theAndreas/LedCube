// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/RollerCoasterTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_ROLLERCOASTERFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_ROLLERCOASTERFIXTURE_H_

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/RollerCoaster.h"
#include "ledcube/graphics/point.h"

namespace ledcube {

// The voxels from the place `place` of the track to the next, the first after
// the last, along the axis they lie farthest apart.
inline uint8_t FarthestToTheNext(uint8_t place) {
  auto const next{
      static_cast<uint8_t>((place + 1u) % internal::kCoasterPlaces)};
  internal::Point const from{internal::PointOf(internal::OnTheCoaster(place))};
  internal::Point const to{internal::PointOf(internal::OnTheCoaster(next))};
  uint8_t farthest{0u};
  for (uint8_t axis{0u}; axis < internal::kAxes; axis++) {
    uint8_t const low{(from[axis] < to[axis]) ? from[axis] : to[axis]};
    uint8_t const high{(from[axis] < to[axis]) ? to[axis] : from[axis]};
    auto const apart{static_cast<uint8_t>(high - low)};
    farthest = (apart > farthest) ? apart : farthest;
  }
  return farthest;
}

// A frame with each place of the track lit.
inline Frame WholeTrack() {
  Frame track;
  for (uint8_t place{0u}; place < internal::kCoasterPlaces; place++) {
    Voxel const voxel{internal::OnTheCoaster(place)};
    track.SetVoxel(voxel.x, voxel.y, voxel.z);
  }
  return track;
}

/*
 * The steps `effect`, new, takes until its train has left the foot of the chain
 * and its head is back there: the voxel at 0, 1, 1, on the chain, is dark while
 * the train is elsewhere. Given up after 1000.
 */
inline uint16_t StepsOfALap(RollerCoaster& effect) {
  uint16_t steps{0u};
  uint8_t comes{0u};
  bool was_lit{false};
  uint16_t first{0u};
  while ((comes < 2u) && (steps < 1000u)) {
    effect.Step();
    steps++;
    Frame frame;
    effect.Draw(frame);
    bool const lit{frame.GetVoxel(0u, 1u, 1u) != 0u};
    if (lit && !was_lit) {
      comes++;
      first = (comes == 1u) ? steps : first;
    }
    was_lit = lit;
  }
  return static_cast<uint16_t>(steps - first);
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_ROLLERCOASTERFIXTURE_H_
