// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Tornado.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/TornadoFixture.h"
#include "test/support/frames.h"

namespace ledcube {
namespace {

/*!
 * Test that it has, where the compiler checks it, the members a Player calls,
 * of the types Animation.h names.
 */
TEST(TornadoTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Tornado>::kValue,
                "Tornado is an animation a Player can play");
}

/*!
 * Test that the funnel stands on a single voxel of the bottom layer, (4, 4),
 * where its four strands meet.
 */
TEST(TornadoTest, StandsOnAPointInTheMiddleOfTheBottom) {
  Tornado const tornado;
  Frame frame;

  tornado.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsX(4, 0), 0x10u);
  EXPECT_EQ(frame.GetVoxelsX(3, 0), 0x00u);
  EXPECT_EQ(frame.GetVoxelsX(5, 0), 0x00u);
}

/*!
 * Test that layer 4, where a strand lies along each axis before a step, has
 * its four voxels 2 from the middle: (2, 4), (6, 4), (4, 2) and (4, 6).
 */
TEST(TornadoTest, WidensToARadiusOfHalfTheLayer) {
  Tornado const tornado;
  Frame frame;

  tornado.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsX(4, 4), 0x44u);
  EXPECT_EQ(frame.GetVoxelsY(4, 4), 0x44u);
}

/*!
 * Test that of a frame lit in full a voxel at the bottom and four in each of
 * the 7 layers above stay lit, 29, where no two strands meet before a step.
 */
TEST(TornadoTest, LightsFourVoxelsALayerAboveTheBottom) {
  Tornado const tornado;
  Frame frame;
  frame.SetVoxels();

  tornado.Draw(frame);

  EXPECT_EQ(CountLit(frame), 29u);
}

/*!
 * Test that layer 5, a sixteenth of a turn on from layer 4, is twisted
 * counterclockwise from x towards y: (3, 6) is lit, not (4, 6), where a twist
 * the other way would lie.
 */
TEST(TornadoTest, TwistsASixteenthOfATurnALayerCounterclockwise) {
  Tornado const tornado;
  Frame frame;

  tornado.Draw(frame);

  EXPECT_EQ(frame.GetVoxel(3, 6, 5), 1u);
  EXPECT_EQ(frame.GetVoxel(4, 6, 5), 0u);
}

/*!
 * Test that 2 steps, a sixteenth of a turn, bring the strands of the top
 * layer, a sixteenth short of the axes before, onto the axes, where the
 * funnel reaches the middle of each face.
 */
TEST(TornadoTest, TurnsASixteenthIn2StepsAndReachesTheFacesAtTheTop) {
  Tornado tornado;
  StepBy(tornado, 2u);
  Frame frame;

  tornado.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsX(4, 7), 0x81u);
  EXPECT_EQ(frame.GetVoxelsY(4, 7), 0x81u);
}

/*!
 * Test that a step turns the funnel counterclockwise: the strand of the top
 * layer at (7, 2) moves to (7, 3), not to (6, 2), where a turn the other way
 * would bring it.
 */
TEST(TornadoTest, TurnsCounterclockwise) {
  Tornado tornado;
  Frame frame;
  tornado.Draw(frame);
  ASSERT_EQ(frame.GetVoxel(7, 2, 7), 1u);

  tornado.Step();
  tornado.Draw(frame);

  EXPECT_EQ(frame.GetVoxel(7, 3, 7), 1u);
  EXPECT_EQ(frame.GetVoxel(6, 2, 7), 0u);
}

/*!
 * Test that 32 steps, a whole turn, wrap the angle round to the frame before
 * the first step, so that the funnel turns on past it.
 */
TEST(TornadoTest, TurnsOnceIn32StepsAndOnPastTheTurn) {
  Tornado const start;
  Frame before;
  start.Draw(before);
  Tornado tornado;
  StepBy(tornado, 32u);
  Frame frame;

  tornado.Draw(frame);

  EXPECT_EQ(CountDiffering(before, frame), 0u);
}

/*!
 * Test that a tornado turns on and on, never done: its end is the Playlist's
 * seconds.
 */
TEST(TornadoTest, IsNeverDone) {
  static_assert(!Tornado::IsDone(), "a tornado turns on");
  EXPECT_FALSE(Tornado::IsDone());
}

/*!
 * Test that a step takes 30 ms where it is made with no time of its own.
 */
TEST(TornadoTest, StepsEach30Milliseconds) {
  Tornado const effect{};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 30u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST(TornadoTest, StepsEachTimeItIsMadeWith) {
  Tornado const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
