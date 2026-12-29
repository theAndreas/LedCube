// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/FrogTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_FROGFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_FROGFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include <string>

#include "ledcube/Frame.h"
#include "ledcube/effect/Frog.h"

namespace ledcube {

class FrogTest : public ::testing::Test {};

// The leaf the frog sits on in `frame`, by the x and y of its lowest corner, as
// "5 0"; "?" where it sits on none. Sitting, it lights 8 voxels of layer 1.
inline std::string SeatedAt(Frame const& frame) {
  std::string leaf{"?"};
  for (uint8_t const x : {uint8_t{0u}, uint8_t{5u}}) {
    for (uint8_t const y : {uint8_t{0u}, uint8_t{5u}}) {
      uint8_t lit{0u};
      for (uint8_t i{0u}; i < 9u; i++) {
        auto const across{static_cast<uint8_t>(x + (i % 3u))};
        auto const along{static_cast<uint8_t>(y + (i / 3u))};
        lit = static_cast<uint8_t>(lit + frame.GetVoxel(across, along, 1u));
      }
      if (lit == 8u) {
        leaf = std::to_string(x) + " " + std::to_string(y);
      }
    }
  }
  return leaf;
}

// How often the fly comes to the side of the cube at x 7 on the frog's round.
inline uint8_t RoundsOfTheFly() {
  Frog effect;
  uint8_t rounds{0u};
  bool was_there{false};
  for (uint8_t step{0u}; step < 128u; step++) {
    Frame frame;
    effect.Draw(frame);
    bool const is_there{(frame.GetVoxelsY(7u, 6u) != 0u) ||
                        (frame.GetVoxelsY(7u, 5u) != 0u)};
    rounds =
        static_cast<uint8_t>(rounds + ((is_there && !was_there) ? 1u : 0u));
    was_there = is_there;
    effect.Step();
  }
  return rounds;
}

// The voxels from the frog's mouth to the place of the fly, "#" for a lit one.
inline std::string PictureOfTheTongue(Frame const& frame) {
  std::string picture;
  for (uint8_t i{0u}; i < 4u; i++) {
    auto const x{static_cast<uint8_t>(3u + i)};
    auto const z{static_cast<uint8_t>(2u + i)};
    picture += (frame.GetVoxel(x, 1u, z) != 0u) ? '#' : '.';
  }
  return picture;
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_FROGFIXTURE_H_
