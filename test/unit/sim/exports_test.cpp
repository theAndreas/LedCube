// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "sim/exports.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/effect/random.h"
#include "sim/rows.h"
#include "test/support/fixtures/unit/sim/exports_fixture.h"

namespace ledcube::sim {
namespace {

// Tests a look right after SimulatorBegin(), before any time has passed.
TEST_F(ExportsTest, ShowsADarkCubeOnceBegun) {
  SimulatorBegin();

  Rows const rows{Looked()};

  EXPECT_EQ(rows, Rows{});
}

// Tests a look after a second of the show, which has lit a voxel by then.
TEST_F(ExportsTest, ShowsTheShowAsItAdvances) {
  SimulatorBegin();

  SimulatorAdvance(1000);
  Rows const rows{Looked()};

  EXPECT_NE(rows, Rows{});
}

// Tests 25 ms, of which the show runs the two whole refreshes, 20 ms.
TEST_F(ExportsTest, GivesTheTimeTheShowRan) {
  SimulatorBegin();

  SimulatorAdvance(25);

  EXPECT_EQ(SimulatorNow(), 20u);
}

// Tests a second SimulatorBegin() after 500 ms, which sets the time back to
// 0 and the cube dark.
TEST_F(ExportsTest, StartsTheShowOverOnBegin) {
  SimulatorBegin();
  SimulatorAdvance(500);

  SimulatorBegin();
  Rows const rows{Looked()};

  EXPECT_EQ(SimulatorNow(), 0u);
  EXPECT_EQ(rows, Rows{});
}

// Tests a seed of 7, whose first number the effects then draw.
TEST_F(ExportsTest, SeedsTheChanceOfTheEffects) {
  SimulatorSeed(7u);

  uint32_t const drawn{internal::EffectRandom()()};

  EXPECT_EQ(drawn, kFirstOfSeed7);
}

// Tests a seed given before SimulatorBegin(), as the browser gives it, which
// the begin does not replace.
TEST_F(ExportsTest, KeepsTheSeedOverBegin) {
  SimulatorSeed(7u);

  SimulatorBegin();
  uint32_t const drawn{internal::EffectRandom()()};

  EXPECT_EQ(drawn, kFirstOfSeed7);
}

}  // namespace
}  // namespace ledcube::sim
