// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Metaballs.h"

#include <gtest/gtest.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "ledcube/graphics/point.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

// Two centers 4.5 voxels apart on a line along x through the middle, and three
// in corners, beyond the range of the voxels between the two.
constexpr internal::Point kLeft{{5u, 14u, 14u}};
constexpr internal::Point kRight{{23u, 14u, 14u}};
constexpr internal::Point kBottomCorner{{28u, 0u, 0u}};
constexpr internal::Point kTopCorner{{0u, 28u, 28u}};
constexpr internal::Point kFarCorner{{28u, 28u, 28u}};

/*!
 * Test that Metaballs has the members a Player calls, of the types Animation.h
 * names, as the compiler checks.
 */
TEST(MetaballsTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Metaballs>::kValue,
                "Metaballs is an animation a Player can play");
}

/*!
 * Test that a ball whose neighbors are out of its reach lights the voxels
 * about its center, and none from 1.75 voxels off on along x to the right.
 */
TEST(MetaballsDrawTest, DrawsABallAlone) {
  Frame frame;

  internal::DrawMetaballs(frame, {{kLeft, kBottomCorner, kFarCorner}});

  EXPECT_EQ(frame.GetVoxelsX(3u, 3u), 0x07u);
  EXPECT_EQ(frame.GetVoxelsX(4u, 4u), 0x07u);
}

/*!
 * Test that two balls join by a neck: the voxels in the middle between them,
 * which neither lights alone, are lit by the fields of both.
 */
TEST(MetaballsDrawTest, JoinsTwoBallsByANeck) {
  Frame left;
  Frame right;
  Frame both;

  internal::DrawMetaballs(left, {{kLeft, kBottomCorner, kFarCorner}});
  internal::DrawMetaballs(right, {{kRight, kTopCorner, kTopCorner}});
  internal::DrawMetaballs(both, {{kLeft, kRight, kTopCorner}});

  EXPECT_EQ(left.GetVoxelsX(3u, 3u), 0x07u);
  EXPECT_EQ(right.GetVoxelsX(3u, 3u), 0xE0u);
  EXPECT_EQ(both.GetVoxelsX(3u, 3u), 0xFFu);
}

/*!
 * Test that it starts with its balls apart, the first of them high up at x 3
 * and 4, and darkens what the frame held; the voxels were computed apart from
 * the library.
 */
TEST(MetaballsTest, StartsWithItsBallsApart) {
  Metaballs const effect;
  Frame frame;
  frame.SetVoxels();

  effect.Draw(frame);

  EXPECT_EQ(CountLit(frame), 60u);
  EXPECT_EQ(frame.GetVoxelsX(3u, 6u), 0x00u);
  EXPECT_EQ(frame.GetVoxelsX(4u, 6u), 0x18u);
  EXPECT_EQ(frame.GetVoxelsX(5u, 6u), 0x3Cu);
}

/*!
 * Test that the balls lie as computed apart from the library on their way: in
 * one body after 112 steps, and on one another after 176.
 */
TEST(MetaballsTest, FlowsIntoOneBody) {
  Metaballs effect;
  Frame joined;
  Frame closest;

  StepBy(effect, 112u);
  effect.Draw(joined);
  StepBy(effect, 64u);
  effect.Draw(closest);

  EXPECT_EQ(CountLit(joined), 80u);
  EXPECT_EQ(CountLit(closest), 52u);
}

/*!
 * Test that a round of 256 steps brings the balls back to where they started.
 */
TEST(MetaballsTest, ComesRoundAfter256Steps) {
  Metaballs effect;
  Frame start;
  Frame halfway;
  Frame round;

  effect.Draw(start);
  StepBy(effect, 128u);
  effect.Draw(halfway);
  StepBy(effect, 128u);
  effect.Draw(round);

  EXPECT_NE(CountDiffering(start, halfway), 0u);
  EXPECT_EQ(CountDiffering(start, round), 0u);
}

/*!
 * Test that it, which runs on and on, is never done: its end is the Playlist's
 * seconds.
 */
TEST(MetaballsTest, IsNeverDone) {
  static_assert(!Metaballs::IsDone(), "it runs on");
  EXPECT_FALSE(Metaballs::IsDone());
}

/*!
 * Test that a step takes 40 ms where it is made with no time of its own.
 */
TEST(MetaballsTest, StepsEach40Milliseconds) {
  Metaballs const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 40u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST(MetaballsTest, StepsEachTimeItIsMadeWith) {
  Metaballs const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
