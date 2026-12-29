// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Kite.h"

#include <gtest/gtest.h>
#include <stdint.h>
#include <utl/bit.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/KiteFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that Kite has the members a Player calls, of the types Animation.h
 * names, as the compiler checks.
 */
TEST_F(KiteTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Kite>::value,
                "Kite is an animation a Player can play");
}

/*!
 * Test that on each step of a round the kite is whole: its 5 rows of 1, 3, 5, 3
 * and 1 voxels, the widest in the layer of its middle, 4 or 5.
 */
TEST_F(KiteTest, IsASquareOnItsTip) {
  Kite effect;

  for (uint8_t step{0u}; step < 128u; step++) {
    Frame frame;
    effect.Draw(frame);
    uint8_t const middle{LayerOfTheMiddle(frame)};
    ASSERT_GE(middle, 4u) << "step " << int{step};
    ASSERT_LE(middle, 5u) << "step " << int{step};
    EXPECT_EQ(CountLitInLayer(frame, static_cast<uint8_t>(middle + 1u)), 3u);
    EXPECT_EQ(CountLitInLayer(frame, static_cast<uint8_t>(middle + 2u)), 1u);
    EXPECT_GE(CountLitInLayer(frame, static_cast<uint8_t>(middle - 1u)), 3u);
    EXPECT_GE(CountLitInLayer(frame, static_cast<uint8_t>(middle - 2u)), 1u);
    effect.Step();
  }
}

/*!
 * Test that it flies a figure of eight: its tip at the top is in the middle, y
 * 4, at the start, then to one side, high after 16 steps and low after 48, and
 * to the other, high after 80 and low after 112.
 */
TEST_F(KiteTest, FliesAFigureOfEight) {
  EXPECT_EQ(PlaceOfTheTip(SeenAfter<Kite>(0u)), "y4 z6");
  EXPECT_EQ(PlaceOfTheTip(SeenAfter<Kite>(16u)), "y5 z7");
  EXPECT_EQ(PlaceOfTheTip(SeenAfter<Kite>(48u)), "y5 z6");
  EXPECT_EQ(PlaceOfTheTip(SeenAfter<Kite>(80u)), "y2 z7");
  EXPECT_EQ(PlaceOfTheTip(SeenAfter<Kite>(112u)), "y2 z6");
  EXPECT_EQ(PlaceOfTheTip(SeenAfter<Kite>(128u)), "y4 z6");
}

/*!
 * Test that the string runs from the floor at x 0 and y 3 on: a voxel at each x
 * up to the kite, on each step.
 */
TEST_F(KiteTest, HangsOnItsString) {
  Kite effect;

  for (uint8_t step{0u}; step < 128u; step++) {
    Frame frame;
    effect.Draw(frame);
    EXPECT_NE(frame.GetVoxel(0u, 3u, 0u), 0u) << "step " << int{step};
    for (uint8_t x{0u}; x < 4u; x++) {
      EXPECT_EQ(CountLitAtX(frame, x), 1u) << "step " << int{step};
    }
    effect.Step();
  }
}

/*!
 * Test that the tail hangs below the lower tip, a voxel a layer, a voxel aside
 * of it at the most, and waves while the kite is where it was: from step 2
 * to 3.
 */
TEST_F(KiteTest, WavesItsTail) {
  Frame const before{SeenAfter<Kite>(2u)};
  Frame const after{SeenAfter<Kite>(3u)};

  EXPECT_NE(TailAt(before, 1u), 0u);
  EXPECT_NE(TailAt(before, 0u), 0u);
  EXPECT_EQ(utl::Bit<uint8_t>::ReadBitGroup(TailAt(before, 1u), 0xC7u), 0u);
  EXPECT_EQ(utl::Bit<uint8_t>::ReadBitGroup(TailAt(before, 0u), 0xC7u), 0u);
  EXPECT_EQ(PlaceOfTheTip(after), PlaceOfTheTip(before));
  EXPECT_NE(TailAt(after, 1u), TailAt(before, 1u));
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST_F(KiteTest, IsNeverDone) {
  Kite effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 20 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST_F(KiteTest, DarkensWhatTheFrameHeld) {
  Kite effect;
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
TEST_F(KiteTest, StepsEach50Milliseconds) {
  Kite const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 50u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(KiteTest, StepsEachTimeItIsMadeWith) {
  Kite const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
