// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Candle.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "ledcube/effect/random.h"
#include "test/support/fixtures/unit/ledcube/effect/CandleFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that Candle has the members a Player calls, of the types Animation.h
 * names, as the compiler checks.
 */
TEST_F(CandleTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Candle>::value,
                "Candle is an animation a Player can play");
}

/*!
 * Test that it burns down by a layer each 64 steps, from 4 to 1, and is then
 * replaced by a new one.
 */
TEST_F(CandleTest, BurnsDownAndIsReplaced) {
  EXPECT_EQ(LayersOfTheCandle(SeenAfter<Candle>(0u)), 4u);
  EXPECT_EQ(LayersOfTheCandle(SeenAfter<Candle>(63u)), 4u);
  EXPECT_EQ(LayersOfTheCandle(SeenAfter<Candle>(64u)), 3u);
  EXPECT_EQ(LayersOfTheCandle(SeenAfter<Candle>(128u)), 2u);
  EXPECT_EQ(LayersOfTheCandle(SeenAfter<Candle>(255u)), 1u);
  EXPECT_EQ(LayersOfTheCandle(SeenAfter<Candle>(256u)), 4u);
}

/*!
 * Test that on each step the flame stands above it: a wick of a voxel, 2 x 2
 * voxels upright on it, a tip of a voxel 3 or 4 layers above the candle, and
 * nothing higher.
 */
TEST_F(CandleTest, BurnsWithAFlame) {
  Candle effect;

  for (uint16_t step{0u}; step < 1000u; step++) {
    Frame frame;
    effect.Draw(frame);
    uint8_t const wick{LayersOfTheCandle(frame)};
    auto const above{static_cast<uint8_t>(wick + 2u)};
    bool const is_tall{CountLitInLayer(frame, above) == 4u};
    auto const tip{static_cast<uint8_t>(is_tall ? (above + 1u) : above)};
    EXPECT_EQ(CountLitInLayer(frame, wick), 1u) << "step " << step;
    EXPECT_EQ(CountLitAboutTheAxis(frame, static_cast<uint8_t>(wick + 1u)), 4u);
    EXPECT_EQ(CountLitInLayer(frame, tip), 1u) << "step " << step;
    for (uint8_t z{static_cast<uint8_t>(tip + 1u)}; z < kLedsPerSide; z++) {
      EXPECT_EQ(CountLitInLayer(frame, z), 0u) << "step " << step;
    }
    effect.Step();
  }
}

/*!
 * Test that the flame flickers: over the 64 steps of a candle of 4 layers it is
 * tall, up to layer 7, on some and small on others, and its tip leans by a
 * voxel to either side along x and y, from 2 to 4.
 */
TEST_F(CandleTest, FlickersByChance) {
  SeedEffects(1u);
  Candle effect;
  Frame seen;
  uint8_t tall{0u};

  for (uint8_t step{0u}; step < 64u; step++) {
    Frame frame;
    effect.Draw(frame);
    AddLit(seen, frame);
    tall = static_cast<uint8_t>(tall + CountLitInLayer(frame, 7u));
    effect.Step();
  }

  EXPECT_GE(tall, 16u);
  EXPECT_LE(tall, 48u);
  EXPECT_EQ(LitAlongX(seen, 7u), 0x1Cu);
  EXPECT_EQ(LitAlongY(seen, 7u), 0x1Cu);
}

/*!
 * Test that the flame is still on some steps: on about two of three the picture
 * stays.
 */
TEST_F(CandleTest, FlickersOnSomeSteps) {
  SeedEffects(1u);
  Candle effect;
  uint16_t still{0u};

  for (uint16_t step{0u}; step < 1000u; step++) {
    Frame before;
    Frame after;
    effect.Draw(before);
    effect.Step();
    effect.Draw(after);
    still = static_cast<uint16_t>(
        still + ((CountDiffering(before, after) == 0u) ? 1u : 0u));
  }

  EXPECT_GE(still, 600u);
  EXPECT_LE(still, 760u);
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST_F(CandleTest, IsNeverDone) {
  Candle effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 30 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST_F(CandleTest, DarkensWhatTheFrameHeld) {
  Candle effect;
  StepBy(effect, 30u);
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
TEST_F(CandleTest, StepsEach60Milliseconds) {
  Candle const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 60u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(CandleTest, StepsEachTimeItIsMadeWith) {
  Candle const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
