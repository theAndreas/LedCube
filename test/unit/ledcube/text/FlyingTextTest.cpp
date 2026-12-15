// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/text/FlyingText.h"

#include <Utl.h>
#include <gtest/gtest.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/status.h>

#include "Arduino.h"
#include "avr/io.h"
#include "ledcube/Frame.h"
#include "ledcube/LedCube.h"
#include "ledcube/animation/Player.h"

namespace ledcube {
namespace {

// A plane across x, as its 8 columns from the left, y = 0 to 7, each a byte,
// bit z for the voxel at z: a glyph's column, whose bit 0 is its top pixel,
// reads turned over, 0x11 of 'A' as 0x88.
using Plane = utl::array<uint8_t, kLedsPerSide>;

Plane ReadPlane(Frame const& frame, uint8_t x) {
  Plane plane{};
  for (uint8_t y{0u}; y < kLedsPerSide; y++) {
    plane[y] = frame.GetVoxelsZFast(x, y);
  }
  return plane;
}

// Whether every voxel but those of the plane at `lit_x` is dark.
bool IsDarkBesides(Frame const& frame, uint8_t lit_x) {
  bool dark{true};
  for (uint8_t x{0u}; x < kLedsPerSide; x++) {
    for (uint8_t y{0u}; y < kLedsPerSide; y++) {
      bool const counted{x != lit_x};
      dark = dark && (!counted || (frame.GetVoxelsZFast(x, y) == 0u));
    }
  }
  return dark;
}

// 'A', 4 columns wide, in the middle of a plane, at y = 2 to 5.
constexpr Plane kA{{0u, 0u, 0x7Eu, 0x88u, 0x88u, 0x7Eu, 0u, 0u}};
// The degree sign, 3 columns wide, at y = 2 to 4.
constexpr Plane kDegree{{0u, 0u, 0x40u, 0xA0u, 0x40u, 0u, 0u, 0u}};
constexpr Plane kDark{{0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u}};

constexpr uint8_t kBack{7u};
constexpr uint8_t kFront{0u};
constexpr uint16_t kStep{50u};

// Steps `text` `steps` times, as a Player does once each step's time.
void StepTimes(FlyingText& text, uint8_t steps) {
  for (uint8_t step{0u}; step < steps; step++) {
    text.Step();
  }
}

TEST(FlyingTextTest, ShowsItsFirstCharacterAtTheBack) {
  FlyingText const text{F("A"), kStep};
  Frame frame;

  text.Draw(frame);

  EXPECT_EQ(ReadPlane(frame, kBack), kA);
  EXPECT_TRUE(IsDarkBesides(frame, kBack));
}

TEST(FlyingTextTest, FliesAPlaneForwardEachStep) {
  FlyingText text{F("A"), kStep};
  Frame frame;
  StepTimes(text, 3u);

  text.Draw(frame);

  EXPECT_EQ(ReadPlane(frame, 4u), kA);
  EXPECT_TRUE(IsDarkBesides(frame, 4u));
}

TEST(FlyingTextTest, ReachesTheFrontAfterSevenSteps) {
  FlyingText text{F("A"), kStep};
  Frame frame;
  StepTimes(text, 7u);

  text.Draw(frame);

  EXPECT_EQ(ReadPlane(frame, kFront), kA);
  EXPECT_TRUE(IsDarkBesides(frame, kFront));
}

// At the front from step 7 for 8 steps, up to step 14.
TEST(FlyingTextTest, HoldsACharacterAtTheFrontForEightSteps) {
  FlyingText text{F("A"), kStep};
  Frame frame;
  StepTimes(text, 14u);

  text.Draw(frame);

  EXPECT_EQ(ReadPlane(frame, kFront), kA);
  EXPECT_FALSE(text.IsDone());
}

TEST(FlyingTextTest, BringsTheNextCharacterAtTheBackAfterTheHold) {
  FlyingText text{F("A\xC2\xB0"), kStep};
  Frame frame;
  StepTimes(text, 15u);

  text.Draw(frame);

  EXPECT_EQ(ReadPlane(frame, kBack), kDegree);
  EXPECT_TRUE(IsDarkBesides(frame, kBack));
}

TEST(FlyingTextTest, FliesTheNextCharacterAsTheFirst) {
  FlyingText text{F("A\xC2\xB0"), kStep};
  Frame frame;
  StepTimes(text, 15u + 7u);

  text.Draw(frame);

  EXPECT_EQ(ReadPlane(frame, kFront), kDegree);
  EXPECT_FALSE(text.IsDone());
}

TEST(FlyingTextTest, IsDoneOnceTheLastCharacterHasHeld) {
  FlyingText text{F("A"), kStep};
  Frame frame;
  frame.SetVoxels();
  StepTimes(text, 15u);

  text.Draw(frame);

  EXPECT_TRUE(text.IsDone());
  EXPECT_EQ(ReadPlane(frame, kFront), kDark);
  EXPECT_TRUE(IsDarkBesides(frame, kFront));
}

TEST(FlyingTextTest, StaysDoneAndDarkOnceTheLastCharacterHasHeld) {
  FlyingText text{F("A"), kStep};
  Frame frame;
  StepTimes(text, 30u);

  text.Draw(frame);

  EXPECT_TRUE(text.IsDone());
  EXPECT_EQ(ReadPlane(frame, kFront), kDark);
  EXPECT_TRUE(IsDarkBesides(frame, kFront));
}

TEST(FlyingTextTest, IsNotDoneWhileACharacterFlies) {
  FlyingText text{F("A"), kStep};

  StepTimes(text, 3u);

  EXPECT_FALSE(text.IsDone());
}

// '!', a column wide, 0x5F, at y = 3.
TEST(FlyingTextTest, CentersANarrowCharacter) {
  FlyingText const text{F("!"), kStep};
  Frame frame;

  text.Draw(frame);

  EXPECT_EQ(ReadPlane(frame, kBack),
            (Plane{{0u, 0u, 0u, 0xFAu, 0u, 0u, 0u, 0u}}));
}

// ',', two columns wide, at y = 3 and 4: three columns to the left, three to
// the right.
TEST(FlyingTextTest, CentersACharacterTwoColumnsWide) {
  FlyingText const text{F(","), kStep};
  Frame frame;

  text.Draw(frame);

  EXPECT_EQ(ReadPlane(frame, kBack),
            (Plane{{0u, 0u, 0u, 0x0Du, 0x0Eu, 0u, 0u, 0u}}));
}

// '#', five columns wide, at y = 1 to 5: a column more to the left than to
// the right, as the middle lies between two columns.
TEST(FlyingTextTest, CentersACharacterFiveColumnsWideAColumnToTheLeft) {
  FlyingText const text{F("#"), kStep};
  Frame frame;

  text.Draw(frame);

  EXPECT_EQ(ReadPlane(frame, kBack),
            (Plane{{0u, 0x28u, 0x7Cu, 0x28u, 0x7Cu, 0x28u, 0u, 0u}}));
}

TEST(FlyingTextTest, DarkensTheFrameBesidesTheCharacter) {
  FlyingText const text{F("A"), kStep};
  Frame frame;
  frame.SetVoxels();

  text.Draw(frame);

  EXPECT_EQ(ReadPlane(frame, kBack), kA);
  EXPECT_TRUE(IsDarkBesides(frame, kBack));
}

TEST(FlyingTextTest, SkipsACharacterTheFontHasNoGlyphForAtTheStart) {
  FlyingText const text{F("\xE2\x82\xAC"
                          "A"),
                        kStep};
  Frame frame;

  text.Draw(frame);

  EXPECT_EQ(ReadPlane(frame, kBack), kA);
}

TEST(FlyingTextTest, SkipsACharacterTheFontHasNoGlyphForInBetween) {
  FlyingText text{F("A\x01\xC2\xB0"), kStep};
  Frame frame;
  StepTimes(text, 15u);

  text.Draw(frame);

  EXPECT_EQ(ReadPlane(frame, kBack), kDegree);
}

TEST(FlyingTextTest, IsDoneAfterTheLastCharacterWithAGlyph) {
  FlyingText text{F("A\xE2\x82\xAC"), kStep};
  Frame frame;
  StepTimes(text, 15u);

  text.Draw(frame);

  EXPECT_TRUE(text.IsDone());
  EXPECT_TRUE(IsDarkBesides(frame, kFront));
  EXPECT_EQ(ReadPlane(frame, kFront), kDark);
}

TEST(FlyingTextTest, SkipsAByteThatIsNoUtf8) {
  FlyingText const text{F("\x80"
                          "A"),
                        kStep};
  Frame frame;

  text.Draw(frame);

  EXPECT_EQ(ReadPlane(frame, kBack), kA);
}

TEST(FlyingTextTest, IsDoneAtOnceForATextWithoutAGlyph) {
  FlyingText const text{F("\xE2\x82\xAC"), kStep};
  Frame frame;
  frame.SetVoxels();

  text.Draw(frame);

  EXPECT_TRUE(text.IsDone());
  EXPECT_TRUE(IsDarkBesides(frame, kFront));
  EXPECT_EQ(ReadPlane(frame, kFront), kDark);
}

TEST(FlyingTextTest, IsDoneAtOnceForAnEmptyText) {
  FlyingText const text{F(""), kStep};

  EXPECT_TRUE(text.IsDone());
}

TEST(FlyingTextTest, StepsInTheTimeItIsGiven) {
  FlyingText const text{F("A"), kStep};

  EXPECT_EQ(text.GetMillisecondsPerStep(), kStep);
}

// A sketch plays it in a Player on a cube: the Player refuses, when
// compiling, a type that breaks the contract of Animation.h.
class FlyingTextOnTheCubeTest : public ::testing::Test {
 protected:
  void TearDown() override {
    mock_pins = MockPins{};
    ResetMockSpi();
  }
};

TEST_F(FlyingTextOnTheCubeTest, PlaysInAPlayer) {
  LedCube<11, 13, 10> cube;
  cube.Begin();
  ASSERT_EQ(cube.Start(), utl::Status::Ok());
  Player<FlyingText> player;
  player.Start<FlyingText>(F("Hi"), kStep);

  EXPECT_EQ(player.Update(cube, 400u), utl::Status::Ok());

  EXPECT_TRUE(cube.next_frame_ready());
}

}  // namespace
}  // namespace ledcube
