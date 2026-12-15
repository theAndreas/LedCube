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

namespace ledcube {
namespace {

// A step each 10 ms, for the animations below but EachUpdate.
constexpr uint16_t kStepTime{10u};

// Draws how many steps it made, as the row at y 0 and z 0; never done.
class Steps {
 public:
  void Step() { ++steps_; }
  void Draw(Frame& frame) const { frame.SetVoxelsXFast(0, 0, steps_); }
  [[nodiscard]] static bool IsDone() { return false; }
  [[nodiscard]] static uint16_t GetMillisecondsPerStep() { return kStepTime; }

 private:
  uint8_t steps_{0u};
};

// As Steps, but done once it made 3.
class ThreeSteps {
 public:
  void Step() { ++steps_; }
  void Draw(Frame& frame) const { frame.SetVoxelsXFast(0, 0, steps_); }
  [[nodiscard]] bool IsDone() const { return steps_ == 3u; }
  [[nodiscard]] static uint16_t GetMillisecondsPerStep() { return kStepTime; }

 private:
  uint8_t steps_{0u};
};

// As Steps, with no time to a step: one at each Update().
class EachUpdate {
 public:
  void Step() { ++steps_; }
  void Draw(Frame& frame) const { frame.SetVoxelsXFast(0, 0, steps_); }
  [[nodiscard]] static bool IsDone() { return false; }
  [[nodiscard]] static uint16_t GetMillisecondsPerStep() { return 0u; }

 private:
  uint8_t steps_{0u};
};

// Draws the row it is made with, at y 0 and z 0, whatever its steps.
class Row {
 public:
  explicit Row(uint8_t voxels) : voxels_{voxels} {}
  void Step() {}
  void Draw(Frame& frame) const { frame.SetVoxelsXFast(0, 0, voxels_); }
  [[nodiscard]] static bool IsDone() { return false; }
  [[nodiscard]] static uint16_t GetMillisecondsPerStep() { return kStepTime; }

