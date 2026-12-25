// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/FireworksTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_FIREWORKSFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_FIREWORKSFIXTURE_H_

#include <Utl.h>
#include <gtest/gtest.h>
#include <stdint.h>
#include <utl/bit.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/Fireworks.h"
#include "ledcube/effect/random.h"
#include "test/support/frames.h"

namespace ledcube {

// What a rocket that bursts at `burst`, its sparks not turned, shows `step`
// steps after its launch, on a dark frame.
inline Frame RocketAfter(Voxel burst, uint8_t step) {
  Frame frame;
  internal::DrawRocket(frame, internal::Rocket{burst, 0u}, step);
  return frame;
}

// The places rockets burst at, along each axis, the coordinate c as bit c.
struct Bursts {
  uint8_t xs;
  uint8_t ys;
  uint8_t layers;
};

// The bursts of `times` rockets launched anew.
inline Bursts BurstsOf(uint16_t times) {
  Bursts bursts{0u, 0u, 0u};
  for (uint16_t i{0u}; i < times; i++) {
    Voxel const burst{internal::Launched().burst};
    bursts.xs = utl::Bit<uint8_t>::SetBit(bursts.xs, burst.x);
    bursts.ys = utl::Bit<uint8_t>::SetBit(bursts.ys, burst.y);
    bursts.layers = utl::Bit<uint8_t>::SetBit(bursts.layers, burst.z);
  }
  return bursts;
}

// Each test seeds the effects with 1.
class FireworksTest : public ::testing::Test {
 protected:
  void SetUp() override { SeedEffects(1u); }
};

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_FIREWORKSFIXTURE_H_
