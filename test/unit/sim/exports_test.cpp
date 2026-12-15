// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "sim/exports.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include <algorithm>

#include "Arduino.h"
#include "avr/io.h"
#include "ledcube/effect/random.h"
#include "sim/rows.h"

namespace ledcube::sim {
namespace {

class ExportsTest : public ::testing::Test {
 protected:
  void TearDown() override {
    mock_pins = MockPins{};
    ResetMockSpi();
    SeedEffects(1u);
  }

  // The rows the last SimulatorLook() pointed to.
  static Rows Looked() {
    uint8_t const* const looked{SimulatorLook()};
    Rows rows{};
    std::copy_n(looked, rows.size(), rows.begin());
    return rows;
  }
};

TEST_F(ExportsTest, ShowsADarkCubeOnceBegun) {
  SimulatorBegin();

  Rows const rows{Looked()};

  EXPECT_EQ(rows, Rows{});
}

TEST_F(ExportsTest, ShowsTheShowAsItAdvances) {
  SimulatorBegin();

  SimulatorAdvance(1000);
  Rows const rows{Looked()};

  EXPECT_NE(rows, Rows{});
}

TEST_F(ExportsTest, GivesTheTimeTheShowRan) {
  SimulatorBegin();

  SimulatorAdvance(25);

  EXPECT_EQ(SimulatorNow(), 20u);
}

TEST_F(ExportsTest, StartsTheShowOverOnBegin) {
  SimulatorBegin();
  SimulatorAdvance(500);

  SimulatorBegin();
  Rows const rows{Looked()};

  EXPECT_EQ(SimulatorNow(), 0u);
  EXPECT_EQ(rows, Rows{});
}

// The first number of a Xorshift32 of seed 7, as the effects draw it.
constexpr uint32_t kFirstOfSeed7{4190030125u};

TEST_F(ExportsTest, SeedsTheChanceOfTheEffects) {
  SimulatorSeed(7u);

  uint32_t const drawn{internal::EffectRandom()()};

  EXPECT_EQ(drawn, kFirstOfSeed7);
}

TEST_F(ExportsTest, KeepsTheSeedOverBegin) {
  SimulatorSeed(7u);

  SimulatorBegin();
  uint32_t const drawn{internal::EffectRandom()()};

  EXPECT_EQ(drawn, kFirstOfSeed7);
}

}  // namespace
}  // namespace ledcube::sim
