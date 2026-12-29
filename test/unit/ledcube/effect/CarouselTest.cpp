// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Carousel.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/CarouselFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that Carousel has the members a Player calls, of the types Animation.h
 * names, as the compiler checks.
 */
TEST_F(CarouselTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Carousel>::value,
                "Carousel is an animation a Player can play");
}

/*!
 * Test that the mast stands from the bottom to the roof, and the roof lies on
 * it, a ring as wide as the cube under a smaller disc, on each step of a round.
 */
TEST_F(CarouselTest, HasAMastAndARoof) {
  Carousel effect;
  Frame const start{SeenAfter<Carousel>(0u)};

  for (uint16_t step{0u}; step < 256u; step++) {
    Frame frame;
    effect.Draw(frame);
    for (uint8_t z{0u}; z < kLedsPerSide; z++) {
      EXPECT_EQ(CountLitAboutTheAxis(frame, z), 4u) << "step " << step;
    }
    EXPECT_EQ(CountInBoth(frame, start, 6u), CountLitInLayer(start, 6u));
    EXPECT_EQ(CountInBoth(frame, start, 7u), CountLitInLayer(start, 7u));
    effect.Step();
  }

  EXPECT_EQ(start.GetVoxel(0u, 3u, 6u), 1u);
  EXPECT_EQ(start.GetVoxel(0u, 3u, 7u), 0u);
  EXPECT_EQ(start.GetVoxel(1u, 3u, 7u), 1u);
}

/*!
 * Test that at step 16 two horses, of 4 voxels each, are at the top of their
 * leap, in the layers 3 and 4, and the two others on the floor; at step 48 the
 * same holds the other way round.
 */
TEST_F(CarouselTest, RaisesTwoHorsesWhileTwoSink) {
  Frame const early{SeenAfter<Carousel>(16u)};
  Frame const late{SeenAfter<Carousel>(48u)};

  EXPECT_EQ(LitBesideTheMast(early), "440440");
  EXPECT_EQ(LitBesideTheMast(late), "440440");
  EXPECT_NE(early.GetVoxelsX(0u, 0u), late.GetVoxelsX(0u, 0u));
}

/*!
 * Test that each of the four horses keeps its 4 voxels apart from the mast and
 * the others, on each step of a round: 16 voxels below the roof beside the
 * mast.
 */
TEST_F(CarouselTest, KeepsItsFourHorses) {
  Carousel effect;

  for (uint16_t step{0u}; step < 256u; step++) {
    Frame frame;
    effect.Draw(frame);
    uint8_t lit{0u};
    for (uint8_t z{0u}; z < 6u; z++) {
      lit = static_cast<uint8_t>(lit + CountLitInLayer(frame, z) - 4u);
    }
    EXPECT_EQ(lit, 16u) << "step " << step;
    effect.Step();
  }
}

/*!
 * Test that it turns: after 64 steps, a quarter of a round, a horse is where
 * the next one was but at another height, and after 128 each is where the one
 * opposite was, at its height.
 */
TEST_F(CarouselTest, TurnsItsHorsesAboutTheMast) {
  Frame const start{SeenAfter<Carousel>(8u)};

  EXPECT_NE(CountDiffering(start, SeenAfter<Carousel>(72u)), 0u);
  EXPECT_EQ(CountDiffering(start, SeenAfter<Carousel>(136u)), 0u);
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST_F(CarouselTest, IsNeverDone) {
  Carousel effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 30 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST_F(CarouselTest, DarkensWhatTheFrameHeld) {
  Carousel effect;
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
 * Test that a step takes 30 ms where it is made with no time of its own.
 */
TEST_F(CarouselTest, StepsEach30Milliseconds) {
  Carousel const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 30u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(CarouselTest, StepsEachTimeItIsMadeWith) {
  Carousel const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
