// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Aquarium.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/AquariumFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that Aquarium has the members a Player calls, of the types Animation.h
 * names, as the compiler checks.
 */
TEST_F(AquariumTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Aquarium>::value,
                "Aquarium is an animation a Player can play");
}

/*!
 * Test that a fish on its way toward x 7 has its head there and its tail
 * behind, beaten toward y 0, with a fin on its back.
 */
TEST_F(AquariumTest, DrawsAFishThatLooksAhead) {
  internal::Fish const fish{{8u, 1}, {4u, 1}, 4u};
  Frame frame;

  internal::DrawFish(frame, fish, true);

  EXPECT_EQ(CountLit(frame), 4u);
  EXPECT_EQ(frame.GetVoxel(4u, 2u, 4u), 1u);
  EXPECT_EQ(frame.GetVoxel(3u, 2u, 4u), 1u);
  EXPECT_EQ(frame.GetVoxel(3u, 2u, 5u), 1u);
  EXPECT_EQ(frame.GetVoxel(2u, 1u, 4u), 1u);
}

/*!
 * Test that a fish on its way back looks toward x 0, its tail beaten toward y
 * 7.
 */
TEST_F(AquariumTest, DrawsAFishThatHasTurnedRound) {
  internal::Fish const fish{{8u, -1}, {4u, 1}, 4u};
  Frame frame;

  internal::DrawFish(frame, fish, false);

  EXPECT_EQ(CountLit(frame), 4u);
  EXPECT_EQ(frame.GetVoxel(2u, 2u, 4u), 1u);
  EXPECT_EQ(frame.GetVoxel(4u, 3u, 4u), 1u);
}

/*!
 * Test that it starts with two fish of four voxels and plants of eight, and the
 * first bubble on the ground at the first step.
 */
TEST_F(AquariumTest, StartsWithFishAndPlants) {
  Aquarium effect;
  Frame before;
  Frame first;

  effect.Draw(before);
  effect.Step();
  effect.Draw(first);

  EXPECT_EQ(CountLit(before), 16u);
  EXPECT_EQ(CountLitInLayer(before, 0u), 3u);
  EXPECT_EQ(CountLitInLayer(first, 0u), 4u);
}

/*!
 * Test that over 1000 steps each fish swims from glass to glass in its layer,
 * and no more than fish, plants and a bubble are lit at once.
 */
TEST_F(AquariumTest, LetsTheFishSwimFromGlassToGlass) {
  Aquarium effect;

  AquariumSeen const seen{WatchedFor(effect, 1000u)};

  EXPECT_EQ(seen.most_lit, 17u);
  EXPECT_GE(CountLitInLayer(seen.everywhere, 3u), 40u);
  EXPECT_GE(CountLitInLayer(seen.everywhere, 6u), 40u);
  EXPECT_NE(CountLitAtX(seen.everywhere, 0u), 0u);
  EXPECT_NE(CountLitAtX(seen.everywhere, 7u), 0u);
}

/*!
 * Test that a plant sways to both sides, its root still: the one at x 1, y 2 is
 * seen at x 0, 1 and 2 in layer 1 within 10 steps in which no bubble is there.
 */
TEST_F(AquariumTest, SwaysThePlants) {
  Aquarium effect;

  AquariumSeen const seen{WatchedFor(effect, 52u)};

  EXPECT_EQ(seen.everywhere.GetVoxel(0u, 2u, 1u), 1u);
  EXPECT_EQ(seen.everywhere.GetVoxel(1u, 2u, 1u), 1u);
  EXPECT_EQ(seen.everywhere.GetVoxel(2u, 2u, 1u), 1u);
}

/*!
 * Test that a bubble rises to the top layer, a layer in three steps, and
 * another follows from the ground.
 */
TEST_F(AquariumTest, LetsBubblesRise) {
  Aquarium effect;
  Frame risen;
  Frame next;

  StepBy(effect, 23u);
  effect.Draw(risen);
  StepBy(effect, 3u);
  effect.Draw(next);

  EXPECT_EQ(CountLitInLayer(risen, 0u), 3u);
  EXPECT_EQ(CountLit(risen), 17u);
  EXPECT_EQ(CountLitInLayer(next, 0u), 4u);
}

/*!
 * Test that each bubble keeps the same pace over 300 steps, past the 256 after
 * which the sway of the plants wraps around: it lies on the ground for three
 * steps, and the next one comes 25 steps after it, three for each layer and one
 * without a bubble.
 */
TEST_F(AquariumTest, KeepsThePaceOfTheBubbles) {
  constexpr uint16_t kStepsPerBubble{25u};
  constexpr uint16_t kStepsOnTheGround{3u};
  constexpr uint16_t kRoots{3u};
  Aquarium effect;

  for (uint16_t step{0u}; step < 300u; step++) {
    Frame frame;
    effect.Step();
    effect.Draw(frame);
    bool const on_the_ground{(step % kStepsPerBubble) < kStepsOnTheGround};
    EXPECT_EQ(CountLitInLayer(frame, 0u), kRoots + (on_the_ground ? 1u : 0u))
        << "step " << step;
  }
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST_F(AquariumTest, IsNeverDone) {
  Aquarium effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 50 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST_F(AquariumTest, DarkensWhatTheFrameHeld) {
  Aquarium effect;
  StepBy(effect, 50u);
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
TEST_F(AquariumTest, StepsEach60Milliseconds) {
  Aquarium const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 60u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(AquariumTest, StepsEachTimeItIsMadeWith) {
  Aquarium const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
