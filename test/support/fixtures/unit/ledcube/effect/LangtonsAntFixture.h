// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/LangtonsAntTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_LANGTONSANTFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_LANGTONSANTFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/LangtonsAnt.h"
#include "ledcube/effect/random.h"
#include "ledcube/effect/way.h"
#include "ledcube/graphics/point.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {

// The ways, as NextOn() takes them.
constexpr uint8_t kAlongX{0u};
constexpr uint8_t kForward{1u};
constexpr uint8_t kRight{2u};
constexpr uint8_t kLeft{3u};
constexpr uint8_t kUp{4u};
constexpr uint8_t kDown{5u};

// Each test seeds the effects with 1, so that it knows their chance.
class LangtonsAntTest : public ::testing::Test {
 protected:
  void SetUp() override { SeedEffects(1u); }
};

// The voxels lit that lie on no face.
inline uint16_t CountLitInside(Frame const& frame) {
  uint16_t lit{0u};
  for (uint8_t z{1u}; z < kLastCoordinate; z++) {
    for (uint8_t y{1u}; y < kLastCoordinate; y++) {
      for (uint8_t x{1u}; x < kLastCoordinate; x++) {
        lit = static_cast<uint16_t>(lit + frame.GetVoxel(x, y, z));
      }
    }
  }
  return lit;
}

// The coordinates of the one voxel `frame` lights that are 2 to 5.
inline uint8_t CountAwayFromTheEdges(Frame const& frame) {
  uint8_t away{0u};
  for (uint8_t i{2u}; i <= 5u; i++) {
    away =
        static_cast<uint8_t>(away + CountLitAtX(frame, i) +
                             CountLitAtY(frame, i) + CountLitInLayer(frame, i));
  }
  return away;
}

// The first seed whose ant sets out two voxels or more from each edge of its
// face, so that its first steps stay on it.
inline uint32_t SeedOfAnAntAwayFromTheEdges() {
  uint32_t seed{0u};
  uint8_t away{0u};
  while ((away != 2u) && (seed < 1000u)) {
    seed++;
    SeedEffects(seed);
    LangtonsAnt effect;
    effect.Step();
    Frame frame;
    effect.Draw(frame);
    away = CountAwayFromTheEdges(frame);
  }
  return seed;
}

// The voxel that is dark in `before` and lit in `after`, the last of several.
inline Voxel LitAnew(Frame const& before, Frame const& after) {
  Voxel lit{};
  for (uint16_t i{0u}; i < 512u; i++) {
    Voxel const voxel{static_cast<uint8_t>(i % kLedsPerSide),
                      static_cast<uint8_t>((i / kLedsPerSide) % kLedsPerSide),
                      static_cast<uint8_t>(i / 64u)};
    if (after.GetVoxel(voxel.x, voxel.y, voxel.z) >
        before.GetVoxel(voxel.x, voxel.y, voxel.z)) {
      lit = voxel;
    }
  }
  return lit;
}

// The way of a voxel from `from` to the one beside it, `to`; kWays where the
// two do not touch.
inline uint8_t WayBetween(Voxel from, Voxel to) {
  uint8_t way{0u};
  while ((way < internal::kWays) &&
         !internal::IsSame(internal::NextOn(way, from), to)) {
    way++;
  }
  return way;
}

// The way out of the cube from the face `voxel` lies on, away from its edges.
inline uint8_t OutwardFrom(Voxel voxel) {
  uint8_t way{0u};
  while (internal::IsInside(internal::NextOn(way, voxel))) {
    way++;
  }
  return way;
}

// Over the ants of the seeds 1 to `ants`: the most voxels lit off the faces at
// a step, and at the end the fewest lit and the fewest layers lit.
struct AntsSeen {
  uint16_t most_inside;
  uint16_t fewest_lit;
  uint8_t fewest_layers;
};

inline AntsSeen AntsOf(uint32_t ants) {
  AntsSeen seen{0u, 512u, 8u};
  for (uint32_t seed{1u}; seed <= ants; seed++) {
    SeedEffects(seed);
    LangtonsAnt effect;
    Frame frame;
    for (uint16_t step{0u}; step < 1000u; step++) {
      effect.Step();
      effect.Draw(frame);
      uint16_t const inside{CountLitInside(frame)};
      seen.most_inside =
          (inside > seen.most_inside) ? inside : seen.most_inside;
    }
    uint16_t const lit{CountLit(frame)};
    seen.fewest_lit = (lit < seen.fewest_lit) ? lit : seen.fewest_lit;
    uint8_t layers{0u};
    for (uint8_t z{0u}; z < kLedsPerSide; z++) {
      layers = static_cast<uint8_t>(
          layers + ((CountLitInLayer(frame, z) != 0u) ? 1u : 0u));
    }
    seen.fewest_layers =
        (layers < seen.fewest_layers) ? layers : seen.fewest_layers;
  }
  return seen;
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_LANGTONSANTFIXTURE_H_
