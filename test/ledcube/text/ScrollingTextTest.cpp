// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/text/ScrollingText.h"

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

// The front face, x = 0, as its 8 columns from the left, y = 0 to 7, each a
// byte, bit z for the voxel at z: a glyph's column, whose bit 0 is its top
// pixel, reads turned over, 0x11 of 'A' as 0x88.
using Face = utl::array<uint8_t, kLedsPerSide>;

Face ReadFace(Frame const& frame) {
  Face face{};
  for (uint8_t y{0u}; y < kLedsPerSide; y++) {
    face[y] = frame.GetVoxelsZFast(0u, y);
  }
  return face;
}

// Whether every voxel behind the front face is dark.
bool IsDarkBehindTheFace(Frame const& frame) {
  bool dark{true};
  for (uint8_t x{1u}; x < kLedsPerSide; x++) {
    for (uint8_t y{0u}; y < kLedsPerSide; y++) {
      dark = dark && (frame.GetVoxelsZFast(x, y) == 0u);
    }
  }
  return dark;
}

// The columns of 'A' turned over, and the face without a voxel lit.
constexpr uint8_t kAOuter{0x7Eu};
constexpr uint8_t kAInner{0x88u};
constexpr Face kDark{{0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u}};
constexpr Face kAInFull{{0u, 0u, 0u, 0u, kAOuter, kAInner, kAInner, kAOuter}};

constexpr uint16_t kStep{100u};

TEST(ScrollingTextTest, ShowsNothingAtTheStart) {
  ScrollingText text{F("A"), kStep};
  Frame frame;
  text.Tick(0u);

  text.Draw(frame);

  EXPECT_EQ(ReadFace(frame), kDark);
}

TEST(ScrollingTextTest, BringsInTheFirstColumnAtTheRight) {
  ScrollingText text{F("A"), kStep};
  Frame frame;
  text.Tick(kStep);

  text.Draw(frame);

  EXPECT_EQ(ReadFace(frame), (Face{{0u, 0u, 0u, 0u, 0u, 0u, 0u, kAOuter}}));
}

TEST(ScrollingTextTest, HoldsAColumnUntilItsStepIsOver) {
  ScrollingText text{F("A"), kStep};
  Frame frame;
  text.Tick(kStep - 1u);

  text.Draw(frame);

  EXPECT_EQ(ReadFace(frame), kDark);
}

TEST(ScrollingTextTest, MovesTheTextLeftAColumnEachStep) {
  ScrollingText text{F("A"), kStep};
  Frame frame;
  text.Tick(4u * kStep);

  text.Draw(frame);

  EXPECT_EQ(ReadFace(frame), kAInFull);
}

TEST(ScrollingTextTest, LeavesADarkColumnAfterEachGlyph) {
  ScrollingText text{F("AA"), kStep};
  Frame frame;
  text.Tick(6u * kStep);

  text.Draw(frame);

  EXPECT_EQ(ReadFace(frame),
            (Face{{0u, 0u, kAOuter, kAInner, kAInner, kAOuter, 0u, kAOuter}}));
}

// "A" is 5 columns with its dark one: after 11 steps its last lit column is
// at the left edge.
TEST(ScrollingTextTest, RunsOutAtTheLeft) {
  ScrollingText text{F("A"), kStep};
  Frame frame;
  text.Tick(11u * kStep);

  text.Draw(frame);

  EXPECT_EQ(ReadFace(frame), (Face{{kAOuter, 0u, 0u, 0u, 0u, 0u, 0u, 0u}}));
}

// "A" runs through in 5 columns and the 8 of the face: 13 steps.
TEST(ScrollingTextTest, StartsAgainOnceTheTextHasLeft) {
  ScrollingText text{F("A"), kStep};
  Frame frame;
  text.Tick((13u + 4u) * kStep);

  text.Draw(frame);

  EXPECT_EQ(ReadFace(frame), kAInFull);
}

TEST(ScrollingTextTest, TakesATimeBeyond16Bits) {
  ScrollingText text{F("A"), 1u};
  Frame frame;
  // 65537 ms of 1 ms each are 5041 rounds of 13 steps and 4 steps more.
  text.Tick(0x00010001u);

  text.Draw(frame);

  EXPECT_EQ(ReadFace(frame), kAInFull);
}

TEST(ScrollingTextTest, DrawsAnUmlautWrittenInUtf8) {
  ScrollingText text{F("\xC3\xA4"), kStep};
  Frame frame;
  text.Tick(4u * kStep);

  text.Draw(frame);

  EXPECT_EQ(ReadFace(frame),
            (Face{{0u, 0u, 0u, 0u, 0x04u, 0x6Au, 0x6Au, 0x1Eu}}));
}

TEST(ScrollingTextTest, SkipsACharacterTheFontHasNoGlyphFor) {
  ScrollingText text{F("\xE2\x82\xAC"
                       "A"),
                     kStep};
  Frame frame;
  text.Tick(4u * kStep);

  text.Draw(frame);

  EXPECT_EQ(ReadFace(frame), kAInFull);
}

