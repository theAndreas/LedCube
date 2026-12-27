// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/multi_unit/sim/ShowTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_MULTI_UNIT_SIM_SHOWFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_MULTI_UNIT_SIM_SHOWFIXTURE_H_

#include <gtest/gtest.h>
#include <stddef.h>
#include <stdint.h>

#include <set>

#include "Arduino.h"
#include "avr/io.h"
#include "ledcube/animation/Playlist.h"
#include "sim/Show.h"
#include "sim/ShowRunner.h"

namespace ledcube::sim {

using CubeSimulation = ShowRunner::CubeSimulation;

// How many animations a playlist has.
template <typename... Animations>
constexpr size_t CountOf(Playlist<Animations...> const* /*playlist*/) {
  return sizeof...(Animations);
}

// How many animations the show has to play.
inline constexpr size_t kAnimations{
    CountOf(static_cast<Show::Animations const*>(nullptr))};

// The numbers of the animations the show plays, each once.
inline std::set<uint8_t> NumbersOfTheShow() {
  std::set<uint8_t> numbers;
  for (PlaylistEntry const& entry : Show::kEntries) {
    numbers.insert(entry.animation);
  }
  return numbers;
}

// Puts the mock's pins and SPI back as they were, after the show played on
// the cube.
class ShowTest : public ::testing::Test {
 protected:
  void TearDown() override {
    mock_pins = MockPins{};
    ResetMockSpi();
  }
};

}  // namespace ledcube::sim

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_MULTI_UNIT_SIM_SHOWFIXTURE_H_
