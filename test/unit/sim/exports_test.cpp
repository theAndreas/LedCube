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

/*!
 * Test that a look right after SimulatorBegin(), before any time has
 * passed, sees a dark cube.
 */
TEST_F(ExportsTest, ShowsADarkCubeOnceBegun) {
  SimulatorBegin();

  Rows const rows{Looked()};

  EXPECT_EQ(rows, Rows{});
}

/*!
 * Test that a look after a second of the show sees a voxel it has lit by
 * then.
 */
TEST_F(ExportsTest, ShowsTheShowAsItAdvances) {
  SimulatorBegin();

  SimulatorAdvance(1000);
  Rows const rows{Looked()};

  EXPECT_NE(rows, Rows{});
}

/*!
 * Test that of 25 ms the show runs the two whole refreshes, 20 ms, and
 * gives that time.
 */
TEST_F(ExportsTest, GivesTheTimeTheShowRan) {
  SimulatorBegin();

  SimulatorAdvance(25);

  EXPECT_EQ(SimulatorNow(), 20u);
}

/*!
 * Test that a second SimulatorBegin() after 500 ms sets the time back to 0
 * and the cube dark.
 */
TEST_F(ExportsTest, StartsTheShowOverOnBegin) {
  SimulatorBegin();
  SimulatorAdvance(500);

  SimulatorBegin();
  Rows const rows{Looked()};

  EXPECT_EQ(SimulatorNow(), 0u);
  EXPECT_EQ(rows, Rows{});
}

/*!
 * Test that after a seed of 7 the effects draw its first number.
 */
TEST_F(ExportsTest, SeedsTheChanceOfTheEffects) {
  SimulatorSeed(7u);

  uint32_t const drawn{internal::EffectRandom()()};

  EXPECT_EQ(drawn, kFirstOfSeed7);
}

/*!
 * Test that a seed given before SimulatorBegin(), as the browser gives it,
 * is not replaced by the begin.
 */
TEST_F(ExportsTest, KeepsTheSeedOverBegin) {
  SimulatorSeed(7u);

  SimulatorBegin();
  uint32_t const drawn{internal::EffectRandom()()};

  EXPECT_EQ(drawn, kFirstOfSeed7);
}

}  // namespace
}  // namespace ledcube::sim
