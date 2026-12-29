// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/CarouselTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_CAROUSELFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_CAROUSELFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include <string>

#include "ledcube/Frame.h"
#include "test/support/frames.h"

namespace ledcube {

class CarouselTest : public ::testing::Test {};

// The voxels `frame` lights beside the mast in each of the 6 layers below the
// roof, from the bottom, a digit each.
inline std::string LitBesideTheMast(Frame const& frame) {
  std::string lit{};
  for (uint8_t z{0u}; z < 6u; z++) {
    lit += std::to_string(CountLitInLayer(frame, z) -
                          CountLitAboutTheAxis(frame, z));
  }
  return lit;
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_CAROUSELFIXTURE_H_
