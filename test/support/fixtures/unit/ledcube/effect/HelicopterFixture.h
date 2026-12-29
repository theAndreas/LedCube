// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/HelicopterTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_HELICOPTERFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_HELICOPTERFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/Helicopter.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {

class HelicopterTest : public ::testing::Test {};

// The lowest layer that `frame` lights in the four columns about the axis: that
// of the cabin.
inline uint8_t LayerOfTheCabin(Frame const& frame) {
  uint8_t z{0u};
  while ((z < kLastCoordinate) && (CountLitAboutTheAxis(frame, z) != 4u)) {
    z++;
  }
  return z;
}

// The steps, of the 12 after `first`, on which the rotor is seen to turn: its
// layer, 3 above the lowest of the cabin, lights other voxels than before.
inline uint8_t TurnsOfTheRotor(uint8_t first) {
  Helicopter effect;
  StepBy(effect, first);
  uint8_t turns{0u};
  Frame before;
  effect.Draw(before);
  for (uint8_t step{0u}; step < 12u; step++) {
    effect.Step();
    Frame after;
    effect.Draw(after);
    auto const from{static_cast<uint8_t>(LayerOfTheCabin(before) + 3u)};
    auto const to{static_cast<uint8_t>(LayerOfTheCabin(after) + 3u)};
    bool is_same{true};
    for (uint8_t y{0u}; y < kLedsPerSide; y++) {
      is_same =
          is_same && (before.GetVoxelsX(y, from) == after.GetVoxelsX(y, to));
    }
    turns = static_cast<uint8_t>(turns + (is_same ? 0u : 1u));
    before = after;
  }
  return turns;
}

// What `frame` lights in the layer of the fin, 2 above the lowest of a cabin in
// layer 4, on each side of the cube.
struct Fin {
  uint8_t at_x_0;
  uint8_t at_x_7;
  uint8_t at_y_0;
  uint8_t at_y_7;
};
inline Fin RowsOfTheFin(Frame const& frame) {
  return Fin{frame.GetVoxelsY(0u, 6u), frame.GetVoxelsY(7u, 6u),
             frame.GetVoxelsX(0u, 6u), frame.GetVoxelsX(7u, 6u)};
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_HELICOPTERFIXTURE_H_
