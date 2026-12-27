// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/AquariumTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_AQUARIUMFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_AQUARIUMFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/Aquarium.h"
#include "ledcube/effect/random.h"
#include "test/support/frames.h"

namespace ledcube {

// Each test seeds the effects with 1, so that it knows their chance.
class AquariumTest : public ::testing::Test {
 protected:
  void SetUp() override { SeedEffects(1u); }
};

// All that an aquarium showed over many steps, and the most voxels at once.
struct AquariumSeen {
  Frame everywhere;
  uint16_t most_lit;
};

inline AquariumSeen WatchedFor(Aquarium& aquarium, uint16_t steps) {
  AquariumSeen seen{};
  for (uint16_t i{0u}; i < steps; i++) {
    aquarium.Step();
    Frame frame;
    aquarium.Draw(frame);
    AddLit(seen.everywhere, frame);
    uint16_t const lit{CountLit(frame)};
    seen.most_lit = (lit > seen.most_lit) ? lit : seen.most_lit;
  }
  return seen;
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_AQUARIUMFIXTURE_H_
