// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Drops.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "test/support/fixtures/unit/ledcube/effect/DropsFixture.h"

namespace ledcube::internal {
namespace {

// Tests drops not yet stepped, which have no column before the first step.
TEST_F(DropsTest, VisitsNoDropBeforeTheFirstStep) {
  Drops const drops;

  EXPECT_EQ(CountedIn(drops), 0u);
}

// Tests seed 1 three steps in: two of the twelve drops have come in, the other
// ten wait above the cube.
TEST_F(DropsTest, VisitsOnlyTheDropsInTheCube) {
  Drops drops;
  StepBy(drops, 3u);

  EXPECT_EQ(CountedIn(drops), 2u);
}

// Tests seed 1 three steps in: the first drop at (1, 7, 5), the second just
// come in at (0, 3, 7).
TEST_F(DropsTest, VisitsEachAtItsColumnAndHeight) {
  Drops drops;
  StepBy(drops, 3u);

  Frame const frame{DrawnFrom(drops)};

  EXPECT_EQ(frame.GetVoxelFast(1, 7, 5), 1u);
  EXPECT_EQ(frame.GetVoxelFast(0, 3, 7), 1u);
}

// Tests seed 1 a step later: both drops a layer lower.
TEST_F(DropsTest, LetsEachFallALayerAStep) {
  Drops drops;
  StepBy(drops, 4u);

  Frame const frame{DrawnFrom(drops)};

  EXPECT_EQ(frame.GetVoxelFast(1, 7, 4), 1u);
  EXPECT_EQ(frame.GetVoxelFast(0, 3, 6), 1u);
}

}  // namespace
}  // namespace ledcube::internal
