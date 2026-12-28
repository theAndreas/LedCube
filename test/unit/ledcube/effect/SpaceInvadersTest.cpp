// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/SpaceInvaders.h"

#include <Utl.h>
#include <gtest/gtest.h>
#include <stdint.h>
#include <utl/attributes.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "ledcube/graphics/point.h"
#include "test/support/fixtures/unit/ledcube/effect/SpaceInvadersFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that SpaceInvaders has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST_F(SpaceInvadersTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<SpaceInvaders>::value,
                "SpaceInvaders is an animation a Player can play");
}

/*!
 * Test that the invaders alive are those whose bit is set.
 */
TEST_F(SpaceInvadersTest, KnowsWhichInvadersAreAlive) {
  internal::Invaders const invaders{0x82u, 0u, true, 0u};

  EXPECT_FALSE(internal::IsAlive(invaders, 0u));
  EXPECT_TRUE(internal::IsAlive(invaders, 1u));
  EXPECT_TRUE(internal::IsAlive(invaders, 7u));
}

/*!
 * Test that the invaders stand two by two in two layers, three voxels from one
 * to the next, and all move with the offset and the layers sunk.
 */
TEST_F(SpaceInvadersTest, PlacesTheInvaders) {
  internal::Invaders const start{0xFFu, 0u, true, 0u};
  internal::Invaders const later{0xFFu, 2u, true, 1u};

  EXPECT_EQ(internal::PointOf(internal::CornerOf(start, 0u)),
            (internal::Point{{1u, 0u, 5u}}));
  EXPECT_EQ(internal::PointOf(internal::CornerOf(start, 7u)),
            (internal::Point{{4u, 3u, 7u}}));
  EXPECT_EQ(internal::PointOf(internal::CornerOf(later, 7u)),
            (internal::Point{{4u, 5u, 6u}}));
}

/*!
 * Test that an invader covers its 2 x 2 voxels alone, and one that is shot
 * none.
 */
TEST_F(SpaceInvadersTest, FindsTheInvaderAtAVoxel) {
  internal::Invaders const all{0xFFu, 0u, true, 0u};
  internal::Invaders const without_the_first{0xFEu, 0u, true, 0u};

  EXPECT_EQ(internal::InvaderAt(all, Voxel{1u, 0u, 5u}), 0u);
  EXPECT_EQ(internal::InvaderAt(all, Voxel{2u, 1u, 5u}), 0u);
  EXPECT_EQ(internal::InvaderAt(all, Voxel{5u, 4u, 7u}), 7u);
  EXPECT_EQ(internal::InvaderAt(all, Voxel{3u, 0u, 5u}), internal::kInvaders);
  EXPECT_EQ(internal::InvaderAt(all, Voxel{0u, 0u, 5u}), internal::kInvaders);
  EXPECT_EQ(internal::InvaderAt(all, Voxel{1u, 2u, 5u}), internal::kInvaders);
  EXPECT_EQ(internal::InvaderAt(all, Voxel{4u, 2u, 5u}), internal::kInvaders);
  EXPECT_EQ(internal::InvaderAt(all, Voxel{1u, 0u, 6u}), internal::kInvaders);
  EXPECT_EQ(internal::InvaderAt(without_the_first, Voxel{1u, 0u, 5u}),
            internal::kInvaders);
}

/*!
 * Test that the invaders go to the right, sink at the wall and turn, go back to
 * the left and sink again.
 */
TEST_F(SpaceInvadersTest, SinksTheInvadersAtEachWall) {
  internal::Invaders invaders{0xFFu, 2u, true, 0u};

  internal::MoveOn(invaders);
  internal::Invaders const at_the_wall{invaders};
  internal::MoveOn(invaders);
  internal::Invaders const sunk{invaders};
  internal::MoveOn(invaders);
  internal::Invaders const back{invaders};
  internal::MoveOn(invaders);
  internal::MoveOn(invaders);
  internal::MoveOn(invaders);

  EXPECT_EQ(at_the_wall.offset, 3u);
  EXPECT_EQ(at_the_wall.sunk, 0u);
  EXPECT_EQ(sunk.offset, 3u);
  EXPECT_EQ(sunk.sunk, 1u);
  EXPECT_FALSE(sunk.to_the_right);
  EXPECT_EQ(back.offset, 2u);
  EXPECT_EQ(invaders.offset, 0u);
  EXPECT_EQ(invaders.sunk, 2u);
  EXPECT_TRUE(invaders.to_the_right);
}

/*!
 * Test that they have landed once the lowest alive is in layer 2: the lower
 * ones after three layers, the upper ones, where the lower are shot, after
 * five.
 */
