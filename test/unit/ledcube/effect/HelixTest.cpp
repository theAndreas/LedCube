// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Helix.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/HelixFixture.h"

namespace ledcube {
namespace {

/*!
 * Test that it has, where the compiler checks it, the members a Player calls,
 * of the types Animation.h names.
 */
TEST(HelixTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Helix>::kValue,
                "Helix is an animation a Player can play");
}

/*!
 * Test that in layer 0 before a step the two strands lie opposite, at (7, 4)
 * and (0, 4).
 */
TEST(HelixTest, StartsWithTheStrandsOppositeAtTheBottom) {
  Helix const helix;
  Frame frame;

  helix.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsX(4, 0), 0x81u);
}

/*!
 * Test that layer 2, a quarter turn on, has the strands at (4, 7) and (4, 0).
 */
TEST(HelixTest, TwistsAQuarterTurnEachTwoLayers) {
  Helix const helix;
  Frame frame;

  helix.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsY(4, 2), 0x81u);
}

/*!
 * Test that of a frame lit in full two voxels a layer stay lit: in layer 4,
 * half a turn on, (0, 4) and (7, 4).
 */
TEST(HelixTest, LightsTwoVoxelsALayer) {
  Helix const helix;
  Frame frame;
  frame.SetVoxels();

  helix.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsX(4, 4), 0x81u);
  EXPECT_EQ(frame.GetVoxelsX(3, 4), 0x00u);
}

/*!
 * Test that 16 steps, a quarter turn, leave the bottom layer as layer 2 was.
 */
TEST(HelixTest, TurnsAQuarterIn16Steps) {
  Helix helix;
  StepBy(helix, 16u);
  Frame frame;

  helix.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsY(4, 0), 0x81u);
}

/*!
 * Test that a helix runs on and on, never done: its end is the Playlist's
 * seconds.
 */
TEST(HelixTest, IsNeverDone) {
  static_assert(!Helix::IsDone(), "a helix runs on");
  EXPECT_FALSE(Helix::IsDone());
}

/*!
 * Test that a step takes 30 ms where it is made with no time of its own.
 */
TEST(HelixTest, StepsEach30Milliseconds) {
  Helix const effect{};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 30u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST(HelixTest, StepsEachTimeItIsMadeWith) {
  Helix const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

/*!
 * Test that layer 1, an eighth of a turn on, is twisted counterclockwise from x
 * towards y: (6, 6) and (1, 1) are lit, not (6, 1), where a twist the other way
 * would lie.
 */
TEST(HelixTest, TwistsAnEighthOfATurnALayerCounterclockwise) {
  Helix const helix;
  Frame frame;

  helix.Draw(frame);

  EXPECT_EQ(frame.GetVoxel(6, 6, 1), 1u);
  EXPECT_EQ(frame.GetVoxel(1, 1, 1), 1u);
  EXPECT_EQ(frame.GetVoxel(6, 1, 1), 0u);
}

/*!
 * Test that 8 steps, an eighth of a turn counterclockwise, leave the bottom
 * layer as layer 1 was, not turned the other way, nor three times as fast.
 */
TEST(HelixTest, TurnsAnEighthCounterclockwiseIn8Steps) {
  Helix helix;
  StepBy(helix, 8u);
  Frame frame;

  helix.Draw(frame);

  EXPECT_EQ(frame.GetVoxel(6, 6, 0), 1u);
  EXPECT_EQ(frame.GetVoxel(1, 1, 0), 1u);
  EXPECT_EQ(frame.GetVoxel(6, 1, 0), 0u);
}

}  // namespace
}  // namespace ledcube
