// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/RadarTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_RADARFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_RADARFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/effect/Radar.h"
#include "ledcube/effect/random.h"

namespace ledcube {

// Each test seeds the effects with 1, so that it knows their chance.
class RadarTest : public ::testing::Test {
 protected:
  void SetUp() override { SeedEffects(1u); }
};

// A target the beam hits at an angle of 100.
constexpr internal::RadarTarget kHitAt100{100u, 5u, 2u};

// The targets, of 1000 drawn ahead of the beam at `beam`, that glow before it
// hits them.
inline uint16_t CountGlowingOf1000(uint8_t beam) {
  uint16_t glowing{0u};
  for (uint16_t i{0u}; i < 1000u; i++) {
    bool const glows{internal::IsGlowing(internal::TargetAheadOf(beam), beam)};
    glowing = static_cast<uint16_t>(glowing + (glows ? 1u : 0u));
  }
  return glowing;
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_RADARFIXTURE_H_
