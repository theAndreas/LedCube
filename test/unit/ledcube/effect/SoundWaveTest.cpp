// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/SoundWave.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/SoundWaveFixture.h"
#include "test/support/frames.h"

namespace ledcube {
namespace {

/*!
 * Test that a wave spreads a voxel a step, from the same edge with the same
 * wall.
 */
TEST(WaveTest, SpreadsAVoxel) {
  internal::Wave const spread{internal::Spread({kEdgeAtX7Y7, 3u, 4u})};

  EXPECT_EQ(spread.edge, kEdgeAtX7Y7);
  EXPECT_EQ(spread.height, 3u);
  EXPECT_EQ(spread.radius, 5u);
}

/*!
 * Test that a wave spreads up to the last radius, 10, whose arc holds the
 * opposite edge.
 */
TEST(WaveTest, SpreadsUpToTheLastRadius) {
  internal::Wave const spread{internal::Spread({kEdgeAtX0Y0, 3u, 9u})};

  EXPECT_EQ(spread.radius, 10u);
}

/*!
 * Test that of 1000 waves that come anew, each starts at radius 0, the edges
 * take each of the four and the heights each of 1 to 8.
 */
TEST_F(SoundWaveTest, ComesAnewAtAnEdgeOfChance) {
  WavesAnew const anew{WavesComingAnew(1000u)};

  EXPECT_EQ(anew.edges, 0x0Fu);
  EXPECT_EQ(anew.heights, 0xFFu);
  EXPECT_EQ(anew.radii, 0x0001u);
}

/*!
 * Test that a wave spread past its last radius comes anew at an edge of
 * chance with a height of chance: 1000 times, it takes each edge and height.
 */
TEST_F(SoundWaveTest, ComesAnewOncePastTheOppositeEdge) {
  internal::Wave const at_the_last_radius{kEdgeAtX0Y0, 8u, 10u};

  WavesAnew const anew{WavesSpreadFrom(at_the_last_radius, 1000u)};

  EXPECT_EQ(anew.edges, 0x0Fu);
  EXPECT_EQ(anew.heights, 0xFFu);
  EXPECT_EQ(anew.radii, 0x0001u);
}

/*!
 * Test that a wave at radius 0 lights the edge column it spreads from, a wall
 * of its height from the bottom up.
 */
TEST(WaveTest, StartsAtItsEdge) {
  Frame frame;

  internal::DrawWave({kEdgeAtX0Y0, 8u, 0u}, frame);

  EXPECT_EQ(CountLit(frame), 8u);
  EXPECT_EQ(frame.GetVoxelsZ(0u, 0u), 0xFFu);
}

/*!
 * Test that the arc at radius 5 from the edge at x 0, y 0 lights the voxels
 * whose distance to the edge rounds to 5.
 */
TEST(WaveTest, LightsTheVoxelsAtItsRadius) {
  Frame frame;

  internal::DrawWave({kEdgeAtX0Y0, 1u, 5u}, frame);

  EXPECT_EQ(frame.GetVoxelsX(0u, 0u), 0x20u);
  EXPECT_EQ(frame.GetVoxelsX(1u, 0u), 0x20u);
  EXPECT_EQ(frame.GetVoxelsX(2u, 0u), 0x20u);
  EXPECT_EQ(frame.GetVoxelsX(3u, 0u), 0x10u);
  EXPECT_EQ(frame.GetVoxelsX(4u, 0u), 0x08u);
  EXPECT_EQ(frame.GetVoxelsX(5u, 0u), 0x07u);
  EXPECT_EQ(frame.GetVoxelsX(6u, 0u), 0x00u);
  EXPECT_EQ(frame.GetVoxelsX(7u, 0u), 0x00u);
  EXPECT_EQ(CountLit(frame), 8u);
}

/*!
 * Test that the arc at radius 1 from the edge at x 7, y 7 lights the three
 * voxels beside that edge, in the layers of its wall alone.
 */
TEST(WaveTest, SpreadsFromTheOppositeEdgeAsWell) {
  Frame frame;

  internal::DrawWave({kEdgeAtX7Y7, 3u, 1u}, frame);

  EXPECT_EQ(frame.GetVoxelsZ(6u, 7u), 0x07u);
  EXPECT_EQ(frame.GetVoxelsZ(7u, 6u), 0x07u);
  EXPECT_EQ(frame.GetVoxelsZ(6u, 6u), 0x07u);
  EXPECT_EQ(CountLit(frame), 9u);
}

/*!
 * Test that the edge's number puts it at x 7 by bit 0: the arc at radius 1
 * from the edge at x 7, y 0 lights the three voxels beside that edge, not
 * those beside the edge at x 0, y 7.
 */
TEST(WaveTest, TellsTheEdgeAlongXFromTheOneAlongY) {
  Frame frame;

  internal::DrawWave({kEdgeAtX7Y0, 2u, 1u}, frame);

  EXPECT_EQ(frame.GetVoxelsZ(6u, 0u), 0x03u);
  EXPECT_EQ(frame.GetVoxelsZ(7u, 1u), 0x03u);
  EXPECT_EQ(frame.GetVoxelsZ(6u, 1u), 0x03u);
  EXPECT_EQ(CountLit(frame), 6u);
}

/*!
 * Test that a wave of radius 10 lights the edge opposite the one it spreads
 * from: the voxel at x 7, y 7 from the edge at x 0, y 0.
 */
TEST(WaveTest, ReachesTheOppositeEdgeAtTheLastRadius) {
  Frame frame;

  internal::DrawWave({kEdgeAtX0Y0, 1u, 10u}, frame);

  EXPECT_EQ(frame.GetVoxel(7u, 7u, 0u), 1u);
  EXPECT_EQ(CountLit(frame), 1u);
}

/*!
 * Test that over the radii 0 to 10 a wave lights each column once, so that it
 * passes the whole layer without a gap and without lighting a column twice.
 */
TEST_P(WaveFromAnEdgeTest, PassesEachColumnOnce) {
  uint8_t const not_once{ColumnsNotLitOnce(GetParam())};

  EXPECT_EQ(not_once, 0u);
}

/*!
 * Test that a wave lights a voxel at each radius, so that no step of it is
 * dark.
 */
TEST_P(WaveFromAnEdgeTest, LightsAVoxelAtEachRadius) {
  uint16_t const fewest{FewestLitAtARadius(GetParam())};

  EXPECT_GT(fewest, 0u);
}

INSTANTIATE_TEST_SUITE_P(Edges, WaveFromAnEdgeTest,
                         ::testing::Values(kEdgeAtX0Y0, kEdgeAtX7Y0,
                                           kEdgeAtX0Y7, kEdgeAtX7Y7));

/*!
 * Test that SoundWave has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST_F(SoundWaveTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<SoundWave>::kValue,
                "SoundWave is an animation a Player can play");
}

/*!
 * Test that a frame lit in full is dark before the first step, which starts
 * the first wave.
 */
TEST_F(SoundWaveTest, ShowsNothingAtFirst) {
  SoundWave const wave;
  Frame frame;
  frame.SetVoxels();

  wave.Draw(frame);

  EXPECT_EQ(CountLit(frame), 0u);
}

/*!
 * Test that the waves follow each other each 11 steps without a pause: the
 * first step of each of 200 waves shows a wall from the bottom up at a
 * single edge column and nothing beside it.
 */
TEST_F(SoundWaveTest, StartsTheNextWaveAtOnce) {
  SoundWave wave;

  WaveStarts const starts{WaveStartsOver(wave, 200u)};

  EXPECT_EQ(starts.others, 0u);
}

/*!
 * Test that over 200 waves the walls start at each of the four edges and
 * reach each layer, as edges and heights of chance.
 */
TEST_F(SoundWaveTest, StartsTheWavesAtEdgesAndHeightsOfChance) {
  SoundWave wave;

  WaveStarts const starts{WaveStartsOver(wave, 200u)};

  EXPECT_EQ(starts.edges, 0x0Fu);
  EXPECT_EQ(starts.layers, 0xFFu);
}

/*!
 * Test that the wave spreads a voxel a step: with the seed of 1 the first
 * wave starts at the edge at x 7, y 0 with a wall of 7 layers, and the
 * second step lights the three columns beside it, not the edge's own.
 */
TEST_F(SoundWaveTest, SpreadsAVoxelAStep) {
  SoundWave wave;
  Frame first;
  Frame second;

  wave.Step();
  wave.Draw(first);
  wave.Step();
  wave.Draw(second);

  EXPECT_EQ(first.GetVoxelsZ(7u, 0u), 0x7Fu);
  EXPECT_EQ(CountLit(first), 7u);
  EXPECT_EQ(second.GetVoxelsZ(6u, 0u), 0x7Fu);
  EXPECT_EQ(second.GetVoxelsZ(7u, 1u), 0x7Fu);
  EXPECT_EQ(second.GetVoxelsZ(6u, 1u), 0x7Fu);
  EXPECT_EQ(CountLit(second), 21u);
}

/*!
 * Test that the sound wave is never done, also where the compiler asks.
 */
TEST_F(SoundWaveTest, IsNeverDone) {
  static_assert(!SoundWave::IsDone(), "never done");
  EXPECT_FALSE(SoundWave::IsDone());
}

/*!
 * Test that a step takes 60 ms where it is made with no time of its own.
 */
TEST_F(SoundWaveTest, StepsEach60Milliseconds) {
  SoundWave const effect{};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 60u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(SoundWaveTest, StepsEachTimeItIsMadeWith) {
  SoundWave const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
