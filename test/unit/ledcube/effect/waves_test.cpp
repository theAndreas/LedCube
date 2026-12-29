// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/waves.h"

#include <gtest/gtest.h>

#include "ledcube/Frame.h"
#include "test/support/frames.h"

namespace ledcube::internal {
namespace {

/*!
 * Test that it lights 3 voxels of each 4 along both sides of its layer, and
 * keeps what the frame held.
 */
TEST(WavesTest, LightsBothSidesOfTheLayer) {
  Frame frame;
  frame.SetVoxel(3u, 3u, 7u);

  DrawWaves(frame, Waves{7u, 0u});

  EXPECT_EQ(frame.GetVoxelsX(0u, 7u), 0xEEu);
  EXPECT_EQ(frame.GetVoxelsX(7u, 7u), 0xEEu);
  EXPECT_EQ(CountLit(frame), 13u);
}

/*!
 * Test that they drift toward x 0, and look as at the start after 4 voxels,
 * also where the drift is the largest that its byte holds.
 */
TEST(WavesTest, DriftTowardTheStartOfTheRow) {
  Frame drifted;
  Frame round;
  Frame farthest;

  DrawWaves(drifted, Waves{0u, 1u});
  DrawWaves(round, Waves{0u, 4u});
  DrawWaves(farthest, Waves{0u, 255u});

  EXPECT_EQ(drifted.GetVoxelsX(0u, 0u), 0x77u);
  EXPECT_EQ(round.GetVoxelsX(0u, 0u), 0xEEu);
  EXPECT_EQ(farthest.GetVoxelsX(0u, 0u), 0xDDu);
}

}  // namespace
}  // namespace ledcube::internal
