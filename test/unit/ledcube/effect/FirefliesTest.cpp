// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Fireflies.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/FirefliesFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that Fireflies has the members a Player calls, of the types Animation.h
 * names, as the compiler checks.
 */
TEST_F(FirefliesTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Fireflies>::value,
                "Fireflies is an animation a Player can play");
}

/*!
 * Test that a flash brings a firefly on by a part of its phase, two flashes by
 * two, rounded down; one that has just flashed not at all.
 */
TEST_F(FirefliesTest, FollowsTheFlashesItSees) {
  EXPECT_EQ(internal::Followed(160u, 1u, 16u), 170u);
  EXPECT_EQ(internal::Followed(160u, 2u, 16u), 180u);
  EXPECT_EQ(internal::Followed(15u, 1u, 16u), 15u);
  EXPECT_EQ(internal::Followed(0u, 24u, 16u), 0u);
}

/*!
 * Test that a firefly near its flash is brought to it, phase 240, and never
 * beyond, by all the flashes there can be as well.
 */
TEST_F(FirefliesTest, IsBroughtToItsFlashAndNotBeyond) {
  EXPECT_EQ(internal::Followed(224u, 1u, 16u), 238u);
  EXPECT_EQ(internal::Followed(226u, 1u, 16u), 240u);
  EXPECT_EQ(internal::Followed(240u, 24u, 16u), 240u);
}

/*!
 * Test that it is dark until its first step, which gives the fireflies their
 * places.
 */
TEST_F(FirefliesTest, StartsDark) {
  Fireflies const effect;
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(CountLit(frame), 0u);
}

/*!
 * Test that they flash each in its own time at first: in the first 48 steps,
 * the time of a flash to the next, some are lit, but never all.
 */
TEST_F(FirefliesTest, FlashEachInItsOwnTimeAtFirst) {
  Fireflies effect;

  uint16_t const most{MostLitOver(effect, 48u)};

  EXPECT_GT(most, 0u);
  EXPECT_LT(most, 24u);
}

/*!
 * Test that they come to flash all at once, each at a place of its own, from
 * each of 200 seeds, within 1000 steps, 40 s.
 */
TEST_F(FirefliesTest, ComeToFlashAllAtOnce) {
  EXPECT_LT(SlowestOfSeeds(200u), 1000u);
}

/*!
 * Test that a flash all at once is lit for four steps, and the next one follows
 * 48 steps after it, at other places.
 */
TEST_F(FirefliesTest, KeepTheBeatOnceTheyHaveIt) {
  Fireflies effect;
  Frame first;
  Frame fourth;
  Frame fifth;
  Frame next;

  StepUntilAllFlash(effect);
  effect.Draw(first);
  StepBy(effect, 3u);
  effect.Draw(fourth);
  effect.Step();
  effect.Draw(fifth);
  uint16_t const between{MostLitOver(effect, 43u)};
  effect.Step();
  effect.Draw(next);

  EXPECT_EQ(CountDiffering(first, fourth), 0u);
  EXPECT_EQ(CountLit(fifth), 0u);
  EXPECT_EQ(between, 0u);
  EXPECT_EQ(CountLit(next), 24u);
  EXPECT_NE(CountDiffering(first, next), 0u);
}

/*!
 * Test that they lose the beat after five flashes all at once: the fifth, 192
 * steps after the first, is lit whole, and 48 steps after it they are not.
 */
TEST_F(FirefliesTest, LoseTheBeatAfterFiveFlashes) {
  Fireflies effect;
  Frame fifth;

  StepUntilAllFlash(effect);
  StepBy(effect, 192u);
  effect.Draw(fifth);
  StepBy(effect, 4u);
  uint16_t const most_after{MostLitOver(effect, 48u)};

  EXPECT_EQ(CountLit(fifth), 24u);
  EXPECT_GT(most_after, 0u);
  EXPECT_LT(most_after, 24u);
}

/*!
 * Test that they find the beat again after they lost it.
 */
TEST_F(FirefliesTest, FindTheBeatAgain) {
  Fireflies effect;

  StepUntilAllFlash(effect);
  StepBy(effect, 196u);
  uint16_t const steps{StepUntilAllFlash(effect)};

  EXPECT_GT(steps, 48u);
  EXPECT_LT(steps, 1000u);
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST_F(FirefliesTest, IsNeverDone) {
  Fireflies effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that at a flash all at once it draws the same on a frame with every
 * voxel lit as on a dark one.
 */
TEST_F(FirefliesTest, DarkensWhatTheFrameHeld) {
  Fireflies effect;
  StepUntilAllFlash(effect);
  Frame dark;
  Frame lit;
  lit.SetVoxels();

  effect.Draw(dark);
  effect.Draw(lit);

  EXPECT_NE(CountLit(dark), 0u);
  EXPECT_EQ(CountDiffering(dark, lit), 0u);
}

/*!
 * Test that a step takes 40 ms where it is made with no time of its own.
 */
TEST_F(FirefliesTest, StepsEach40Milliseconds) {
  Fireflies const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 40u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(FirefliesTest, StepsEachTimeItIsMadeWith) {
  Fireflies const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
