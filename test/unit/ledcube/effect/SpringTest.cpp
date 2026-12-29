// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Spring.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/SpringFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that Spring has the members a Player calls, of the types Animation.h
 * names, as the compiler checks.
 */
TEST_F(SpringTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Spring>::value,
                "Spring is an animation a Player can play");
}

/*!
 * Test that it starts squeezed into 3 layers, and at step 16 has sprung up to
 * the top of the cube, a voxel of its wire in each layer.
 */
TEST_F(SpringTest, SpringsUpOnceItIsLetGo) {
  EXPECT_EQ(LitLayers(SeenAfter<Spring>(0u)), 0x07u);
  EXPECT_EQ(LitLayers(SeenAfter<Spring>(16u)), 0xFFu);
}

/*!
 * Test that it swings ever less: at the middle of each of its 5 swings, 32
 * steps apart, it is no higher than at the one before, and lower in the end.
 */
TEST_F(SpringTest, SwingsEverLess) {
  Spring effect;
  StepBy(effect, 16u);
  uint8_t highest{0xFFu};

  for (uint8_t swing{0u}; swing < 5u; swing++) {
    Frame frame;
    effect.Draw(frame);
    EXPECT_LE(LitLayers(frame), highest) << "swing " << int{swing};
    highest = LitLayers(frame);
    StepBy(effect, 32u);
  }

  EXPECT_LT(highest, 0xFFu);
}

/*!
 * Test that it rests at 6 layers at step 160, is squeezed lower and lower over
 * the next 32 steps, and then starts anew.
 */
TEST_F(SpringTest, IsSqueezedAgain) {
  Spring effect;
  StepBy(effect, 160u);
  uint8_t height{0x3Fu};

  for (uint8_t step{160u}; step < 192u; step++) {
    Frame frame;
    effect.Draw(frame);
    EXPECT_LE(LitLayers(frame), height) << "step " << int{step};
    height = LitLayers(frame);
    effect.Step();
  }

  Frame anew;
  effect.Draw(anew);
  EXPECT_EQ(LitLayers(SeenAfter<Spring>(160u)), 0x3Fu);
  EXPECT_EQ(CountDiffering(anew, SeenAfter<Spring>(0u)), 0u);
}

/*!
 * Test that it is squeezed bit by bit: half way, at step 176, it is 4 layers
 * high, between the 6 at rest and the 3 at its lowest.
 */
TEST_F(SpringTest, IsSqueezedBitByBit) {
  EXPECT_EQ(LitLayers(SeenAfter<Spring>(176u)), 0x0Fu);
  EXPECT_EQ(LitLayers(SeenAfter<Spring>(191u)), 0x07u);
}

/*!
 * Test that its wire winds round three times without a gap: at step 16 each of
 * the 28 columns of its circle holds at least 3 voxels.
 */
TEST_F(SpringTest, WindsRoundThreeTimes) {
  Frame const high{SeenAfter<Spring>(16u)};

  EXPECT_EQ(CountColumnsLighting(high, 1u, 8u), 28u);
  EXPECT_EQ(CountColumnsLighting(high, 3u, 8u), 28u);
}

/*!
 * Test that it is a coil about the axis: no voxel lit there on any step of a
 * round.
 */
TEST_F(SpringTest, IsHollow) {
  Spring effect;

  for (uint8_t step{0u}; step < 192u; step++) {
    Frame frame;
    effect.Draw(frame);
    for (uint8_t z{0u}; z < kLedsPerSide; z++) {
      EXPECT_EQ(CountLitAboutTheAxis(frame, z), 0u) << "step " << int{step};
    }
    effect.Step();
  }
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST_F(SpringTest, IsNeverDone) {
  Spring effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 40 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST_F(SpringTest, DarkensWhatTheFrameHeld) {
  Spring effect;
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
 * Test that a step takes 30 ms where it is made with no time of its own.
 */
TEST_F(SpringTest, StepsEach30Milliseconds) {
  Spring const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 30u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(SpringTest, StepsEachTimeItIsMadeWith) {
  Spring const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