TEST(ScrollingTextTest, SkipsAByteThatIsNoUtf8) {
  ScrollingText text{F("\x80"
                       "A"),
                     kStep};
  Frame frame;
  text.Tick(4u * kStep);

  text.Draw(frame);

  EXPECT_EQ(ReadFace(frame), kAInFull);
}

TEST(ScrollingTextTest, DarkensTheFrameBehindTheFace) {
  ScrollingText text{F("A"), kStep};
  Frame frame;
  frame.SetVoxels();
  text.Tick(4u * kStep);

  text.Draw(frame);

  EXPECT_EQ(ReadFace(frame), kAInFull);
  EXPECT_TRUE(IsDarkBehindTheFace(frame));
}

TEST(ScrollingTextTest, ShowsNothingOfATextWithoutAGlyph) {
  ScrollingText text{F("\xE2\x82\xAC"), kStep};
  Frame frame;
  frame.SetVoxels();
  text.Tick(3u * kStep);

  text.Draw(frame);

  EXPECT_EQ(ReadFace(frame), kDark);
  EXPECT_TRUE(IsDarkBehindTheFace(frame));
}

// "AAA": an 'A' at the columns 0, 5 and 10, each with its dark column after
// it. The first has run out at step 13 and is no longer read.
TEST(ScrollingTextTest, DrawsTheSameOnceItsFirstGlyphHasRunOut) {
  ScrollingText text{F("AAA"), kStep};
  Frame frame;
  text.Tick(10u * kStep);
  text.Tick(14u * kStep);

  text.Draw(frame);

  EXPECT_EQ(ReadFace(frame), (Face{{kAInner, kAInner, kAOuter, 0u, kAOuter,
                                    kAInner, kAInner, kAOuter}}));
}

// A character without a glyph takes no column, and runs out with the glyph
// before it.
TEST(ScrollingTextTest, PassesACharacterWithoutAGlyphThatHasRunOut) {
  ScrollingText text{F("A\x01"
                       "A"),
                     kStep};
  Frame frame;
  text.Tick(13u * kStep);

  text.Draw(frame);

  EXPECT_EQ(ReadFace(frame),
            (Face{{kAOuter, kAInner, kAInner, kAOuter, 0u, 0u, 0u, 0u}}));
}

TEST(ScrollingTextTest, DrawsFromTheStartAgainWhenTheTimeGoesBack) {
  ScrollingText text{F("AAA"), kStep};
  Frame frame;
  text.Tick(14u * kStep);
  text.Tick(6u * kStep);

  text.Draw(frame);

  EXPECT_EQ(ReadFace(frame),
            (Face{{0u, 0u, kAOuter, kAInner, kAInner, kAOuter, 0u, kAOuter}}));
}

TEST(ScrollingTextTest, StartsAgainAsItIsTickedThroughTheText) {
  ScrollingText text{F("A"), kStep};
  Frame frame;
  text.Tick(4u * kStep);
  text.Tick(11u * kStep);
  text.Tick((13u + 4u) * kStep);

  text.Draw(frame);

  EXPECT_EQ(ReadFace(frame), kAInFull);
}

TEST(ScrollingTextTest, ShowsNothingOfAnEmptyText) {
  ScrollingText text{F(""), kStep};
  Frame frame;
  frame.SetVoxels();
  text.Tick(3u * kStep);

  text.Draw(frame);

  EXPECT_EQ(ReadFace(frame), kDark);
  EXPECT_TRUE(IsDarkBehindTheFace(frame));
}

// A sketch plays it in a Player on a cube: the Player refuses, when
// compiling, a type that breaks the contract of Animation.h.
class ScrollingTextOnTheCubeTest : public ::testing::Test {
 protected:
  void TearDown() override { mock_pins = MockPins{}; }
};

TEST_F(ScrollingTextOnTheCubeTest, PlaysInAPlayer) {
  LedCube<13, 11, 12> cube;
  cube.Begin();
  ASSERT_EQ(cube.Start(), Error::kNone);
  Player<ScrollingText> player;
  player.Start<ScrollingText>(F("Hi"), kStep);

  EXPECT_EQ(player.Update(cube, 400u), Error::kNone);

  EXPECT_TRUE(cube.next_frame_ready());
}

// A text of its own that a Playlist can make, as the header's block shows.
class Greeting {
 public:
  Greeting() : text_{F("Hi"), kStep} {}
  void Tick(uint32_t elapsed) { text_.Tick(elapsed); }
  void Draw(Frame& frame) const { text_.Draw(frame); }

 private:
  ScrollingText text_;
};

TEST_F(ScrollingTextOnTheCubeTest, PlaysAsATextOfItsOwnByIndex) {
  LedCube<13, 11, 12> cube;
  cube.Begin();
  ASSERT_EQ(cube.Start(), Error::kNone);
  Player<Greeting> player;
  ASSERT_EQ(player.StartAt(0u), Error::kNone);

  EXPECT_EQ(player.Update(cube, 400u), Error::kNone);

  EXPECT_TRUE(cube.next_frame_ready());
}

}  // namespace
}  // namespace ledcube
