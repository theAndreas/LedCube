// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Trail.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "test/support/fixtures/unit/ledcube/effect/TrailFixture.h"
#include "test/support/frames.h"

namespace ledcube {
namespace {

/*!
 * Test that a trail no point was added to lights nothing, not the voxel at 0,
 * 0, 0 that its ring holds.
 */
TEST(TrailTest, IsEmptyAtFirst) {
  internal::Trail<3u> const trail;
  Frame frame;

  trail.Draw(frame);

  EXPECT_EQ(CountLit(frame), 0u);
}

/*!
 * Test that it shows each point while there are fewer than it holds, and as
 * many as it holds.
 */
TEST(TrailTest, ShowsEachPointUntilItIsFull) {
  EXPECT_EQ(RowOf(TrailAfter(1u)), 0x01u);
  EXPECT_EQ(RowOf(TrailAfter(3u)), 0x07u);
}

/*!
 * Test that it forgets the oldest point for each one beyond, round its ring
 * more than once.
 */
TEST(TrailTest, ForgetsTheOldestPoint) {
  EXPECT_EQ(RowOf(TrailAfter(4u)), 0x0Eu);
  EXPECT_EQ(RowOf(TrailAfter(8u)), 0xE0u);
}

/*!
 * Test that it leaves lit what the frame shows beside it.
 */
TEST(TrailTest, LeavesTheRestOfTheFrame) {
  internal::Trail<3u> const trail{TrailAfter(2u)};
  Frame frame;
  frame.SetVoxel(7u, 7u, 7u);

  trail.Draw(frame);

  EXPECT_EQ(CountLit(frame), 3u);
  EXPECT_EQ(frame.GetVoxel(7u, 7u, 7u), 1u);
}

}  // namespace
}  // namespace ledcube
