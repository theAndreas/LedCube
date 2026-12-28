// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/LangtonsAnt.h"

#include <Utl.h>
#include <gtest/gtest.h>
#include <stdint.h>
#include <utl/array.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "ledcube/effect/random.h"
#include "ledcube/effect/way.h"
#include "ledcube/graphics/point.h"
#include "test/support/fixtures/unit/ledcube/effect/LangtonsAntFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that LangtonsAnt has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST_F(LangtonsAntTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<LangtonsAnt>::value,
                "LangtonsAnt is an animation a Player can play");
}

/*!
 * Test that right is as seen from outside, where the front is x 0 and the left
 * y 0: on the top, an ant that looks to the back has the right of the cube at
 * its right; on the bottom, the left; and on the front one that looks to the
 * right has the bottom there.
 */
TEST_F(LangtonsAntTest, KnowsItsRight) {
  EXPECT_EQ(internal::RightOf(internal::Ant{{3u, 3u, 7u}, kAlongX, kUp}),
            kRight);
  EXPECT_EQ(internal::RightOf(internal::Ant{{3u, 3u, 0u}, kAlongX, kDown}),
            kLeft);
  EXPECT_EQ(internal::RightOf(internal::Ant{{0u, 3u, 3u}, kRight, kForward}),
            kDown);
}

/*!
 * Test that it crawls on by a voxel on its face.
 */
TEST_F(LangtonsAntTest, CrawlsAhead) {
  internal::Ant const ant{
      internal::Crawled(internal::Ant{{3u, 3u, 7u}, kAlongX, kUp})};

  EXPECT_EQ(internal::PointOf(ant.voxel), (internal::Point{{4u, 3u, 7u}}));
  EXPECT_EQ(ant.ahead, kAlongX);
  EXPECT_EQ(ant.outward, kUp);
}

/*!
 * Test that at the edge of the top it crawls down onto the back: a layer lower,
 * looking down, with its way out along x.
 */
TEST_F(LangtonsAntTest, CrawlsOverAnEdge) {
  internal::Ant const ant{
      internal::Crawled(internal::Ant{{7u, 3u, 7u}, kAlongX, kUp})};

  EXPECT_EQ(internal::PointOf(ant.voxel), (internal::Point{{7u, 3u, 6u}}));
  EXPECT_EQ(ant.ahead, kDown);
  EXPECT_EQ(ant.outward, kAlongX);
}

/*!
 * Test that an ant that goes straight on is back after 28 voxels round the
 * cube.
 */
TEST_F(LangtonsAntTest, CrawlsRoundTheCube) {
  internal::Ant ant{{3u, 3u, 7u}, kAlongX, kUp};

  for (uint8_t i{0u}; i < 28u; i++) {
    ant = internal::Crawled(ant);
  }

  EXPECT_EQ(internal::PointOf(ant.voxel), (internal::Point{{3u, 3u, 7u}}));
  EXPECT_EQ(ant.ahead, kAlongX);
  EXPECT_EQ(ant.outward, kUp);
}

/*!
 * Test that a new one is dark, and its first step sets the ant alone on a face.
 */
TEST_F(LangtonsAntTest, SetsTheAntOnAFace) {
  LangtonsAnt effect;
  Frame before;
  Frame first;

  effect.Draw(before);
  effect.Step();
  effect.Draw(first);

  EXPECT_EQ(CountLit(before), 0u);
  EXPECT_EQ(CountLit(first), 1u);
  EXPECT_EQ(CountLitInside(first), 0u);
}

/*!
 * Test that it keeps to its rules: four steps on dark voxels lead it round a
 * square of four, back to where it began, and there, lit now, it turns the
 * other way and leaves the square.
 */
TEST_F(LangtonsAntTest, TurnsRightOnDarkAndLeftOnLit) {
  SeedEffects(SeedOfAnAntAwayFromTheEdges());
  LangtonsAnt effect;
  Frame square;
  Frame left;

  StepBy(effect, 5u);
  effect.Draw(square);
  StepBy(effect, 1u);
  effect.Draw(left);

  EXPECT_EQ(CountLit(square), 4u);
  EXPECT_EQ(CountLit(left), 4u);
  EXPECT_EQ(CountDiffering(square, left), 2u);
}

/*!
 * Test which way it turns, seen from outside: from its second voxel, dark, on
 * to the right; and from its first, lit when it comes back there from the
 * fourth, to the left, the way opposite.
 */
TEST_F(LangtonsAntTest, GoesToItsRightFromDarkAndToItsLeftFromLit) {
  SeedEffects(SeedOfAnAntAwayFromTheEdges());
  LangtonsAnt effect;
  utl::array<Frame, 7> frames;
  utl::array<Voxel, 7> path{};
  for (uint8_t step{1u}; step < 7u; step++) {
    effect.Step();
    effect.Draw(frames[step]);
    path[step] = LitAnew(frames[step - 1u], frames[step]);
  }
  uint8_t const outward{OutwardFrom(path[1])};
  uint8_t const first_way{WayBetween(path[1], path[2])};
  uint8_t const way_back{WayBetween(path[4], path[1])};

  uint8_t const from_dark{WayBetween(path[2], path[3])};
  uint8_t const from_lit{WayBetween(path[1], path[6])};

  EXPECT_EQ(from_dark,
            internal::RightOf(internal::Ant{path[2], first_way, outward}));
  uint8_t const right{
      internal::RightOf(internal::Ant{path[1], way_back, outward})};
  EXPECT_EQ(from_lit, WayBetween(internal::NextOn(right, path[1]), path[1]));
}

/*!
 * Test that with 50 seeds the ant never leaves the faces, and has drawn more
 * than 20 voxels on more than one face at its end.
 */
TEST_F(LangtonsAntTest, DrawsOnTheFacesAlone) {
  AntsSeen const seen{AntsOf(50u)};

  EXPECT_EQ(seen.most_inside, 0u);
  EXPECT_GE(seen.fewest_lit, 20u);
  EXPECT_GE(seen.fewest_layers, 2u);
}

/*!
 * Test that it is done after 1000 steps, 30 s, not a step before, and stays as
 * it is.
 */
TEST_F(LangtonsAntTest, IsDoneAfterItsSteps) {
  LangtonsAnt effect;
  Frame end;
  Frame later;

  StepBy(effect, 999u);
  bool const done_before{effect.IsDone()};
  effect.Step();
  effect.Draw(end);
  bool const done{effect.IsDone()};
  StepBy(effect, 10u);
  effect.Draw(later);

  EXPECT_FALSE(done_before);
  EXPECT_TRUE(done);
  EXPECT_TRUE(effect.IsDone());
  EXPECT_EQ(CountDiffering(end, later), 0u);
}

/*!
 * Test that 20 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST_F(LangtonsAntTest, DarkensWhatTheFrameHeld) {
  LangtonsAnt effect;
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
 * Test that a step takes 30 ms where it is made with no time of its own.
 */
TEST_F(LangtonsAntTest, StepsEach30Milliseconds) {
  LangtonsAnt const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 30u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(LangtonsAntTest, StepsEachTimeItIsMadeWith) {
  LangtonsAnt const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
