// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Snake.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "ledcube/effect/way.h"
#include "test/support/fixtures/unit/ledcube/effect/SnakeFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that a voxel beyond the cube is not free, neither above 7 nor below 0,
 * where a coordinate wraps around.
 */
TEST(SnakeWayTest, IsNotFreeBeyondTheCube) {
  Voxel const above{internal::NextOn(0u, Voxel{7u, 3u, 3u})};
  Voxel const below{internal::NextOn(5u, Voxel{7u, 3u, 0u})};

  EXPECT_FALSE(internal::IsFree(kStraight, above));
  EXPECT_FALSE(internal::IsFree(kStraight, below));
}

/*!
 * Test that a voxel the snake lies on is not free, and one beside it along
 * each axis is.
 */
TEST(SnakeWayTest, IsNotFreeOnTheSnake) {
  EXPECT_FALSE(internal::IsFree(kStraight, Voxel{6u, 3u, 3u}));
  EXPECT_FALSE(internal::IsFree(kStraight, Voxel{1u, 3u, 3u}));
  EXPECT_TRUE(internal::IsFree(kStraight, Voxel{6u, 4u, 3u}));
  EXPECT_TRUE(internal::IsFree(kStraight, Voxel{6u, 3u, 4u}));
}

/*!
 * Test that the voxel of the tail is free, as the tail moves away while the
 * head comes: a snake in a ring follows its tail, on way 2, up along y.
 */
TEST(SnakeWayTest, IsFreeWhereTheTailMovesAway) {
  EXPECT_TRUE(internal::IsFree(kRing, Voxel{2u, 3u, 2u}));
  EXPECT_EQ(internal::FreeWayFrom(2u, kRing), 2u);
}

/*!
 * Test that a snake with a wall ahead and its body behind takes the first free
 * way after the one it asked for, and one that asks for the last, way 5, takes
 * that.
 */
TEST(SnakeWayTest, TakesTheFirstFreeWay) {
  EXPECT_EQ(internal::FreeWayFrom(0u, kStraight), 2u);
  EXPECT_EQ(internal::FreeWayFrom(1u, kStraight), 2u);
  EXPECT_EQ(internal::FreeWayFrom(5u, kStraight), 5u);
}

/*!
 * Test that the ways tried go on with the first after the last: in the corner
 * at 0, 0, 0 the way down along z, 5, leads out, and way 0, up along x, is the
 * next that is free.
 */
TEST(SnakeWayTest, TriesTheFirstWayAfterTheLast) {
  internal::SnakeBody const in_the_corner{};

  EXPECT_EQ(internal::FreeWayFrom(5u, in_the_corner), 0u);
}

/*!
 * Test that a snake curled up around its head finds no way: it gets back the
 * one it asked for, which is not free.
 */
TEST(SnakeWayTest, FindsNoWayWhereItIsCurledUp) {
  uint8_t const way{internal::FreeWayFrom(3u, kCurledUp)};

  EXPECT_EQ(way, 3u);
  EXPECT_FALSE(
      internal::IsFree(kCurledUp, internal::NextOn(way, kCurledUp[0u])));
}

/*!
 * Test that a snake moves its head on and draws its tail after it, each voxel
 * between to where the one before it was.
 */
TEST(SnakeWayTest, MovesOnWithItsTailBehind) {
  internal::SnakeBody const moved{internal::MovedOn(2u, kStraight)};

  EXPECT_EQ(moved[0].x, 7u);
  EXPECT_EQ(moved[0].y, 4u);
  EXPECT_EQ(moved[1].x, 7u);
  EXPECT_EQ(moved[1].y, 3u);
  EXPECT_EQ(moved[7].x, 1u);
}

/*!
 * Test that a snake curled up around its head draws in until a way is free.
 *
 * - After a step its head is where it was, and still no way is free.
 * - After two, its tail lies on the voxel above the head, which it leaves with
 *   the next step, so that way 4, up along z, leads out.
 */
