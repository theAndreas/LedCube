// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/text/CirclingText.h"

#include <gtest/gtest.h>
#include <stdint.h>
#include <utl/array.h>

#include "Arduino.h"
#include "ledcube/Error.h"
#include "ledcube/Frame.h"
#include "ledcube/LedCube.h"
#include "ledcube/animation/Player.h"

namespace ledcube {
namespace {

// A row of 8 columns, each a byte, bit z for the voxel at z: a glyph's
// column, whose bit 0 is its top pixel, reads turned over, 0x11 of 'A' as
// 0x88.
using Row = utl::array<uint8_t, kLedsPerSide>;

// The columns at `x` along y, from y = 0: the front at x = 0, the back at 7.
Row ReadAlongY(Frame const& frame, uint8_t x) {
  Row row{};
  for (uint8_t y{0u}; y < kLedsPerSide; y++) {
    row[y] = frame.GetVoxelsZFast(x, y);
  }
  return row;
}

// The columns at `y` along x, from x = 0: the left side at y = 0, the right
// at 7.
Row ReadAlongX(Frame const& frame, uint8_t y) {
  Row row{};
  for (uint8_t x{0u}; x < kLedsPerSide; x++) {
    row[x] = frame.GetVoxelsZFast(x, y);
  }
  return row;
}

// Whether every voxel inside the ring of the side faces is dark.
bool IsDarkInside(Frame const& frame) {
  bool dark{true};
  for (uint8_t x{1u}; x < kLastCoordinate; x++) {
    for (uint8_t y{1u}; y < kLastCoordinate; y++) {
      dark = dark && (frame.GetVoxelsZFast(x, y) == 0u);
    }
  }
  return dark;
}

// Whether every voxel of the cube is dark.
bool IsDark(Frame const& frame) {
  bool dark{true};
  for (uint8_t x{0u}; x < kLedsPerSide; x++) {
    for (uint8_t y{0u}; y < kLedsPerSide; y++) {
      dark = dark && (frame.GetVoxelsZFast(x, y) == 0u);
    }
  }
  return dark;
}

// The columns of 'A' turned over: 'A' is 4 columns and its dark one.
constexpr uint8_t kAOuter{0x7Eu};
constexpr uint8_t kAInner{0x88u};

constexpr uint8_t kFront{0u};
constexpr uint8_t kBack{7u};
constexpr uint8_t kLeft{0u};
constexpr uint8_t kRight{7u};
constexpr uint16_t kStep{100u};

// Steps `text` `steps` times, as a Player does once each step's time.
void StepTimes(CirclingText& text, uint8_t steps) {
  for (uint8_t step{0u}; step < steps; step++) {
    text.Step();
  }
}

TEST(CirclingTextTest, ShowsNothingAtTheStart) {
  CirclingText const text{F("A"), kStep};
  Frame frame;
  frame.SetVoxels();

  text.Draw(frame);

  EXPECT_TRUE(IsDark(frame));
}

TEST(CirclingTextTest, BringsInTheFirstColumnAtTheRightOfTheFront) {
  CirclingText text{F("A"), kStep};
  Frame frame;
  StepTimes(text, 1u);

  text.Draw(frame);

  EXPECT_EQ(ReadAlongY(frame, kFront),
            (Row{{0u, 0u, 0u, 0u, 0u, 0u, 0u, kAOuter}}));
}

TEST(CirclingTextTest, RunsAcrossTheFrontToTheLeft) {
  CirclingText text{F("A"), kStep};
  Frame frame;
  StepTimes(text, 4u);

  text.Draw(frame);

  EXPECT_EQ(ReadAlongY(frame, kFront),
            (Row{{0u, 0u, 0u, 0u, kAOuter, kAInner, kAInner, kAOuter}}));
}

// After 10 steps the columns of 'A' lie at the track's 9 to 6: two on the
// left side, two on the front.
TEST(CirclingTextTest, TurnsTheCornerFromTheFrontOntoTheLeft) {
  CirclingText text{F("A"), kStep};
  Frame frame;
  StepTimes(text, 10u);

  text.Draw(frame);

  EXPECT_EQ(ReadAlongY(frame, kFront),
            (Row{{kAInner, kAOuter, 0u, 0u, 0u, 0u, 0u, 0u}}));
  EXPECT_EQ(ReadAlongX(frame, kLeft),
            (Row{{kAInner, kAInner, kAOuter, 0u, 0u, 0u, 0u, 0u}}));
}

TEST(CirclingTextTest, RunsAcrossTheLeftToTheBack) {
  CirclingText text{F("A"), kStep};
  Frame frame;
  StepTimes(text, 12u);

  text.Draw(frame);

  EXPECT_EQ(ReadAlongX(frame, kLeft),
            (Row{{0u, kAOuter, kAInner, kAInner, kAOuter, 0u, 0u, 0u}}));
}

TEST(CirclingTextTest, RunsAcrossTheBackToTheRight) {
  CirclingText text{F("A"), kStep};
  Frame frame;
  StepTimes(text, 19u);

  text.Draw(frame);

  EXPECT_EQ(ReadAlongY(frame, kBack),
            (Row{{0u, kAOuter, kAInner, kAInner, kAOuter, 0u, 0u, 0u}}));
}

TEST(CirclingTextTest, RunsAcrossTheRightToTheFront) {
  CirclingText text{F("A"), kStep};
  Frame frame;
  StepTimes(text, 26u);

  text.Draw(frame);

  EXPECT_EQ(ReadAlongX(frame, kRight),
            (Row{{0u, 0u, 0u, kAOuter, kAInner, kAInner, kAOuter, 0u}}));
}

// The ring is 28 columns: after 31 steps the last lit column of 'A' lies at
// its 27, beside the corner where the text came in.
TEST(CirclingTextTest, LeavesWhereItCameIn) {
  CirclingText text{F("A"), kStep};
  Frame frame;
  StepTimes(text, 31u);

  text.Draw(frame);

  EXPECT_EQ(ReadAlongX(frame, kRight),
            (Row{{0u, kAOuter, 0u, 0u, 0u, 0u, 0u, 0u}}));
  EXPECT_EQ(ReadAlongY(frame, kFront), (Row{{0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u}}));
}

TEST(CirclingTextTest, LeavesTheInsideOfTheRingDark) {
  CirclingText text{F("A"), kStep};
  Frame frame;
  frame.SetVoxels();
  StepTimes(text, 4u);

  text.Draw(frame);

  EXPECT_TRUE(IsDarkInside(frame));
  EXPECT_EQ(ReadAlongX(frame, kLeft), (Row{{0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u}}));
}

// "AAAAAA" is 30 columns, more than the ring: after 30 steps its first 'A'
// leaves beside the corner while its last comes in at the front.
TEST(CirclingTextTest, BringsInTheEndOfALongTextWhileItsStartLeaves) {
  CirclingText text{F("AAAAAA"), kStep};
  Frame frame;
  StepTimes(text, 30u);

  text.Draw(frame);

  EXPECT_EQ(
      ReadAlongX(frame, kRight),
      (Row{{0u, kAInner, kAOuter, 0u, kAOuter, kAInner, kAInner, kAOuter}}));
  EXPECT_EQ(
      ReadAlongY(frame, kFront),
      (Row{{kAInner, kAOuter, 0u, kAOuter, kAInner, kAInner, kAOuter, 0u}}));
}

TEST(CirclingTextTest, IsNotDoneWhileTheTextRuns) {
  CirclingText text{F("A"), kStep};

  StepTimes(text, 32u);

  EXPECT_FALSE(text.IsDone());
}

// "A" goes round in its 5 columns and the ring's 28: 33 steps.
TEST(CirclingTextTest, IsDoneOnceTheTextHasGoneRound) {
  CirclingText text{F("A"), kStep};
  Frame frame;
  frame.SetVoxels();
  StepTimes(text, 33u);

  text.Draw(frame);

  EXPECT_TRUE(text.IsDone());
  EXPECT_TRUE(IsDark(frame));
}

TEST(CirclingTextTest, StaysDoneAndDarkOnceTheTextHasGoneRound) {
  CirclingText text{F("A"), kStep};
  Frame frame;
  StepTimes(text, 40u);

  text.Draw(frame);

  EXPECT_TRUE(text.IsDone());
  EXPECT_TRUE(IsDark(frame));
}

TEST(CirclingTextTest, IsNotDoneWhileAnEmptyTextGoesRound) {
  CirclingText text{F(""), kStep};

  StepTimes(text, 27u);

  EXPECT_FALSE(text.IsDone());
}

TEST(CirclingTextTest, IsDoneOnceAnEmptyTextHasGoneRound) {
  CirclingText text{F(""), kStep};

  StepTimes(text, 28u);

  EXPECT_TRUE(text.IsDone());
}

TEST(CirclingTextTest, StepsInTheTimeItIsGiven) {
  CirclingText const text{F("A"), kStep};

  EXPECT_EQ(text.GetMillisecondsPerStep(), kStep);
}

// A sketch plays it in a Player on a cube: the Player refuses, when
// compiling, a type that breaks the contract of Animation.h.
class CirclingTextOnTheCubeTest : public ::testing::Test {
 protected:
  void TearDown() override { mock_pins = MockPins{}; }
};

TEST_F(CirclingTextOnTheCubeTest, PlaysInAPlayer) {
  LedCube<13, 11, 12> cube;
  cube.Begin();
  ASSERT_EQ(cube.Start(), Error::kNone);
  Player<CirclingText> player;
  player.Start<CirclingText>(F("Hi"), kStep);

  EXPECT_EQ(player.Update(cube, 400u), Error::kNone);

  EXPECT_TRUE(cube.next_frame_ready());
}

}  // namespace
}  // namespace ledcube
