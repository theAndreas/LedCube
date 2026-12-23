// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Bubbles.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/BubblesFixture.h"
#include "test/support/frames.h"

namespace ledcube {
namespace {

/*!
 * Test that a bubble rises a layer a step, in its place where it does not
 * wobble.
 */
TEST(BubbleTest, RisesALayer) {
  internal::Bubble const risen{
      internal::Risen({CornerOf(2u, 3u), 4}, internal::Wobble::kNone)};

  EXPECT_EQ(risen.corner, CornerOf(2u, 3u));
  EXPECT_EQ(risen.layer, 5);
}

/*!
 * Test that a bubble that wobbles rises a layer and moves a voxel aside, in
 * each of the four ways.
 */
TEST(BubbleTest, WobblesAVoxelAside) {
  internal::Bubble const bubble{CornerOf(3u, 3u), 2};

  internal::Bubble const plus_x{
      internal::Risen(bubble, internal::Wobble::kPlusX)};
  internal::Bubble const minus_x{
      internal::Risen(bubble, internal::Wobble::kMinusX)};
  internal::Bubble const plus_y{
      internal::Risen(bubble, internal::Wobble::kPlusY)};
  internal::Bubble const minus_y{
      internal::Risen(bubble, internal::Wobble::kMinusY)};

  EXPECT_EQ(plus_x.corner, CornerOf(4u, 3u));
  EXPECT_EQ(minus_x.corner, CornerOf(2u, 3u));
  EXPECT_EQ(plus_y.corner, CornerOf(3u, 4u));
  EXPECT_EQ(minus_y.corner, CornerOf(3u, 2u));
  EXPECT_EQ(plus_x.layer, 3);
}

/*!
 * Test that a bubble a voxel from a wall wobbles up to it, in each of the
 * four ways: its corner from 5 to 6 and from 1 to 0.
 */
TEST(BubbleTest, WobblesUpToTheWall) {
  internal::Bubble const to_plus_x{
      internal::Risen({CornerOf(5u, 2u), 2}, internal::Wobble::kPlusX)};
  internal::Bubble const to_minus_x{
      internal::Risen({CornerOf(1u, 2u), 2}, internal::Wobble::kMinusX)};
  internal::Bubble const to_plus_y{
      internal::Risen({CornerOf(2u, 5u), 2}, internal::Wobble::kPlusY)};
  internal::Bubble const to_minus_y{
      internal::Risen({CornerOf(2u, 1u), 2}, internal::Wobble::kMinusY)};

  EXPECT_EQ(to_plus_x.corner, CornerOf(6u, 2u));
  EXPECT_EQ(to_minus_x.corner, CornerOf(0u, 2u));
  EXPECT_EQ(to_plus_y.corner, CornerOf(2u, 6u));
  EXPECT_EQ(to_minus_y.corner, CornerOf(2u, 0u));
}

/*!
 * Test that a bubble at a wall rises straight where it would wobble through
 * the wall: its corner at 6, as its far side lies at 7, or at 0.
 */
TEST(BubbleTest, RisesStraightAtTheWall) {
  internal::Bubble const at_plus_x{
      internal::Risen({CornerOf(6u, 2u), 2}, internal::Wobble::kPlusX)};
  internal::Bubble const at_minus_x{
      internal::Risen({CornerOf(0u, 2u), 2}, internal::Wobble::kMinusX)};
  internal::Bubble const at_plus_y{
      internal::Risen({CornerOf(2u, 6u), 2}, internal::Wobble::kPlusY)};
  internal::Bubble const at_minus_y{
      internal::Risen({CornerOf(2u, 0u), 2}, internal::Wobble::kMinusY)};

  EXPECT_EQ(at_plus_x.corner, CornerOf(6u, 2u));
  EXPECT_EQ(at_minus_x.corner, CornerOf(0u, 2u));
  EXPECT_EQ(at_plus_y.corner, CornerOf(2u, 6u));
  EXPECT_EQ(at_minus_y.corner, CornerOf(2u, 0u));
}

/*!
 * Test that a bubble whose upper half is in the top layer rises on, so that
 * its lower half shows there alone, rather than coming anew.
 */
TEST(BubbleTest, RisesUntilOnlyItsLowerHalfShows) {
  internal::Bubble const risen{
      internal::Risen({CornerOf(2u, 3u), 6}, internal::Wobble::kNone)};

  EXPECT_EQ(risen.corner, CornerOf(2u, 3u));
  EXPECT_EQ(risen.layer, 7);
}

/*!
 * Test that a bubble that rises out of the top comes anew below a place of
 * chance, hidden for 1 to 8 steps: risen out 1000 times, it takes each of
 * the 49 corners and each of the layers -2 to -9.
 */
TEST_F(BubblesTest, ComesAnewOnceRisenOut) {
  BubblesAnew const anew{BubblesRisenOut(1000u)};

  EXPECT_EQ(anew.corners, 0x007F7F7F7F7F7F7Fu);
  EXPECT_EQ(anew.layers_below, 0xFFu);
}

/*!
 * Test that of 1000 bubbles that come anew, the corners take each of the 49
 * of x and y 0 to 6 and no other, and the layers each of -2 to -9, so that a
 * bubble shows 1 to 8 steps after it came anew.
 */
TEST_F(BubblesTest, ComesAnewBelowAPlaceOfChance) {
  BubblesAnew const anew{BubblesComingAnew(1000u)};

  EXPECT_EQ(anew.corners, 0x007F7F7F7F7F7F7Fu);
  EXPECT_EQ(anew.layers_below, 0xFFu);
}

/*!
 * Test that of 3000 wobbles of chance, some two in three are none and each
 * of the four ways comes some one in twelve.
 */
TEST_F(BubblesTest, WobblesAtOneStepInThree) {
  Wobbles const wobbles{DrawingWobbles(3000u)};

  EXPECT_GT(wobbles.none, 1850u);
  EXPECT_LT(wobbles.none, 2150u);
  EXPECT_GT(wobbles.plus_x, 180u);
  EXPECT_GT(wobbles.minus_x, 180u);
  EXPECT_GT(wobbles.plus_y, 180u);
  EXPECT_GT(wobbles.minus_y, 180u);
}

/*!
 * Test that a bubble in the cube lights its 2 x 2 x 2 voxels, its corner at
 * x 2 and y 3, its lower half in layer 4.
 */
TEST(BubbleTest, LightsItsEightVoxels) {
  Frame frame;

  internal::DrawBubble({CornerOf(2u, 3u), 4}, frame);

  EXPECT_EQ(CountLit(frame), 8u);
  EXPECT_EQ(LitLayers(frame), 0x30u);
  EXPECT_EQ(frame.GetVoxelsX(3u, 4u), 0x0Cu);
  EXPECT_EQ(frame.GetVoxelsX(4u, 5u), 0x0Cu);
}

/*!
 * Test that a bubble coming up shows its upper half in the bottom layer,
 * and one rising out its lower half in the top layer.
 */
TEST(BubbleTest, ShowsHalfOfItAtTheBottomAndTheTop) {
  Frame coming_up;
  Frame rising_out;

  internal::DrawBubble({CornerOf(0u, 0u), -1}, coming_up);
  internal::DrawBubble({CornerOf(6u, 6u), 7}, rising_out);

  EXPECT_EQ(CountLit(coming_up), 4u);
  EXPECT_EQ(LitLayers(coming_up), 0x01u);
  EXPECT_EQ(CountLit(rising_out), 4u);
  EXPECT_EQ(LitLayers(rising_out), 0x80u);
}

/*!
 * Test that a bubble waiting below the cube lights nothing.
 */
TEST(BubbleTest, ShowsNothingBelowTheCube) {
  Frame frame;

  internal::DrawBubble({CornerOf(3u, 3u), -2}, frame);

  EXPECT_EQ(CountLit(frame), 0u);
}

/*!
 * Test that Bubbles has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST_F(BubblesTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Bubbles>::kValue,
                "Bubbles is an animation a Player can play");
}

/*!
 * Test that a frame lit in full is dark before the first step, which puts
 * the bubbles below the cube.
 */
TEST_F(BubblesTest, ShowsNothingAtFirst) {
  Bubbles const bubbles;
  Frame frame;
  frame.SetVoxels();

  bubbles.Draw(frame);

  EXPECT_EQ(CountLit(frame), 0u);
}

/*!
 * Test that the first step shows nothing yet, as each bubble waits below the
 * cube, and the ninth shows a bubble, as each has come up by then.
 */
TEST_F(BubblesTest, ComesUpWithinTheFirstSteps) {
  Bubbles bubbles;
  Frame first;
  Frame ninth;

  bubbles.Step();
  bubbles.Draw(first);
  StepBy(bubbles, 8u);
  bubbles.Draw(ninth);

  EXPECT_EQ(CountLit(first), 0u);
  EXPECT_GT(CountLit(ninth), 0u);
}

/*!
 * Test that with each of 100 seeds the first step shows nothing, as it only
 * puts the bubbles below the cube, however short their wait.
 */
TEST_F(BubblesTest, ShowsNothingAtTheFirstStepWhateverTheSeed) {
  uint16_t const showing{SeedsShowingAtTheFirstStep(100u)};

  EXPECT_EQ(showing, 0u);
}

/*!
 * Test that over 500 steps the bubbles light each layer, as they rise
 * through the cube.
 */
TEST_F(BubblesTest, RisesThroughTheCube) {
  Bubbles bubbles;

  BubblesShown const shown{BubblesShownOver(bubbles, 500u)};

  EXPECT_EQ(shown.layers, 0xFFu);
}

/*!
 * Test that there are four bubbles: over 2000 steps the most voxels lit at a
 * step are 32, four bubbles of 8 all in the cube and apart.
 */
TEST_F(BubblesTest, ShowsFourBubbles) {
  Bubbles bubbles;

  BubblesShown const shown{BubblesShownOver(bubbles, 2000u)};

  EXPECT_EQ(shown.most_lit, 32u);
}

/*!
 * Test that the bubbles wobble as they rise: over 300 steps, at some a step
 * shows other than what the step before showed a layer higher, and at most
 * not, as a bubble wobbles at one step in three.
 */
TEST_F(BubblesTest, WobblesTheBubblesAsTheyRise) {
  Bubbles bubbles;

  uint16_t const wobbled{StepsWobbledOver(bubbles, 300u)};

  EXPECT_GT(wobbled, 30u);
  EXPECT_LT(wobbled, 270u);
}

/*!
 * Test that the bubbles are never done, also where the compiler asks.
 */
TEST_F(BubblesTest, IsNeverDone) {
  static_assert(!Bubbles::IsDone(), "never done");
  EXPECT_FALSE(Bubbles::IsDone());
}

/*!
 * Test that a step takes 100 ms where it is made with no time of its own.
 */
TEST_F(BubblesTest, StepsEach100Milliseconds) {
  Bubbles const effect{};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 100u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(BubblesTest, StepsEachTimeItIsMadeWith) {
  Bubbles const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
