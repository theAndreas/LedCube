// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/ButterflyTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_BUTTERFLYFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_BUTTERFLYFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include <array>

#include "ledcube/Frame.h"
#include "ledcube/effect/Butterfly.h"
#include "ledcube/effect/random.h"
#include "test/support/frames.h"

namespace ledcube {

// Each test seeds the effects with 1, so that it knows their chance.
class ButterflyTest : public ::testing::Test {
 protected:
  void SetUp() override { SeedEffects(1u); }
};

// The voxels lit of the two of a body with its tail at `tail`.
inline uint8_t CountButterflyAt(Frame const& frame, Voxel tail) {
  return static_cast<uint8_t>(
      frame.GetVoxel(tail.x, tail.y, tail.z) +
      frame.GetVoxel(tail.x, static_cast<uint8_t>(tail.y + 1u), tail.z));
}

// The visits of a butterfly to each flower, those to the one it came from, and
// the most voxels lit at a step.
struct ButterflyVisits {
  std::array<uint16_t, internal::kFlowers> of_flower;
  uint16_t twice;
  uint16_t most_lit;
};

/*
 * What `effect`, new, does over `steps` steps. It has settled on a flower where
 * its body is over it for 20 steps in a row, as it flies past in fewer.
 */
inline ButterflyVisits VisitsOf(Butterfly& effect, uint16_t steps) {
  constexpr uint8_t kSettled{20u};
  ButterflyVisits visits{};
  std::array<uint8_t, internal::kFlowers> over{};
  uint8_t last{internal::kFlowers};
  for (uint16_t i{0u}; i < steps; i++) {
    effect.Step();
    Frame frame;
    effect.Draw(frame);
    uint16_t const lit{CountLit(frame)};
    visits.most_lit = (lit > visits.most_lit) ? lit : visits.most_lit;
    for (uint8_t flower{0u}; flower < internal::kFlowers; flower++) {
      bool const is_over{CountButterflyAt(frame, internal::SeatOn(flower)) ==
                         2u};
      over[flower] =
          is_over ? static_cast<uint8_t>(over[flower] + 1u) : uint8_t{0u};
      if (over[flower] == kSettled) {
        visits.of_flower[flower]++;
        visits.twice =
            static_cast<uint16_t>(visits.twice + ((last == flower) ? 1u : 0u));
        last = flower;
      }
    }
  }
  return visits;
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_BUTTERFLYFIXTURE_H_
