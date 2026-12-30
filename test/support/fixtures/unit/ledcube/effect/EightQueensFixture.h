// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/EightQueensTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_EIGHTQUEENSFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_EIGHTQUEENSFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include <cstddef>
#include <cstdlib>
#include <string>

#include "ledcube/Frame.h"
#include "ledcube/effect/EightQueens.h"

namespace ledcube {

class EightQueensTest : public ::testing::Test {};

// The x of the queen of each row whose column `frame` lights up to the top,
// from y 0 on, as "04752613".
inline std::string PlacesOfTheQueens(Frame const& frame) {
  std::string places;
  for (uint8_t y{0u}; y < kLedsPerSide; y++) {
    for (uint8_t x{0u}; x < kLedsPerSide; x++) {
      places += (frame.GetVoxel(x, y, 7u) != 0u) ? std::to_string(x) : "";
    }
  }
  return places;
}

// Steps `effect` until it shows the next solution, whose places it returns, or
// "" where it finds none.
inline std::string NextSolution(EightQueens& effect) {
  constexpr uint16_t kMostSteps{3000u};
  bool was_dark{false};
  for (uint16_t step{0u}; step < kMostSteps; step++) {
    Frame frame;
    effect.Draw(frame);
    std::string const places{PlacesOfTheQueens(frame)};
    if (was_dark && !places.empty()) {
      return places;
    }
    was_dark = places.empty();
    effect.Step();
  }
  return "";
}

// Whether `places` names a queen for each row, of which none threatens another.
inline bool IsSolution(std::string const& places) {
  bool is_solution{places.size() == 8u};
  for (std::size_t row{0u}; row < places.size(); row++) {
    for (std::size_t other{0u}; other < row; other++) {
      int const across{std::abs(places[row] - places[other])};
      auto const along{static_cast<int>(row - other)};
      is_solution = is_solution && (across != 0) && (across != along);
    }
  }
  return is_solution;
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_EIGHTQUEENSFIXTURE_H_
