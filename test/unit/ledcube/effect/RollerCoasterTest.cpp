// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/RollerCoaster.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "ledcube/graphics/point.h"
#include "test/support/fixtures/unit/ledcube/effect/RollerCoasterFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that RollerCoaster has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST(RollerCoasterTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<RollerCoaster>::value,
                "RollerCoaster is an animation a Player can play");
}

/*!
 * Test that the track is closed and has no gap: from each of its 42 places to
 * the next, the last to the first, it is a voxel at most along each axis, and
 * never none.
 */
TEST(RollerCoasterTest, RunsOnATrackWithoutAGap) {
  for (uint8_t place{0u}; place < internal::kCoasterPlaces; place++) {
    EXPECT_EQ(FarthestToTheNext(place), 1u) << "place " << place;
  }
}

/*!
 * Test that the track passes no voxel twice, so that the loop is seen as one.
 */
TEST(RollerCoasterTest, CrossesItselfNowhere) {
  EXPECT_EQ(CountLit(WholeTrack()), internal::kCoasterPlaces);
}

/*!
 * Test that the chain draws the train up from the foot at the front to the
 * crest, a layer each voxel.
 */
TEST(RollerCoasterTest, ClimbsToTheTopAlongTheFront) {
  Voxel const foot{internal::OnTheCoaster(0u)};
  Voxel const crest{internal::OnTheCoaster(7u)};

  EXPECT_EQ(internal::PointOf(foot), (internal::Point{{0u, 0u, 0u}}));
  EXPECT_EQ(internal::PointOf(crest), (internal::Point{{0u, 7u, 7u}}));
}

/*!
 * Test that the train is slow on the chain and over the crest, 4 16ths of a
 * voxel a step, at its fastest at the bottom, 20, and in between at the top of
 * the loop, in layer 5.
 */
TEST(RollerCoasterTest, IsTheFasterTheFurtherDown) {
  EXPECT_EQ(internal::CoasterSpeedAt(0u), 4u);
  EXPECT_EQ(internal::CoasterSpeedAt(7u), 4u);
  EXPECT_EQ(internal::CoasterSpeedAt(8u), 4u);
  EXPECT_EQ(internal::CoasterSpeedAt(18u), 20u);
  EXPECT_EQ(internal::OnTheCoaster(26u).z, 5u);
  EXPECT_EQ(internal::CoasterSpeedAt(26u), 11u);
}

/*!
 * Test that it starts with the head of the train at the foot of the chain and
 * its cars behind, on the way round the last corner: six voxels in a row, two
 * of them sleepers, beside the other twelve.
 */
TEST(RollerCoasterTest, DrawsTheTrainOnTheSleepers) {
  RollerCoaster const effect;
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(CountLit(frame), 18u);
  EXPECT_EQ(frame.GetVoxel(0u, 0u, 0u), 1u);
  EXPECT_EQ(frame.GetVoxel(1u, 0u, 0u), 1u);
  EXPECT_EQ(frame.GetVoxel(5u, 0u, 1u), 1u);
}

/*!
 * Test that the train stays whole all the way: at each step of 200, some three
 * laps, 18 voxels are lit.
 */
TEST(RollerCoasterTest, KeepsTheTrainWhole) {
  RollerCoaster effect;

  for (uint8_t step{0u}; step < 200u; step++) {
    Frame frame;
    effect.Draw(frame);
    EXPECT_EQ(CountLit(frame), 18u) << "step " << step;
    effect.Step();
  }
}

/*!
 * Test that the train climbs a voxel in four steps and passes the whole track
 * in a lap of 55 to 70 steps, some 3 s.
 */
TEST(RollerCoasterTest, TakesSomeThreeSecondsForALap) {
  RollerCoaster climbing;
  RollerCoaster effect;
  Frame climbed;

  StepBy(climbing, 4u);
  climbing.Draw(climbed);
  uint16_t const steps{StepsOfALap(effect)};

  EXPECT_EQ(climbed.GetVoxel(0u, 1u, 1u), 1u);
  EXPECT_GE(steps, 55u);
  EXPECT_LE(steps, 70u);
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST(RollerCoasterTest, IsNeverDone) {
  RollerCoaster effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 20 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST(RollerCoasterTest, DarkensWhatTheFrameHeld) {
  RollerCoaster effect;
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
TEST(RollerCoasterTest, StepsEach50Milliseconds) {
  RollerCoaster const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 50u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST(RollerCoasterTest, StepsEachTimeItIsMadeWith) {
  RollerCoaster const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