 private:
  uint8_t voxels_;
};

using TestPlayer = Player<Steps, ThreeSteps, EachUpdate, Row>;

// Updates `player` at `now` with the frame drawn before shown.
utl::Status UpdateShown(TestPlayer& player, CubeFake& cube, uint32_t now) {
  cube.waiting = false;
  return player.Update(cube, now);
}

TEST(PlayerTest, DrawsNothingBeforeAnAnimationStarts) {
  TestPlayer player;
  CubeFake cube;

  EXPECT_EQ(player.Update(cube, 100u), utl::Status::Ok());

  EXPECT_EQ(cube.frames_marked, 0u);
}

TEST(PlayerTest, DrawsTheAnimationItStarted) {
  TestPlayer player;
  CubeFake cube;
  player.Start<Row>(uint8_t{0x81u});

  EXPECT_EQ(player.Update(cube, 100u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0x81u);
  EXPECT_EQ(cube.frames_marked, 1u);
}

TEST(PlayerTest, MakesNoStepOnTheFirstUpdate) {
  TestPlayer player;
  CubeFake cube;
  player.Start<Steps>();

  EXPECT_EQ(player.Update(cube, 1000u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0u);
}

TEST(PlayerTest, HoldsAStepUntilItsTimeHasPassed) {
  TestPlayer player;
  CubeFake cube;
  player.Start<Steps>();
  ASSERT_EQ(player.Update(cube, 1000u), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(player, cube, 1009u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0u);
}

TEST(PlayerTest, StepsOnceItsTimeHasPassed) {
  TestPlayer player;
  CubeFake cube;
  player.Start<Steps>();
  ASSERT_EQ(player.Update(cube, 1000u), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(player, cube, 1010u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 1u);
}

TEST(PlayerTest, MakesOneStepAnUpdateHoweverLateItComes) {
  TestPlayer player;
  CubeFake cube;
  player.Start<Steps>();
  ASSERT_EQ(player.Update(cube, 1000u), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(player, cube, 1035u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 1u);
}

// With more than one step due, it drops those it missed and counts the next
// from the late Update(), at 1035 ms: due at 1045, not at 1040.
TEST(PlayerTest, CountsTheNextStepFromAnUpdateMoreThanAStepLate) {
  TestPlayer player;
  CubeFake cube;
  player.Start<Steps>();
  ASSERT_EQ(player.Update(cube, 1000u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(player, cube, 1035u), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(player, cube, 1044u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 1u);
}

// At 1020, two steps are due, the one at 1010 and the one at 1020: it makes
// one and counts the next from 1020, due at 1030.
TEST(PlayerTest, CountsTheNextStepFromAnUpdateAtWhichTwoAreDue) {
  TestPlayer player;
  CubeFake cube;
  player.Start<Steps>();
  ASSERT_EQ(player.Update(cube, 1000u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(player, cube, 1020u), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(player, cube, 1029u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 1u);
}

// Less than a step late, it keeps the steps' time: due at 1020, not 1023.
TEST(PlayerTest, KeepsTheTimeOfTheStepsAfterAnUpdateLessThanAStepLate) {
  TestPlayer player;
  CubeFake cube;
  player.Start<Steps>();
  ASSERT_EQ(player.Update(cube, 1000u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(player, cube, 1013u), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(player, cube, 1020u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 2u);
}

TEST(PlayerTest, CountsTheTimeAcrossTheOverflowOfTheClock) {
  TestPlayer player;
  CubeFake cube;
  player.Start<Steps>();
  ASSERT_EQ(player.Update(cube, 0xFFFFFFFAu), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(player, cube, 0x00000004u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 1u);
}

TEST(PlayerTest, StepsAtEachUpdateWithoutATimeToAStep) {
  TestPlayer player;
  CubeFake cube;
  player.Start<EachUpdate>();
  ASSERT_EQ(player.Update(cube, 100u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(player, cube, 100u), utl::Status::Ok());

  EXPECT_EQ(UpdateShown(player, cube, 100u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 2u);
}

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

TEST(PlayerTest, ReportsAnAnimationThatIsNotDone) {
  TestPlayer player;
  CubeFake cube;
  player.Start<ThreeSteps>();
  ASSERT_EQ(player.Update(cube, 0u), utl::Status::Ok());
  ASSERT_EQ(UpdateShown(player, cube, 10u), utl::Status::Ok());

  ASSERT_EQ(UpdateShown(player, cube, 20u), utl::Status::Ok());

  EXPECT_FALSE(player.IsDone());
}

TEST(PlayerTest, ReportsDoneWhileItPlaysNone) {
  TestPlayer const player;

  EXPECT_TRUE(player.IsDone());
}

// The new one's first Update() makes no step, and its next counts from it.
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

TEST(PlayerTest, SwitchesToTheAnimationStartedNext) {
  TestPlayer player;
  CubeFake cube;
  player.Start<Steps>();
  ASSERT_EQ(player.Update(cube, 1005u), utl::Status::Ok());
  player.Start<Row>(uint8_t{0xFFu});

  EXPECT_EQ(UpdateShown(player, cube, 1010u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0xFFu);
}

TEST(PlayerTest, DrawsNothingAfterAStop) {
  TestPlayer player;
  CubeFake cube;
  player.Start<Row>(uint8_t{0x81u});
  ASSERT_EQ(player.Update(cube, 100u), utl::Status::Ok());
  player.Stop();

  EXPECT_EQ(UpdateShown(player, cube, 110u), utl::Status::Ok());

  EXPECT_EQ(cube.frames_marked, 1u);
}

TEST(PlayerTest, DrawsAgainOnAStartAfterAStop) {
  TestPlayer player;
  CubeFake cube;
  player.Start<Row>(uint8_t{0x81u});
  ASSERT_EQ(player.Update(cube, 100u), utl::Status::Ok());
  player.Stop();
  player.Start<Row>(uint8_t{0x18u});

  EXPECT_EQ(UpdateShown(player, cube, 110u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0x18u);
}

TEST(PlayerTest, DrawsNothingOnAStopBeforeAStart) {
  TestPlayer player;
  CubeFake cube;
  player.Stop();

  EXPECT_EQ(player.Update(cube, 100u), utl::Status::Ok());

  EXPECT_EQ(cube.frames_marked, 0u);
}

TEST(PlayerTest, ReportsAFrameThatWaitsToBeShown) {
  TestPlayer player;
  CubeFake cube;
  cube.waiting = true;
  player.Start<Row>(uint8_t{0x81u});

  EXPECT_EQ(player.Update(cube, 100u), Error::kWrongState);

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0u);
  EXPECT_EQ(cube.frames_marked, 0u);
}

TEST(PlayerTest, StepsWhileAFrameWaitsToBeShown) {
  TestPlayer player;
  CubeFake cube;
  player.Start<Steps>();
  ASSERT_EQ(player.Update(cube, 100u), utl::Status::Ok());
  ASSERT_EQ(player.Update(cube, 110u), Error::kWrongState);

  EXPECT_EQ(UpdateShown(player, cube, 115u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 1u);
}

TEST(PlayerTest, ReportsACubeThatDoesNotRun) {
  TestPlayer player;
  CubeFake cube;
  cube.running = false;
  player.Start<Row>(uint8_t{0x81u});

  EXPECT_EQ(player.Update(cube, 100u), Error::kWrongState);
}

// Draws the whole row at y 0 and z 0, as it is made; never done.
class Full {
 public:
  void Step() {}
  void Draw(Frame& frame) const { frame.SetVoxelsXFast(0, 0, voxels_); }
  [[nodiscard]] static bool IsDone() { return false; }
  [[nodiscard]] static uint16_t GetMillisecondsPerStep() { return kStepTime; }

 private:
  uint8_t voxels_{0xFFu};
};

// For StartAt(), which makes each animation by its default constructor.
using DefaultPlayer = Player<Steps, Full>;

TEST(PlayerTest, StartsTheAnimationAtAnIndex) {
  DefaultPlayer player;
  CubeFake cube;

  EXPECT_EQ(player.StartAt(1u), utl::Status::Ok());

  ASSERT_EQ(player.Update(cube, 100u), utl::Status::Ok());
  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0xFFu);
}

TEST(PlayerTest, StartsTheFirstAnimationAtIndexZero) {
  DefaultPlayer player;
  CubeFake cube;
  ASSERT_EQ(player.StartAt(0u), utl::Status::Ok());
  ASSERT_EQ(player.Update(cube, 1000u), utl::Status::Ok());
  cube.waiting = false;

  EXPECT_EQ(player.Update(cube, 1010u), utl::Status::Ok());

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 1u);
}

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

// The visitors take no animation as well, as a variant's visit asks, though
// the Player neither steps nor draws then.
TEST(StepAnimationTest, StepsNothingForNoAnimation) {
  utl::monostate none{};
  internal::StepAnimation const step{};

  step(none);

  SUCCEED();
}

TEST(StepTimeOfTest, IsNoTimeForNoAnimation) {
  EXPECT_EQ(internal::StepTimeOf{}(utl::monostate{}), 0u);
}

TEST(DrawAnimationTest, DrawsNothingForNoAnimation) {
  Frame frame;
  frame.SetVoxels();

  internal::DrawAnimation{frame}(utl::monostate{});

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0xFFu);
}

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