TEST(SnakeWayTest, DrawsInUntilAWayIsFree) {
  internal::SnakeBody const once{internal::MovedOn(3u, kCurledUp)};
  internal::SnakeBody const twice{internal::MovedOn(3u, once)};
  internal::SnakeBody const out{internal::MovedOn(4u, twice)};

  EXPECT_EQ(once[0].z, 0u);
  EXPECT_FALSE(internal::IsFree(once, Voxel{0u, 0u, 1u}));
  EXPECT_EQ(twice[0].z, 0u);
  EXPECT_EQ(internal::FreeWayFrom(3u, twice), 4u);
  EXPECT_EQ(out[0].z, 1u);
}

/*!
 * Test that the head goes where it is told, the body behind it, and that the
 * snake draws in where it is told to stay.
 */
TEST(SnakeWayTest, MovesItsHeadToAVoxel) {
  internal::SnakeBody const moved{
      internal::MovedTo(Voxel{7u, 3u, 4u}, kStraight)};
  internal::SnakeBody const stayed{internal::MovedTo(kStraight[0u], kStraight)};

  EXPECT_EQ(moved[0].z, 4u);
  EXPECT_EQ(moved[1].x, 7u);
  EXPECT_EQ(moved[7].x, 1u);
  EXPECT_EQ(stayed[0].x, 7u);
  EXPECT_EQ(stayed[1].x, 7u);
}

/*!
 * Test that each voxel of a snake is lit, beside those the frame held.
 */
TEST(SnakeWayTest, DrawsItsVoxels) {
  Frame frame;
  frame.SetVoxel(0u, 0u, 0u);

  internal::DrawSnake(frame, kStraight);

  EXPECT_EQ(frame.GetVoxelsX(3u, 3u), 0xFFu);
  EXPECT_EQ(CountLit(frame), 9u);
}

/*!
 * Test that Snake has the members a Player calls, of the types Animation.h
 * names, as the compiler checks.
 */
TEST_F(SnakeTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Snake>::value,
                "Snake is an animation a Player can play");
}

/*!
 * Test that it darkens what it finds, and starts with all of it in the corner
 * at 0, 0, 0.
 */
TEST_F(SnakeTest, StartsInTheCorner) {
  Snake const effect;
  Frame frame;
  frame.SetVoxels();

  effect.Draw(frame);

  EXPECT_EQ(frame.GetVoxel(0u, 0u, 0u), 1u);
  EXPECT_EQ(CountLit(frame), 1u);
}

/*!
 * Test that it comes out of the corner a voxel a step, until all eight are
 * seen after 7 steps.
 */
TEST_F(SnakeTest, ComesOutOfTheCorner) {
  Snake effect;
  Frame first;
  Frame whole;

  effect.Step();
  effect.Draw(first);
  StepBy(effect, 6u);
  effect.Draw(whole);

  EXPECT_EQ(CountLit(first), 2u);
  EXPECT_EQ(CountLit(whole), 8u);
}

/*!
 * Test that over 20000 steps it never shows more than eight voxels, of which a
 * step changes the head's and the tail's alone, and comes to each voxel of the
 * cube.
 */
TEST_F(SnakeTest, WandersThroughTheWholeCube) {
  Snake effect;

  Seen const seen{Watched(effect, 20000u)};

  EXPECT_EQ(seen.most_lit, 8u);
  EXPECT_EQ(seen.most_changed, 2u);
  EXPECT_EQ(CountLit(seen.everywhere), 512u);
}

/*!
 * Test that it, which runs on and on, is never done: its end is the Playlist's
 * seconds.
 */
TEST_F(SnakeTest, IsNeverDone) {
  static_assert(!Snake::IsDone(), "it runs on");
  EXPECT_FALSE(Snake::IsDone());
}

/*!
 * Test that a step takes 80 ms where it is made with no time of its own.
 */
TEST_F(SnakeTest, StepsEach80Milliseconds) {
  Snake const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 80u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(SnakeTest, StepsEachTimeItIsMadeWith) {
  Snake const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
