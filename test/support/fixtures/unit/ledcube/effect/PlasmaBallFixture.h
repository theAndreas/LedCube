// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/PlasmaBallTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_PLASMABALLFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_PLASMABALLFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/PlasmaBall.h"
#include "ledcube/effect/corner.h"
#include "ledcube/effect/random.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {

class PlasmaBallTest : public ::testing::Test {
 protected:
  // The effect draws from seed 1, whichever test ran before.
  void SetUp() override { SeedEffects(1u); }

  // What it shows `steps` steps after its start from seed 1.
  static Frame SeenFromTheSeed(uint16_t steps) {
    SeedEffects(1u);
    return SeenAfter<PlasmaBall>(steps);
  }

  // Every voxel it lights within 500 steps from seed 1.
  static Frame SeenWithin500Steps() {
    constexpr uint16_t kSteps{500u};
    SeedEffects(1u);
    PlasmaBall effect;
    Frame seen;
    for (uint16_t i{0u}; i < kSteps; i++) {
      effect.Step();
      Frame frame;
      effect.Draw(frame);
      AddLit(seen, frame);
    }
    return seen;
  }
};

// The voxels `frame` lights in the six faces of the cube, one on an edge in
// each of its faces.
inline uint16_t CountOnTheFaces(Frame const& frame) {
  return static_cast<uint16_t>(
      CountLitAtX(frame, 0u) + CountLitAtX(frame, kLastCoordinate) +
      CountLitAtY(frame, 0u) + CountLitAtY(frame, kLastCoordinate) +
      CountLitInLayer(frame, 0u) + CountLitInLayer(frame, kLastCoordinate));
}

// The corners of the cube that `frame` lights.
inline uint8_t CountCornersLit(Frame const& frame) {
  uint8_t lit{0u};
  for (uint8_t i{0u}; i < internal::kCorners; i++) {
    Voxel const corner{internal::CornerVoxel(i)};
    lit = static_cast<uint8_t>(lit +
                               frame.GetVoxel(corner.x, corner.y, corner.z));
  }
  return lit;
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_PLASMABALLFIXTURE_H_
