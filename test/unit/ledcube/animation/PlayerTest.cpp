// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/animation/Player.h"

#include <Utl.h>
#include <gtest/gtest.h>
#include <stdint.h>
#include <utl/status.h>
#include <utl/variant.h>

#include "ledcube/Error.h"
#include "ledcube/Frame.h"
#include "test/support/fakes/CubeFake.h"
#include "test/support/fixtures/unit/ledcube/animation/PlayerFixture.h"

namespace ledcube {
namespace {

// Tests an Update() before any Start(), which is Ok and marks no frame.
TEST(PlayerTest, DrawsNothingBeforeAnAnimationStarts) {
  TestPlayer player;
  CubeFake cube;

  EXPECT_EQ(player.Update(cube, 100u), utl::Status::Ok());

  EXPECT_EQ(cube.frames_marked, 0u);
}

// Tests a FixedRow of 0x81, the ends of the row, drawn and marked at the first
// Update().
TEST(PlayerTest, DrawsTheAnimationItStarted) {
  TestPlayer player;
  CubeFake cube;
  player.Start<FixedRow>(uint8_t{0x81u});

  EXPECT_EQ(player.Update(cube, 100u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0x81u);
  EXPECT_EQ(cube.frames_marked, 1u);
}

// Tests the first Update() after Start(), which only sets when the steps
// count from.
TEST(PlayerTest, MakesNoStepOnTheFirstUpdate) {
  TestPlayer player;
  CubeFake cube;
  player.Start<Steps>();

  EXPECT_EQ(player.Update(cube, 1000u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0u);
}

// Tests an Update() 9 ms after the first, 1 ms short of a step of 10 ms.
TEST(PlayerTest, HoldsAStepUntilItsTimeHasPassed) {
  TestPlayer player;
  CubeFake cube;
  player.Start<Steps>();
  ASSERT_EQ(player.Update(cube, 1000u), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(player, cube, 1009u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0u);
}

// Tests an Update() 10 ms after the first, a step of 10 ms exactly.
TEST(PlayerTest, StepsOnceItsTimeHasPassed) {
  TestPlayer player;
  CubeFake cube;
  player.Start<Steps>();
  ASSERT_EQ(player.Update(cube, 1000u), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(player, cube, 1010u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 1u);
}

// Tests an Update() 35 ms after the first, with three steps due: it makes
// one, so that the animation slows rather than jumps.
TEST(PlayerTest, MakesOneStepAnUpdateHoweverLateItComes) {
  TestPlayer player;
  CubeFake cube;
  player.Start<Steps>();
  ASSERT_EQ(player.Update(cube, 1000u), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(player, cube, 1035u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 1u);
}

/*
 * Tests the step after an Update() with more than one due: it drops those it
 * missed and counts the next from the late Update().
 * - At 1035 ms it makes one step; the next is due at 1045, not at 1040.
 * - At 1044 ms it makes none.
 */
TEST(PlayerTest, CountsTheNextStepFromAnUpdateMoreThanAStepLate) {
  TestPlayer player;
  CubeFake cube;
  player.Start<Steps>();
  ASSERT_EQ(player.Update(cube, 1000u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(player, cube, 1035u), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(player, cube, 1044u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 1u);
}

/*
 * Tests an Update() two steps late exactly, the edge of more than a step.
 * - At 1020 ms the steps of 1010 and 1020 are due: it makes one.
 * - At 1029 ms it makes none, as the next counts from 1020, due at 1030.
 */
TEST(PlayerTest, CountsTheNextStepFromAnUpdateAtWhichTwoAreDue) {
  TestPlayer player;
  CubeFake cube;
  player.Start<Steps>();
  ASSERT_EQ(player.Update(cube, 1000u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(player, cube, 1020u), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(player, cube, 1029u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 1u);
}

/*
 * Tests an Update() less than a step late, after which the steps keep their
 * time.
 * - At 1013 ms it makes the step due at 1010.
 * - At 1020 ms it makes the next, due at 1020, not at 1023.
 */
TEST(PlayerTest, KeepsTheTimeOfTheStepsAfterAnUpdateLessThanAStepLate) {
  TestPlayer player;
  CubeFake cube;
  player.Start<Steps>();
  ASSERT_EQ(player.Update(cube, 1000u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(player, cube, 1013u), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(player, cube, 1020u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 2u);
}

// Tests a step of 10 ms from 6 ms before the clock overflows to 4 ms after,
// counted as a difference.
TEST(PlayerTest, CountsTheTimeAcrossTheOverflowOfTheClock) {
  TestPlayer player;
  CubeFake cube;
  player.Start<Steps>();
  ASSERT_EQ(player.Update(cube, 0xFFFFFFFAu), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(player, cube, 0x00000004u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 1u);
}

// Tests an animation of 0 ms a step, updated three times at once: the first
// Update() sets the time, each of the other two makes a step.
TEST(PlayerTest, StepsAtEachUpdateWithoutATimeToAStep) {
  TestPlayer player;
  CubeFake cube;
  player.Start<EachUpdate>();
  ASSERT_EQ(player.Update(cube, 100u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(player, cube, 100u), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(player, cube, 100u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 2u);
}

// Tests an Update() a step after ThreeSteps made its 3 steps and is done.
TEST(PlayerTest, MakesNoStepOnceTheAnimationIsDone) {
  TestPlayer player;
  CubeFake cube;
  player.Start<ThreeSteps>();
  ASSERT_EQ(player.Update(cube, 0u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(player, cube, 10u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(player, cube, 20u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(player, cube, 30u), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(player, cube, 40u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 3u);
}

// Tests IsDone() right after the step that makes ThreeSteps done, its third.
TEST(PlayerTest, ReportsAnAnimationThatIsDone) {
  TestPlayer player;
  CubeFake cube;
  player.Start<ThreeSteps>();
  ASSERT_EQ(player.Update(cube, 0u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(player, cube, 10u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(player, cube, 20u), utl::Status::Ok());

  ASSERT_EQ(UpdateShown(player, cube, 30u), utl::Status::Ok());

  EXPECT_TRUE(player.IsDone());
}

// Tests IsDone() after the second step of ThreeSteps, one short of done.
TEST(PlayerTest, ReportsAnAnimationThatIsNotDone) {
  TestPlayer player;
  CubeFake cube;
  player.Start<ThreeSteps>();
  ASSERT_EQ(player.Update(cube, 0u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(player, cube, 10u), utl::Status::Ok());

  ASSERT_EQ(UpdateShown(player, cube, 20u), utl::Status::Ok());

  EXPECT_FALSE(player.IsDone());
}

// Tests a Player never started, which has nothing left to play.
TEST(PlayerTest, ReportsDoneWhileItPlaysNone) {
  TestPlayer const player;

  EXPECT_TRUE(player.IsDone());
}

/*
 * Tests a Start() while one plays, which starts the time of the steps anew.
 * - At 1050 ms the first Update() after it makes no step.
 * - At 1059 ms it makes none, as the steps count from 1050.
 */
TEST(PlayerTest, StartsTheTimeAgainOnAStart) {
  TestPlayer player;
  CubeFake cube;
  player.Start<Steps>();
  ASSERT_EQ(player.Update(cube, 1000u), utl::Status::Ok());
  player.Start<Steps>();
  ASSERT_EQ(UpdateShown(player, cube, 1050u), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(player, cube, 1059u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0u);
}

// Tests a Start() of the type it plays, after a step: the animation is made
// anew, its steps back at 0.
TEST(PlayerTest, MakesTheAnimationAnewOnAStart) {
  TestPlayer player;
  CubeFake cube;
  player.Start<Steps>();
  ASSERT_EQ(player.Update(cube, 100u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(player, cube, 110u), utl::Status::Ok());
  player.Start<Steps>();

  EXPECT_EQ(UpdateShown(player, cube, 115u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0u);
}

// Tests a Start() of another animation while one plays, whose row shows at
// the next Update().
TEST(PlayerTest, SwitchesToTheAnimationStartedNext) {
  TestPlayer player;
  CubeFake cube;
  player.Start<Steps>();
  ASSERT_EQ(player.Update(cube, 1005u), utl::Status::Ok());
  player.Start<FixedRow>(uint8_t{0xFFu});

  EXPECT_EQ(UpdateShown(player, cube, 1010u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0xFFu);
}

// Tests an Update() after Stop(), which marks no frame beyond the first.
TEST(PlayerTest, DrawsNothingAfterAStop) {
  TestPlayer player;
  CubeFake cube;
  player.Start<FixedRow>(uint8_t{0x81u});
  ASSERT_EQ(player.Update(cube, 100u), utl::Status::Ok());
  player.Stop();

  EXPECT_EQ(UpdateShown(player, cube, 110u), utl::Status::Ok());

  EXPECT_EQ(cube.frames_marked, 1u);
}

// Tests a Start() after Stop(), whose animation draws at the next Update().
TEST(PlayerTest, DrawsAgainOnAStartAfterAStop) {
  TestPlayer player;
  CubeFake cube;
  player.Start<FixedRow>(uint8_t{0x81u});
  ASSERT_EQ(player.Update(cube, 100u), utl::Status::Ok());
  player.Stop();
  player.Start<FixedRow>(uint8_t{0x18u});

  EXPECT_EQ(UpdateShown(player, cube, 110u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0x18u);
}

// Tests a Stop() before any Start(), which leaves it playing none.
TEST(PlayerTest, DrawsNothingOnAStopBeforeAStart) {
  TestPlayer player;
  CubeFake cube;
  player.Stop();

  EXPECT_EQ(player.Update(cube, 100u), utl::Status::Ok());

  EXPECT_EQ(cube.frames_marked, 0u);
}

// Tests a cube whose frame drawn before waits: kWrongState, and nothing
// drawn or marked.
TEST(PlayerTest, ReportsAFrameThatWaitsToBeShown) {
  TestPlayer player;
  CubeFake cube;
  cube.waiting = true;
  player.Start<FixedRow>(uint8_t{0x81u});

  EXPECT_EQ(player.Update(cube, 100u), Error::kWrongState);

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0u);
  EXPECT_EQ(cube.frames_marked, 0u);
}

/*
 * Tests that the animation steps while the frame drawn before waits, so that
 * its time goes on.
 * - At 110 ms, the frame waiting, it makes the step and draws none.
 * - At 115 ms, the frame shown, it draws that step and makes no other.
 */
TEST(PlayerTest, StepsWhileAFrameWaitsToBeShown) {
  TestPlayer player;
  CubeFake cube;
  player.Start<Steps>();
  ASSERT_EQ(player.Update(cube, 100u), utl::Status::Ok());
  ASSERT_EQ(player.Update(cube, 110u), Error::kWrongState);

  EXPECT_EQ(UpdateShown(player, cube, 115u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 1u);
}

// Tests a cube that does not run, whose SetNextFrameReady() refuses the
// frame.
TEST(PlayerTest, ReportsACubeThatDoesNotRun) {
  TestPlayer player;
  CubeFake cube;
  cube.running = false;
  player.Start<FixedRow>(uint8_t{0x81u});

  EXPECT_EQ(player.Update(cube, 100u), Error::kWrongState);
}

// Tests StartAt() of 1, Full, the second animation, drawn at the next
// Update().
TEST(PlayerTest, StartsTheAnimationAtAnIndex) {
  DefaultPlayer player;
  CubeFake cube;

  EXPECT_EQ(player.StartAt(1u), utl::Status::Ok());

  ASSERT_EQ(player.Update(cube, 100u), utl::Status::Ok());
  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0xFFu);
}

// Tests StartAt() of 0, Steps, which steps as after Start<Steps>().
TEST(PlayerTest, StartsTheFirstAnimationAtIndexZero) {
  DefaultPlayer player;
  CubeFake cube;
  ASSERT_EQ(player.StartAt(0u), utl::Status::Ok());
  ASSERT_EQ(player.Update(cube, 1000u), utl::Status::Ok());
  cube.waiting = false;

  EXPECT_EQ(player.Update(cube, 1010u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 1u);
}

// Tests StartAt() of the index it plays, after a step: the animation is made
// anew, its steps back at 0.
TEST(PlayerTest, MakesTheAnimationAnewAtAnIndex) {
  DefaultPlayer player;
  CubeFake cube;
  ASSERT_EQ(player.StartAt(0u), utl::Status::Ok());
  ASSERT_EQ(player.Update(cube, 100u), utl::Status::Ok());
  cube.waiting = false;
  ASSERT_EQ(player.Update(cube, 110u), utl::Status::Ok());
  cube.waiting = false;
  ASSERT_EQ(player.StartAt(0u), utl::Status::Ok());

  EXPECT_EQ(player.Update(cube, 115u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0u);
}

/*
 * Tests StartAt() of 2, one past the last of its two animations.
 * - StartAt(2) returns kOutOfRange.
 * - Full, which it played before, still draws.
 */
TEST(PlayerTest, RefusesAnIndexBeyondItsAnimations) {
  DefaultPlayer player;
  CubeFake cube;
  ASSERT_EQ(player.StartAt(1u), utl::Status::Ok());
  ASSERT_EQ(player.Update(cube, 100u), utl::Status::Ok());
  cube.waiting = false;

  EXPECT_EQ(player.StartAt(2u), Error::kOutOfRange);

  ASSERT_EQ(player.Update(cube, 110u), utl::Status::Ok());
  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0xFFu);
}

// Tests the overload for a monostate, which a variant's visit asks for,
// though the Player steps none.
TEST(StepAnimationTest, StepsNothingForNoAnimation) {
  utl::monostate none{};
  internal::StepAnimation const step{};

  step(none);

  SUCCEED();
}

// Tests the overload for a monostate, which a variant's visit asks for,
// though the Player times no step of none.
TEST(StepTimeOfTest, IsNoTimeForNoAnimation) {
  EXPECT_EQ(internal::StepTimeOf{}(utl::monostate{}), 0u);
}

// Tests the overload for a monostate, which Draw() takes before a Start():
// the frame, all lit, stays as it is.
TEST(DrawAnimationTest, DrawsNothingForNoAnimation) {
  Frame frame;
  frame.SetVoxels();

  internal::DrawAnimation{frame}(utl::monostate{});

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0xFFu);
}

// Tests Draw() twice on a frame of its own, after one step: each draws the
// step as it is, and makes none.
TEST(PlayerTest, DrawsTheAnimationOnAFrameWithoutAStep) {
  TestPlayer player;
  player.Start<Steps>();
  CubeFake cube;
  ASSERT_EQ(player.Update(cube, 100u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(player, cube, 110u), utl::Status::Ok());
  Frame frame;

  player.Draw(frame);
  player.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 1u);
}

}  // namespace
}  // namespace ledcube
