// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Swarm.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "ledcube/effect/random.h"
#include "ledcube/math/Xorshift32.h"
#include "test/support/fixtures/unit/ledcube/effect/SwarmFixture.h"
#include "test/support/frames.h"

namespace ledcube {
namespace {

/*!
 * Test that of 1000 boids of chance each is at rest, and their voxels take
 * each of the 8 along each axis, so that they lie anywhere in the cube.
 */
TEST_F(SwarmTest, PutsABoidAtRestAtAPlaceOfChance) {
  BoidsOfChance const drawn{DrawingBoids(1000u)};

  EXPECT_TRUE(drawn.at_rest);
  EXPECT_EQ(drawn.voxels.x, 0xFFu);
  EXPECT_EQ(drawn.voxels.y, 0xFFu);
  EXPECT_EQ(drawn.voxels.z, 0xFFu);
}

/*!
 * Test that of 1000 goals of chance each lies in the middle of its voxel, and
 * the voxels take each of 1 to 6 along each axis and neither 0 nor 7, so that
 * a goal is a voxel or more from each wall.
 */
TEST_F(SwarmTest, PutsTheGoalInTheMiddleOfAVoxelOffTheWalls) {
  GoalsOfChance const drawn{DrawingGoals(1000u)};

  EXPECT_TRUE(drawn.in_the_middle);
  EXPECT_EQ(drawn.voxels.x, 0x7Eu);
  EXPECT_EQ(drawn.voxels.y, 0x7Eu);
  EXPECT_EQ(drawn.voxels.z, 0x7Eu);
}

/*!
 * Test that the flock of ten boids is their mean place and mean speed, each
 * rounded toward 0: nine at 100, 100, 100 at 2, -3, 0 and one at 200, 0, 100
 * at 8, 7, -5 make the center 110, 90, 100 and the heading 2, -2, 0, the -0.5
 * along z rounded to 0 rather than down to -1.
 */
TEST(BoidTest, FlocksAtTheMeanPlaceAndSpeed) {
  internal::Boids boids{BoidsAllAt({{100u, 100u, 100u}, {2, -3, 0}})};
  boids[0] = {{200u, 0u, 100u}, {8, 7, -5}};

  internal::Flock const flock{internal::FlockOf(boids)};

  EXPECT_EQ(flock.center, (internal::SwarmPoint{{110u, 90u, 100u}}));
  EXPECT_EQ(flock.heading, (internal::SwarmSpeed{{2, -2, 0}}));
}

/*!
 * Test that a boid less than a voxel away pushes another by half their
 * distance and a part more: one at 90, 110, 100 pushes the first, at 100, 100,
 * 100, by 6, -6 and, as both are at 100 along z, by -1, the first toward 0.
 */
TEST(BoidTest, IsPushedAwayByANeighbour) {
  internal::Boids boids{BoidsAllAt({{0u, 0u, 0u}, {0, 0, 0}})};
  boids[0] = {{100u, 100u, 100u}, {0, 0, 0}};
  boids[1] = {{90u, 110u, 100u}, {0, 0, 0}};

  internal::SwarmSpeed const away{internal::AwayFrom(0u, boids)};

  EXPECT_EQ(away, (internal::SwarmSpeed{{6, -6, -1}}));
}

/*!
 * Test that a boid a part away pushes another by a part, though half their
 * distance is 0: one at 101, 99, 99 pushes one at 100, 100, 100 by -1, 1, 1.
 */
TEST(BoidTest, IsPushedAPartByOneAPartAway) {
  internal::Boids boids{BoidsAllAt({{0u, 0u, 0u}, {0, 0, 0}})};
  boids[0] = {{100u, 100u, 100u}, {0, 0, 0}};
  boids[1] = {{101u, 99u, 99u}, {0, 0, 0}};

  internal::SwarmSpeed const away{internal::AwayFrom(0u, boids)};

  EXPECT_EQ(away, (internal::SwarmSpeed{{-1, 1, 1}}));
}

/*!
 * Test that two boids at the same place push each other apart, rather than
 * flying on as one: the one of the lower index toward 0 by a part along each
 * axis, the other toward 255.
 */
TEST(BoidTest, PartsFromOneAtTheSamePlace) {
  internal::Boids boids{BoidsAllAt({{0u, 0u, 0u}, {0, 0, 0}})};
  boids[3] = {{100u, 100u, 100u}, {0, 0, 0}};
  boids[6] = {{100u, 100u, 100u}, {0, 0, 0}};

  internal::SwarmSpeed const lower{internal::AwayFrom(3u, boids)};
  internal::SwarmSpeed const higher{internal::AwayFrom(6u, boids)};

  EXPECT_EQ(lower, (internal::SwarmSpeed{{-1, -1, -1}}));
  EXPECT_EQ(higher, (internal::SwarmSpeed{{1, 1, 1}}));
}

/*!
 * Test that a boid a voxel or more away along an axis pushes nothing, though
 * it is near along the others: one at 100, 100, 132 and one at 68, 100, 100
 * leave one at 100, 100, 100 where it is.
 */
TEST(BoidTest, IsNotPushedByOneAVoxelAway) {
  internal::Boids boids{BoidsAllAt({{0u, 0u, 0u}, {0, 0, 0}})};
  boids[0] = {{100u, 100u, 100u}, {0, 0, 0}};
  boids[1] = {{100u, 100u, 132u}, {0, 0, 0}};
  boids[2] = {{68u, 100u, 100u}, {0, 0, 0}};

  internal::SwarmSpeed const away{internal::AwayFrom(0u, boids)};

  EXPECT_EQ(away, (internal::SwarmSpeed{{0, 0, 0}}));
}

/*!
 * Test that the push of several neighbours together is at most the top speed,
 * either way: of the boid at index 4, two 31 parts below along x push by 16
 * each and two 31 above along y by -16, and each of the four a part away along
 * the axes where they are at its place, as they are of lower index; the sums
 * of 34 and -30 cut to 8 and -8, that of 4 along z kept.
 */
TEST(BoidTest, IsPushedAtMostAtTheTopSpeed) {
  internal::Boids boids{BoidsAllAt({{0u, 0u, 0u}, {0, 0, 0}})};
  boids[0] = {{69u, 100u, 100u}, {0, 0, 0}};
  boids[1] = {{69u, 100u, 100u}, {0, 0, 0}};
  boids[2] = {{100u, 131u, 100u}, {0, 0, 0}};
  boids[3] = {{100u, 131u, 100u}, {0, 0, 0}};
  boids[4] = {{100u, 100u, 100u}, {0, 0, 0}};

  internal::SwarmSpeed const away{internal::AwayFrom(4u, boids)};

  EXPECT_EQ(away, (internal::SwarmSpeed{{8, -8, 4}}));
}

/*!
 * Test that a boid turns toward the heading of the flock by at most a part a
 * step: at rest, at the center and at the goal, it takes 1, -1, 0 of a heading
 * of 8, -8, 0.
 */
TEST(BoidTest, TurnsTowardTheHeadingAPartAStep) {
  internal::Boid const boid{{100u, 100u, 100u}, {0, 0, 0}};
  internal::Flock const flock{{{100u, 100u, 100u}}, {{8, -8, 0}}};

  internal::SwarmSpeed const speed{
      internal::Steered(boid, flock, {{100u, 100u, 100u}}, {{0, 0, 0}})};

  EXPECT_EQ(speed, (internal::SwarmSpeed{{1, -1, 0}}));
}

/*!
 * Test that a boid that flies at the speed it wants keeps it, and one a part
 * faster slows by a part: at 3, 0, 0 and at 4, 0, 0 with a heading of 3, 0, 0.
 */
TEST(BoidTest, KeepsTheSpeedItWants) {
  internal::Flock const flock{{{100u, 100u, 100u}}, {{3, 0, 0}}};
  internal::Boid const keeping{{100u, 100u, 100u}, {3, 0, 0}};
  internal::Boid const slowing{{100u, 100u, 100u}, {4, 0, 0}};

  internal::SwarmSpeed const kept{
      internal::Steered(keeping, flock, {{100u, 100u, 100u}}, {{0, 0, 0}})};
  internal::SwarmSpeed const slowed{
      internal::Steered(slowing, flock, {{100u, 100u, 100u}}, {{0, 0, 0}})};

  EXPECT_EQ(kept, (internal::SwarmSpeed{{3, 0, 0}}));
  EXPECT_EQ(slowed, (internal::SwarmSpeed{{3, 0, 0}}));
}

/*!
 * Test that the center of the flock draws a boid by an eighth of its distance:
 * one at 100 along x, the center at 140, wants 5 and turns from 4 to it; along
 * y, the center at 60, it wants -5 and turns from -4 to it.
 */
TEST(BoidTest, IsDrawnToTheCenter) {
  internal::Boid const boid{{100u, 100u, 100u}, {4, -4, 0}};
  internal::Flock const flock{{{140u, 60u, 100u}}, {{0, 0, 0}}};

  internal::SwarmSpeed const speed{
      internal::Steered(boid, flock, {{100u, 100u, 100u}}, {{0, 0, 0}})};

  EXPECT_EQ(speed, (internal::SwarmSpeed{{5, -5, 0}}));
}

/*!
 * Test that the goal draws a boid by a sixteenth of its distance: one at 100
 * along x, the goal at 164, wants 4 and turns from 3 to it; along y, the goal
 * at 36, it wants -4 and turns from -3 to it.
 */
TEST(BoidTest, IsDrawnToTheGoal) {
  internal::Boid const boid{{100u, 100u, 100u}, {3, -3, 0}};
  internal::Flock const flock{{{100u, 100u, 100u}}, {{0, 0, 0}}};

  internal::SwarmSpeed const speed{
      internal::Steered(boid, flock, {{164u, 36u, 100u}}, {{0, 0, 0}})};

  EXPECT_EQ(speed, (internal::SwarmSpeed{{4, -4, 0}}));
}

/*!
 * Test that a boid wants the speed its neighbours push it away by: pushed by
 * 2, -2, 0, it turns from 1, -1, 0 to it.
 */
TEST(BoidTest, TurnsAwayFromItsNeighbours) {
  internal::Boid const boid{{100u, 100u, 100u}, {1, -1, 0}};
  internal::Flock const flock{{{100u, 100u, 100u}}, {{0, 0, 0}}};

  internal::SwarmSpeed const speed{
      internal::Steered(boid, flock, {{100u, 100u, 100u}}, {{2, -2, 0}})};

  EXPECT_EQ(speed, (internal::SwarmSpeed{{2, -2, 0}}));
}

/*!
 * Test that a boid in the outer voxel along an axis is pushed back from that
 * wall by 4, at the last part of it on either side: at 31 along x it wants 4,
 * at 224 along y -4, and at 32 along z, the next voxel, nothing.
 */
TEST(BoidTest, IsPushedBackFromAWallItIsNear) {
  internal::Boid const boid{{31u, 224u, 32u}, {3, -3, 1}};
  internal::Flock const flock{{{31u, 224u, 32u}}, {{0, 0, 0}}};

  internal::SwarmSpeed const speed{
      internal::Steered(boid, flock, {{31u, 224u, 32u}}, {{0, 0, 0}})};

  EXPECT_EQ(speed, (internal::SwarmSpeed{{4, -4, 0}}));
}

/*!
 * Test that a boid in the voxels next to the outer ones is pushed by no wall:
 * at 223 along x, the last part of voxel 6, it keeps its speed.
 */
TEST(BoidTest, IsNotPushedBeforeTheOuterVoxel) {
  internal::Boid const boid{{223u, 100u, 100u}, {2, 0, 0}};
  internal::Flock const flock{{{223u, 100u, 100u}}, {{2, 0, 0}}};

  internal::SwarmSpeed const speed{
      internal::Steered(boid, flock, {{223u, 100u, 100u}}, {{0, 0, 0}})};

  EXPECT_EQ(speed, (internal::SwarmSpeed{{2, 0, 0}}));
}

/*!
 * Test that a boid wants at most the top speed, either way: at 8, -8, 0, with
 * the heading at 8, -8, 0 and the center 80 parts on in its way, which would
 * add 10 more, it keeps 8, -8, 0.
 */
TEST(BoidTest, FliesAtMostAtTheTopSpeed) {
  internal::Boid const boid{{100u, 100u, 100u}, {8, -8, 0}};
  internal::Flock const flock{{{180u, 20u, 100u}}, {{8, -8, 0}}};

  internal::SwarmSpeed const speed{
      internal::Steered(boid, flock, {{100u, 100u, 100u}}, {{0, 0, 0}})};

  EXPECT_EQ(speed, (internal::SwarmSpeed{{8, -8, 0}}));
}

/*!
 * Test that a boid moves on by its speed and keeps it: from 100, 100, 100 at
 * 8, -8, 0 to 108, 92, 100.
 */
TEST(BoidTest, MovesByItsSpeed) {
  internal::Boid const moved{internal::Moved({{100u, 100u, 100u}, {8, -8, 0}})};

  EXPECT_EQ(moved.position, (internal::SwarmPoint{{108u, 92u, 100u}}));
  EXPECT_EQ(moved.speed, (internal::SwarmSpeed{{8, -8, 0}}));
}

/*!
 * Test that a boid that reaches a wall at its last part keeps its speed: from
 * 247 at 8 to 255, and from 8 at -8 to 0.
 */
TEST(BoidTest, ReachesAWallAndFliesOn) {
  internal::Boid const moved{internal::Moved({{247u, 8u, 100u}, {8, -8, 0}})};

  EXPECT_EQ(moved.position, (internal::SwarmPoint{{255u, 0u, 100u}}));
  EXPECT_EQ(moved.speed, (internal::SwarmSpeed{{8, -8, 0}}));
}

/*!
 * Test that a boid that would fly through a wall stops at it, along that axis
 * alone: from 252 at 8 it stops at 255, from 3 at -8 at 0, and along z it
 * flies on.
 */
TEST(BoidTest, StopsAtAWallItWouldFlyThrough) {
  internal::Boid const moved{internal::Moved({{252u, 3u, 100u}, {8, -8, 2}})};

  EXPECT_EQ(moved.position, (internal::SwarmPoint{{255u, 0u, 102u}}));
  EXPECT_EQ(moved.speed, (internal::SwarmSpeed{{0, 0, 2}}));
}

/*!
 * Test that a boid at rest lights its voxel alone, as its tail lies in it: at
 * 100, 40, 230 the voxel 3, 1, 7.
 */
TEST(BoidTest, LightsItsVoxelAtRest) {
  Frame frame;

  internal::DrawBoid({{100u, 40u, 230u}, {0, 0, 0}}, frame);

  EXPECT_EQ(CountLit(frame), 1u);
  EXPECT_EQ(frame.GetVoxelsX(1u, 7u), 0x08u);
}

/*!
 * Test that a boid at the top speed lights its voxel and its tail a voxel
 * behind: at 100, 100, 100 at 8, 0, -8 the voxel 3, 3, 3 and the tail at 68,
 * 100, 132, in voxel 2, 3, 4.
 */
TEST(BoidTest, LightsItsTailBehindIt) {
  Frame frame;

  internal::DrawBoid({{100u, 100u, 100u}, {8, 0, -8}}, frame);

  EXPECT_EQ(CountLit(frame), 2u);
  EXPECT_EQ(frame.GetVoxelsX(3u, 3u), 0x08u);
  EXPECT_EQ(frame.GetVoxelsX(3u, 4u), 0x04u);
}

/*!
 * Test that the tail of a boid that has come from beyond a wall is kept within
 * the cube: at 10, 250, 100 at 8, -8, 0 it would lie at -22, 282, 100, and
 * lies in the voxel of the boid, 0, 7, 3.
 */
TEST(BoidTest, KeepsItsTailWithinTheCube) {
  Frame frame;

  internal::DrawBoid({{10u, 250u, 100u}, {8, -8, 0}}, frame);

  EXPECT_EQ(CountLit(frame), 1u);
  EXPECT_EQ(frame.GetVoxelsX(7u, 3u), 0x01u);
}

/*!
 * Test that Swarm has the members a Player calls, of the types Animation.h
 * names, as the compiler checks.
 */
TEST_F(SwarmTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Swarm>::kValue,
                "Swarm is an animation a Player can play");
}

/*!
 * Test that a frame lit in full is dark before the first step, which puts the
 * boids at their places.
 */
TEST_F(SwarmTest, ShowsNothingAtFirst) {
  Swarm const swarm;
  Frame frame;
  frame.SetVoxels();

  swarm.Draw(frame);

  EXPECT_EQ(CountLit(frame), 0u);
}

/*!
 * Test that the first step shows the ten boids at rest at places of chance
 * across the cube: ten voxels, without tails, spanning it along an axis.
 */
TEST_F(SwarmTest, ScattersTheBoidsAtTheFirstStep) {
  Swarm swarm;
  Frame frame;

  swarm.Step();
  swarm.Draw(frame);

  EXPECT_EQ(CountLit(frame), 10u);
  EXPECT_EQ(WidestSpanOf(frame), 7u);
}

/*!
 * Test that the boids gather into a swarm and keep together: from the 100th
 * step to the 2000th, its voxels span at most 5 along each axis.
 */
TEST_F(SwarmTest, GathersIntoASwarm) {
  Swarm swarm;
  StepBy(swarm, 99u);

  SwarmShown const shown{SwarmShownOver(swarm, 1901u)};

  EXPECT_LE(shown.widest_span, 5u);
}

/*!
 * Test that the swarm shows ten boids, each with its tail: over 2000 steps
 * the most voxels lit at a step are 20, ten boids apart and each with a tail
 * in a voxel of its own.
 */
TEST_F(SwarmTest, ShowsTenBoidsWithTails) {
  Swarm swarm;

  SwarmShown const shown{SwarmShownOver(swarm, 2000u)};

  EXPECT_EQ(shown.most_lit, 20u);
}

/*!
 * Test that the swarm flies through the whole cube, as the goal moves: over
 * 2000 steps it lights each of the 8 planes along each axis.
 */
TEST_F(SwarmTest, FliesThroughTheCube) {
  Swarm swarm;

  SwarmShown const shown{SwarmShownOver(swarm, 2000u)};

  EXPECT_EQ(shown.reached.x, 0xFFu);
  EXPECT_EQ(shown.reached.y, 0xFFu);
  EXPECT_EQ(shown.reached.z, 0xFFu);
}

/*!
 * Test that the goal moves every 64 steps, 3.2 s, the first time and the next:
 * after the first step, which starts the swarm, each 63 steps draw no chance,
 * and the 64th after them draws the goal's.
 *
 * - Steps 2 to 64 draw nothing, step 65 the first new goal.
 * - Steps 66 to 128 draw nothing, step 129 the second.
 */
TEST_F(SwarmTest, MovesTheGoalEvery64Steps) {
  Swarm swarm;
  swarm.Step();
  Xorshift32 const at_start{internal::EffectRandom()};

  StepBy(swarm, 63u);
  Xorshift32 const before_the_first{internal::EffectRandom()};
  swarm.Step();
  Xorshift32 const after_the_first{internal::EffectRandom()};
  StepBy(swarm, 63u);
  Xorshift32 const before_the_second{internal::EffectRandom()};
  swarm.Step();
  Xorshift32 const after_the_second{internal::EffectRandom()};

  EXPECT_EQ(NextOf(before_the_first), NextOf(at_start));
  EXPECT_NE(NextOf(after_the_first), NextOf(at_start));
  EXPECT_EQ(NextOf(before_the_second), NextOf(after_the_first));
  EXPECT_NE(NextOf(after_the_second), NextOf(after_the_first));
}

/*!
 * Test that the swarm is never done, also where the compiler asks.
 */
TEST_F(SwarmTest, IsNeverDone) {
  static_assert(!Swarm::IsDone(), "never done");
  EXPECT_FALSE(Swarm::IsDone());
}

/*!
 * Test that a step takes 50 ms where it is made with no time of its own.
 */
TEST_F(SwarmTest, StepsEach50Milliseconds) {
  Swarm const effect{};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 50u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(SwarmTest, StepsEachTimeItIsMadeWith) {
  Swarm const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
