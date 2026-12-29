// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/LavaLamp.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/LavaLampFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that LavaLamp has the members a Player calls, of the types Animation.h
 * names, as the compiler checks.
 */
TEST_F(LavaLampTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<LavaLamp>::value,
                "LavaLamp is an animation a Player can play");
}

/*!
 * Test that the largest blob rises from the pool, touches the cap and sinks
 * again within 256 steps: seen in its middle, at x 2 and y 3.
 */
TEST_F(LavaLampTest, LetsTheLargeBlobRise) {
  EXPECT_EQ(SeenAfter<LavaLamp>(0u).GetVoxelsZ(2u, 3u), 0x83u);
  EXPECT_EQ(SeenAfter<LavaLamp>(32u).GetVoxelsZ(2u, 3u), 0x87u);
  EXPECT_EQ(SeenAfter<LavaLamp>(64u).GetVoxelsZ(2u, 3u), 0xBDu);
  EXPECT_EQ(SeenAfter<LavaLamp>(96u).GetVoxelsZ(2u, 3u), 0xE1u);
  EXPECT_EQ(SeenAfter<LavaLamp>(128u).GetVoxelsZ(2u, 3u), 0xC1u);
  EXPECT_EQ(SeenAfter<LavaLamp>(192u).GetVoxelsZ(2u, 3u), 0xBDu);
  EXPECT_EQ(SeenAfter<LavaLamp>(256u).GetVoxelsZ(2u, 3u), 0x83u);
}

/*!
 * Test that the second blob, at x 5 and y 5, is twice as fast: at the top at
 * the start, at the bottom after 64 steps, and at the top again after 128.
 */
TEST_F(LavaLampTest, LetsTheSecondBlobRiseTwiceAsFast) {
  EXPECT_EQ(SeenAfter<LavaLamp>(0u).GetVoxelsZ(5u, 5u), 0xC1u);
  EXPECT_EQ(SeenAfter<LavaLamp>(32u).GetVoxelsZ(5u, 5u), 0x99u);
  EXPECT_EQ(SeenAfter<LavaLamp>(64u).GetVoxelsZ(5u, 5u), 0x83u);
  EXPECT_EQ(SeenAfter<LavaLamp>(128u).GetVoxelsZ(5u, 5u), 0xC1u);
}

/*!
 * Test that the smallest blob, at x 4 and y 1, is the fastest: up and down
 * again three times within 256 steps.
 */
TEST_F(LavaLampTest, LetsTheSmallBlobRiseThreeTimes) {
  EXPECT_EQ(RisesOfTheSmallBlob(), 3u);
  EXPECT_EQ(SeenAfter<LavaLamp>(0u).GetVoxelsZ(4u, 1u), 0x19u);
  EXPECT_EQ(SeenAfter<LavaLamp>(16u).GetVoxelsZ(4u, 1u), 0x03u);
  EXPECT_EQ(SeenAfter<LavaLamp>(64u).GetVoxelsZ(4u, 1u), 0xC1u);
}

/*!
 * Test that the blobs are of three sizes, seen where each floats freely: the
 * large one fills 3 x 3 voxels of a layer, the second a cross of 3, and of the
 * small one's three layers, 2 to 4 at step 2, the middle alone is a cross and
 * the others a voxel each.
 */
TEST_F(LavaLampTest, HasBlobsOfThreeSizes) {
  Frame const large{SeenAfter<LavaLamp>(64u)};
  Frame const others{SeenAfter<LavaLamp>(32u)};
  Frame const small{SeenAfter<LavaLamp>(2u)};

  for (uint8_t y{2u}; y <= 4u; y++) {
    EXPECT_EQ(large.GetVoxelsX(y, 3u), 0x0Eu) << "y " << int{y};
  }
  EXPECT_EQ(others.GetVoxelsX(4u, 3u), 0x20u);
  EXPECT_EQ(others.GetVoxelsX(5u, 3u), 0x70u);
  EXPECT_EQ(others.GetVoxelsX(6u, 3u), 0x20u);
  EXPECT_EQ(small.GetVoxelsX(0u, 3u), 0x10u);
  EXPECT_EQ(small.GetVoxelsX(1u, 3u), 0x38u);
  EXPECT_EQ(CountLitInLayer(small, 2u), 1u);
  EXPECT_EQ(CountLitInLayer(small, 3u), 5u);
  EXPECT_EQ(small.GetVoxelsX(0u, 4u), 0u);
  EXPECT_EQ(small.GetVoxelsX(1u, 4u), 0x10u);
  EXPECT_EQ(small.GetVoxelsX(2u, 4u), 0u);
}

/*!
 * Test that the pool and the cap are lit on each step, whole discs of 52 and of
 * 12 voxels at the least.
 */
TEST_F(LavaLampTest, StandsOnItsPool) {
  LavaLamp effect;

  for (uint16_t step{0u}; step < 256u; step++) {
    Frame frame;
    effect.Draw(frame);
    EXPECT_GE(CountLitInLayer(frame, 0u), 52u) << "step " << step;
    EXPECT_GE(CountLitInLayer(frame, 7u), 12u) << "step " << step;
    effect.Step();
  }
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST_F(LavaLampTest, IsNeverDone) {
  LavaLamp effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 40 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST_F(LavaLampTest, DarkensWhatTheFrameHeld) {
  LavaLamp effect;
  StepBy(effect, 40u);
  Frame dark;
  Frame lit;
  lit.SetVoxels();

  effect.Draw(dark);
  effect.Draw(lit);

  EXPECT_NE(CountLit(dark), 0u);
  EXPECT_EQ(CountDiffering(dark, lit), 0u);
}

/*!
 * Test that a step takes 60 ms where it is made with no time of its own.
 */
TEST_F(LavaLampTest, StepsEach60Milliseconds) {
  LavaLamp const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 60u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(LavaLampTest, StepsEachTimeItIsMadeWith) {
  LavaLamp const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
