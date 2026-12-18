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
#include "ledcube/animation/Animation.h"
#include "ledcube/picture/Picture.h"
#include "test/support/fakes/CubeFake.h"
#include "test/support/fixtures/unit/ledcube/animation/PlayerFixture.h"

namespace ledcube {
namespace {

/*!
 * Test that an Update() before any Start() is Ok and marks no frame.
 */
TEST(PlayerTest, DrawsNothingBeforeAnAnimationStarts) {
  TestPlayer player;
  CubeFake cube;

  EXPECT_EQ(player.Update(cube, 100u), utl::Status::Ok());

  EXPECT_EQ(cube.frames_marked, 0u);
}

/*!
 * Test that a FixedRow of 0x81, the ends of the row, is drawn and marked at the
 * first Update().
 */
TEST(PlayerTest, DrawsTheAnimationItStarted) {
  TestPlayer player;
  CubeFake cube;
  player.Start<FixedRow>(uint8_t{0x81u});

  EXPECT_EQ(player.Update(cube, 100u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsX(0, 0), 0x81u);
  EXPECT_EQ(cube.frames_marked, 1u);
}

/*!
 * Test that the first Update() after Start() makes no step: it only sets when
 * the steps count from.
 */
TEST(PlayerTest, MakesNoStepOnTheFirstUpdate) {
  TestPlayer player;
  CubeFake cube;
  player.Start<Steps>();

  EXPECT_EQ(player.Update(cube, 1000u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsX(0, 0), 0u);
}

/*!
 * Test that an Update() 9 ms after the first, 1 ms short of a step of 10 ms,
 * makes no step.
 */
TEST(PlayerTest, HoldsAStepUntilItsTimeHasPassed) {
  TestPlayer player;
  CubeFake cube;
  player.Start<Steps>();
  ASSERT_EQ(player.Update(cube, 1000u), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(player, cube, 1009u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsX(0, 0), 0u);
}

/*!
 * Test that an Update() 10 ms after the first, a step of 10 ms exactly, makes
 * the step.
 */
TEST(PlayerTest, StepsOnceItsTimeHasPassed) {
  TestPlayer player;
  CubeFake cube;
  player.Start<Steps>();
  ASSERT_EQ(player.Update(cube, 1000u), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(player, cube, 1010u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsX(0, 0), 1u);
}

/*!
 * Test that an Update() 35 ms after the first, with three steps due, makes one,
 * so that the animation slows rather than jumps.
 */
TEST(PlayerTest, MakesOneStepAnUpdateHoweverLateItComes) {
  TestPlayer player;
  CubeFake cube;
  player.Start<Steps>();
  ASSERT_EQ(player.Update(cube, 1000u), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(player, cube, 1035u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsX(0, 0), 1u);
}

/*!
 * Test that after an Update() with more than one step due the Player drops
 * those it missed and counts the next from the late Update().
 *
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

  EXPECT_EQ(cube.frame.GetVoxelsX(0, 0), 1u);
}

/*!
 * Test that an Update() two steps late exactly, the edge of more than a step,
 * counts the next step from itself.
 *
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

  EXPECT_EQ(cube.frame.GetVoxelsX(0, 0), 1u);
}

/*!
 * Test that after an Update() less than a step late the steps keep their time.
 *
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

  EXPECT_EQ(cube.frame.GetVoxelsX(0, 0), 2u);
}

/*!
 * Test that a step of 10 ms from 6 ms before the clock overflows to 4 ms after
 * is made, counted as a difference.
 */
TEST(PlayerTest, CountsTheTimeAcrossTheOverflowOfTheClock) {
  TestPlayer player;
  CubeFake cube;
  player.Start<Steps>();
  ASSERT_EQ(player.Update(cube, 0xFFFFFFFAu), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(player, cube, 0x00000004u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsX(0, 0), 1u);
}

/*!
 * Test that an animation of 0 ms a step, updated three times at once, steps at
 * each Update() but the first.
 *
 * - The first Update() sets the time.
 * - Each of the other two makes a step.
 */
TEST(PlayerTest, StepsAtEachUpdateWithoutATimeToAStep) {
  TestPlayer player;
  CubeFake cube;
  player.Start<EachUpdate>();
  ASSERT_EQ(player.Update(cube, 100u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(player, cube, 100u), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(player, cube, 100u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsX(0, 0), 2u);
}

/*!
 * Test that an Update() a step after ThreeSteps made its 3 steps and is done
 * makes no step.
 */
TEST(PlayerTest, MakesNoStepOnceTheAnimationIsDone) {
  TestPlayer player;
  CubeFake cube;
  player.Start<ThreeSteps>();
  ASSERT_EQ(player.Update(cube, 0u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(player, cube, 10u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(player, cube, 20u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(player, cube, 30u), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(player, cube, 40u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsX(0, 0), 3u);
}

/*!
 * Test that IsDone() holds right after the step that makes ThreeSteps done, its
 * third.
 */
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

/*!
 * Test that IsDone() does not hold after the second step of ThreeSteps, one
 * short of done.
 */
TEST(PlayerTest, ReportsAnAnimationThatIsNotDone) {
  TestPlayer player;
  CubeFake cube;
  player.Start<ThreeSteps>();
  ASSERT_EQ(player.Update(cube, 0u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(player, cube, 10u), utl::Status::Ok());

  ASSERT_EQ(UpdateShown(player, cube, 20u), utl::Status::Ok());

  EXPECT_FALSE(player.IsDone());
}

/*!
 * Test that a Player never started is done, as it has nothing left to play.
 */
TEST(PlayerTest, ReportsDoneWhileItPlaysNone) {
  TestPlayer const player;

  EXPECT_TRUE(player.IsDone());
}

/*!
 * Test that a Start() while one plays starts the time of the steps anew.
 *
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

  EXPECT_EQ(cube.frame.GetVoxelsX(0, 0), 0u);
}

/*!
 * Test that a Start() of the type it plays, after a step, makes the animation
 * anew, its steps back at 0.
 */
TEST(PlayerTest, MakesTheAnimationAnewOnAStart) {
  TestPlayer player;
  CubeFake cube;
  player.Start<Steps>();
  ASSERT_EQ(player.Update(cube, 100u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(player, cube, 110u), utl::Status::Ok());
  player.Start<Steps>();

  EXPECT_EQ(UpdateShown(player, cube, 115u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsX(0, 0), 0u);
}

/*!
 * Test that a Start() of another animation while one plays shows its row at the
 * next Update().
 */
TEST(PlayerTest, SwitchesToTheAnimationStartedNext) {
  TestPlayer player;
  CubeFake cube;
  player.Start<Steps>();
  ASSERT_EQ(player.Update(cube, 1005u), utl::Status::Ok());
  player.Start<FixedRow>(uint8_t{0xFFu});

  EXPECT_EQ(UpdateShown(player, cube, 1010u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsX(0, 0), 0xFFu);
}

/*!
 * Test that an Update() after Stop() marks no frame beyond the first.
 */
TEST(PlayerTest, DrawsNothingAfterAStop) {
  TestPlayer player;
  CubeFake cube;
  player.Start<FixedRow>(uint8_t{0x81u});
  ASSERT_EQ(player.Update(cube, 100u), utl::Status::Ok());
  player.Stop();

  EXPECT_EQ(UpdateShown(player, cube, 110u), utl::Status::Ok());

  EXPECT_EQ(cube.frames_marked, 1u);
}

/*!
 * Test that a Start() after Stop() draws its animation at the next Update().
 */
TEST(PlayerTest, DrawsAgainOnAStartAfterAStop) {
  TestPlayer player;
  CubeFake cube;
  player.Start<FixedRow>(uint8_t{0x81u});
  ASSERT_EQ(player.Update(cube, 100u), utl::Status::Ok());
  player.Stop();
  player.Start<FixedRow>(uint8_t{0x18u});

  EXPECT_EQ(UpdateShown(player, cube, 110u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsX(0, 0), 0x18u);
}

/*!
 * Test that a Stop() before any Start() leaves the Player playing none: an
 * Update() marks no frame.
 */
TEST(PlayerTest, DrawsNothingOnAStopBeforeAStart) {
  TestPlayer player;
  CubeFake cube;
  player.Stop();

  EXPECT_EQ(player.Update(cube, 100u), utl::Status::Ok());

  EXPECT_EQ(cube.frames_marked, 0u);
}

/*!
 * Test that an Update() on a cube whose frame drawn before waits returns
 * kWrongState, and draws and marks nothing.
 */
TEST(PlayerTest, ReportsAFrameThatWaitsToBeShown) {
  TestPlayer player;
  CubeFake cube;
  cube.waiting = true;
  player.Start<FixedRow>(uint8_t{0x81u});

  EXPECT_EQ(player.Update(cube, 100u), Error::kWrongState);

  EXPECT_EQ(cube.frame.GetVoxelsX(0, 0), 0u);
  EXPECT_EQ(cube.frames_marked, 0u);
}

/*!
 * Test that the animation steps while the frame drawn before waits, so that its
 * time goes on.
 *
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

  EXPECT_EQ(cube.frame.GetVoxelsX(0, 0), 1u);
}

/*!
 * Test that an Update() on a cube that does not run, whose SetNextFrameReady()
 * refuses the frame, returns kWrongState.
 */
TEST(PlayerTest, ReportsACubeThatDoesNotRun) {
  TestPlayer player;
  CubeFake cube;
  cube.running = false;
  player.Start<FixedRow>(uint8_t{0x81u});

  EXPECT_EQ(player.Update(cube, 100u), Error::kWrongState);
}

/*!
 * Test that StartAt() of 1 starts Full, the second animation, drawn at the next
 * Update().
 */
TEST(PlayerTest, StartsTheAnimationAtAnIndex) {
  DefaultPlayer player;
  CubeFake cube;

  EXPECT_EQ(player.StartAt(1u), utl::Status::Ok());

  ASSERT_EQ(player.Update(cube, 100u), utl::Status::Ok());
  EXPECT_EQ(cube.frame.GetVoxelsX(0, 0), 0xFFu);
}

/*!
 * Test that StartAt() of 0 starts Steps, which steps as after Start<Steps>().
 */
TEST(PlayerTest, StartsTheFirstAnimationAtIndexZero) {
  DefaultPlayer player;
  CubeFake cube;
  ASSERT_EQ(player.StartAt(0u), utl::Status::Ok());
  ASSERT_EQ(player.Update(cube, 1000u), utl::Status::Ok());
  cube.waiting = false;

  EXPECT_EQ(player.Update(cube, 1010u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsX(0, 0), 1u);
}

/*!
 * Test that StartAt() of the index it plays, after a step, makes the animation
 * anew, its steps back at 0.
 */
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

  EXPECT_EQ(cube.frame.GetVoxelsX(0, 0), 0u);
}

/*!
 * Test that StartAt() of 2, one past the last of its two animations, is refused
 * and leaves the animation it plays.
 *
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
  EXPECT_EQ(cube.frame.GetVoxelsX(0, 0), 0xFFu);
}

/*!
 * Test that the overload for a monostate, which a variant's visit asks for,
 * though the Player steps none, can be called and does nothing.
 */
TEST(StepAnimationTest, StepsNothingForNoAnimation) {
  utl::monostate none{};
  internal::StepAnimation const step{};

  step(none);

  SUCCEED();
}

/*!
 * Test that the overload for a monostate, which a variant's visit asks for,
 * though the Player times no step of none, gives 0 ms.
 */
TEST(StepTimeOfTest, IsNoTimeForNoAnimation) {
  EXPECT_EQ(internal::StepTimeOf{}(utl::monostate{}), 0u);
}

/*!
 * Test that the overload for a monostate, which Draw() takes before a Start(),
 * leaves the frame, all lit, as it is.
 */
TEST(DrawAnimationTest, DrawsNothingForNoAnimation) {
  Frame frame;
  frame.SetVoxels();

  internal::DrawAnimation{frame}(utl::monostate{});

  EXPECT_EQ(frame.GetVoxelsX(0, 0), 0xFFu);
}

/*!
 * Test that Draw() twice on a frame of its own, after one step, draws the step
 * as it is each time and makes none.
 */
TEST(PlayerTest, DrawsTheAnimationOnAFrameWithoutAStep) {
  TestPlayer player;
  player.Start<Steps>();
  CubeFake cube;
  ASSERT_EQ(player.Update(cube, 100u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(player, cube, 110u), utl::Status::Ok());
  Frame frame;

  player.Draw(frame);
  player.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsX(0, 0), 1u);
}

/*!
 * Test that an animation with a Draw() of a picture is known as one, and one
 * with a Draw() of a frame alone is not, as the compiler checks.
 */
TEST(HasPictureDrawTest, TellsAnAnimationThatDrawsAtLevels) {
  static_assert(internal::HasPictureDraw<Glowing>::kValue,
                "Glowing draws on a picture");
  static_assert(!internal::HasPictureDraw<FixedRow>::kValue,
                "FixedRow draws on a frame alone");
}

/*!
 * Test that on a cube that shows pictures an animation that draws at levels
 * is drawn by its Draw() of a picture: its voxel at kGlow, and not the row its
 * Draw() of a frame lights.
 */
TEST(PlayerTest, DrawsAnAnimationOfLevelsAtItsLevels) {
  PicturePlayer player;
  PictureCubeFake cube;
  player.Start<Glowing>();

  EXPECT_EQ(player.Update(cube, 100u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxel(1, 2, 3), kGlow);
  EXPECT_EQ(cube.frame.GetVoxel(0, 0, 0), 0u);
  EXPECT_EQ(cube.frames_marked, 1u);
}

/*!
 * Test that on a cube that shows pictures an animation of one bit, a FixedRow
 * of 0x81, is laid at the full level, and the voxel lit before it at level 3,
 * which it does not darken, too.
 */
TEST(PlayerTest, LaysAnAnimationOfOneBitAtTheFullLevel) {
  PicturePlayer player;
  PictureCubeFake cube;
  cube.frame.SetVoxel(5, 5, 5, Pen{3u});
  player.Start<FixedRow>(uint8_t{0x81u});

  EXPECT_EQ(player.Update(cube, 100u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxel(0, 0, 0), kMaxLevel);
  EXPECT_EQ(cube.frame.GetVoxel(7, 0, 0), kMaxLevel);
  EXPECT_EQ(cube.frame.GetVoxel(1, 0, 0), 0u);
  EXPECT_EQ(cube.frame.GetVoxel(5, 5, 5), kMaxLevel);
}

/*!
 * Test that on a cube that shows frames an animation that draws at levels is
 * drawn by its Draw() of a frame, the whole row.
 */
TEST(PlayerTest, DrawsAnAnimationOfLevelsOnAFrameInOneBit) {
  PicturePlayer player;
  CubeFake cube;
  player.Start<Glowing>();

  EXPECT_EQ(player.Update(cube, 100u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsX(0, 0), 0xFFu);
}

/*!
 * Test that the overload for a monostate of the drawing on a picture leaves
 * the picture as it is.
 */
TEST(DrawAnimationOnPictureTest, DrawsNothingForNoAnimation) {
  Picture picture;
  picture.SetVoxel(1, 2, 3, Pen{kGlow});

  internal::DrawAnimationOnPicture{picture}(utl::monostate{});

  EXPECT_EQ(picture.GetVoxel(1, 2, 3), kGlow);
}

}  // namespace
}  // namespace ledcube