TEST_F(SpaceInvadersTest, LandsAboveTheCannon) {
  EXPECT_FALSE(internal::HaveLanded(internal::Invaders{0xFFu, 0u, true, 2u}));
  EXPECT_TRUE(internal::HaveLanded(internal::Invaders{0xFFu, 0u, true, 3u}));
  EXPECT_FALSE(internal::HaveLanded(internal::Invaders{0xF0u, 0u, true, 4u}));
  EXPECT_TRUE(internal::HaveLanded(internal::Invaders{0x80u, 0u, true, 5u}));
}

/*!
 * Test that it starts with eight invaders of four voxels in layers 5 and 7
 * above the cannon: a cross on the ground and its barrel.
 */
TEST_F(SpaceInvadersTest, StartsWithTheInvadersAboveTheCannon) {
  SpaceInvaders const effect;
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(LitLayers(frame), 0xA3u);
  EXPECT_EQ(CountLitInLayer(frame, 7u), 16u);
  EXPECT_EQ(CountLitInLayer(frame, 5u), 16u);
  EXPECT_EQ(CountLitInLayer(frame, 0u), 5u);
  EXPECT_EQ(CountLitInLayer(frame, 1u), 1u);
  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that the invaders move a voxel to the right at the sixth step, not
 * before.
 */
TEST_F(SpaceInvadersTest, MovesTheInvadersEachSixSteps) {
  SpaceInvaders effect;
  Frame before;
  Frame after;

  StepBy(effect, 5u);
  effect.Draw(before);
  effect.Step();
  effect.Draw(after);

  EXPECT_EQ(before.GetVoxelsY(1u, 7u), 0x1Bu);
  EXPECT_EQ(after.GetVoxelsY(1u, 7u), 0x36u);
}

/*!
 * Test that in each of 300 games an invader is shot whole and by a shot right
 * below it, the cannon moves a voxel at most along each axis, and no more than
 * one shot flies.
 */
TEST_F(SpaceInvadersTest, PlaysByItsRules) {
  InvaderGames const games{GamesOfInvaders(300u)};

  EXPECT_EQ(games.not_whole, 0u);
  EXPECT_EQ(games.astray, 0u);
  EXPECT_EQ(games.jumps, 0u);
  EXPECT_EQ(games.more_than_a_shot, 0u);
}

/*!
 * Test that the cannon wins most of 300 games, and the invaders some: with
 * seeds 1 to 300, those in which no invader is left at the end, and the others.
 */
TEST_F(SpaceInvadersTest, IsWonByEitherSide) {
  InvaderGames const games{GamesOfInvaders(300u)};

  EXPECT_GE(games.won, 180u);
  EXPECT_GE(games.lost, 15u);
  EXPECT_EQ(games.won + games.lost, 300u);
}

/*!
 * Test that each of 300 games flashes three times at its end, dark and lit for
 * three steps each, and is done within the 80 to 140 steps that its times give.
 */
TEST_F(SpaceInvadersTest, FlashesAndIsDone) {
  InvaderGames const games{GamesOfInvaders(300u)};

  EXPECT_EQ(games.not_flashing, 0u);
  EXPECT_GE(games.fewest_steps, 80u);
  EXPECT_LE(games.most_steps, 140u);
}

/*!
 * Test that it stays as it ended: 100 steps after its end it is done, and draws
 * the same.
 */
TEST_F(SpaceInvadersTest, StaysAsItEnded) {
  SpaceInvaders effect;
  utl::Discard(GameOf(effect));
  Frame end;
  Frame later;

  effect.Draw(end);
  StepBy(effect, 100u);
  effect.Draw(later);

  EXPECT_TRUE(effect.IsDone());
  EXPECT_NE(CountLit(end), 0u);
  EXPECT_EQ(CountDiffering(end, later), 0u);
}

/*!
 * Test that 20 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST_F(SpaceInvadersTest, DarkensWhatTheFrameHeld) {
  SpaceInvaders effect;
  StepBy(effect, 20u);
  Frame dark;
  Frame lit;
  lit.SetVoxels();

  effect.Draw(dark);
  effect.Draw(lit);

  EXPECT_NE(CountLit(dark), 0u);
  EXPECT_EQ(CountDiffering(dark, lit), 0u);
}

/*!
 * Test that a step takes 50 ms where it is made with no time of its own.
 */
TEST_F(SpaceInvadersTest, StepsEach50Milliseconds) {
  SpaceInvaders const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 50u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(SpaceInvadersTest, StepsEachTimeItIsMadeWith) {
  SpaceInvaders const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
