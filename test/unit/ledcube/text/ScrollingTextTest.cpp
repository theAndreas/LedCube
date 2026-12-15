// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/text/ScrollingText.h"

#include <Utl.h>
#include <gtest/gtest.h>
#include <stdint.h>
#include <utl/status.h>

#include "Arduino.h"
#include "ledcube/Frame.h"
#include "ledcube/LedCube.h"
#include "ledcube/animation/Player.h"
#include "test/support/fixtures/unit/ledcube/text/ScrollingTextFixture.h"

namespace ledcube {
namespace {

// Tests the text before its first step, when none of its columns has come
// in.
TEST(ScrollingTextTest, ShowsNothingAtTheStart) {
  ScrollingText text{F("A"), kStep};
  Frame frame;
  StepTimes(text, 0u);

  text.Draw(frame);

  EXPECT_EQ(ReadFace(frame), kDark);
}

// Tests the first step, which brings the first column of 'A' in at y = 7.
TEST(ScrollingTextTest, BringsInTheFirstColumnAtTheRight) {
  ScrollingText text{F("A"), kStep};
  Frame frame;
  StepTimes(text, 1u);

  text.Draw(frame);

  EXPECT_EQ(ReadFace(frame), (Face{{0u, 0u, 0u, 0u, 0u, 0u, 0u, kAOuter}}));
}

// Tests 4 steps, after which the 4 lit columns of 'A' lie whole at y = 4 to
// 7, its first leftmost.
TEST(ScrollingTextTest, MovesTheTextLeftAColumnEachStep) {
  ScrollingText text{F("A"), kStep};
  Frame frame;
  StepTimes(text, 4u);

  text.Draw(frame);

  EXPECT_EQ(ReadFace(frame), kAInFull);
}

// Tests "AA" after 6 steps: the dark column after the first 'A' lies at
// y = 6, between the two.
TEST(ScrollingTextTest, LeavesADarkColumnAfterEachGlyph) {
  ScrollingText text{F("AA"), kStep};
  Frame frame;
  StepTimes(text, 6u);

  text.Draw(frame);

  EXPECT_EQ(ReadFace(frame),
            (Face{{0u, 0u, kAOuter, kAInner, kAInner, kAOuter, 0u, kAOuter}}));
}

// Tests 11 steps: "A" is 5 columns with its dark one, so that its last lit
// column is at the left edge.
TEST(ScrollingTextTest, RunsOutAtTheLeft) {
  ScrollingText text{F("A"), kStep};
  Frame frame;
  StepTimes(text, 11u);

  text.Draw(frame);

  EXPECT_EQ(ReadFace(frame), (Face{{kAOuter, 0u, 0u, 0u, 0u, 0u, 0u, 0u}}));
}

// Tests 12 steps, one short of the 13 in which "A", 5 columns, crosses the 8
// of the face.
TEST(ScrollingTextTest, IsNotDoneWhileTheTextRuns) {
  ScrollingText text{F("A"), kStep};

  StepTimes(text, 12u);

  EXPECT_FALSE(text.IsDone());
}

// Tests the 13th step, after which "A", 5 columns, has crossed the 8 of the
// face, and a lit frame is drawn dark.
TEST(ScrollingTextTest, IsDoneOnceTheTextHasLeft) {
  ScrollingText text{F("A"), kStep};
  Frame frame;
  frame.SetVoxels();
  StepTimes(text, 13u);

  text.Draw(frame);

  EXPECT_TRUE(text.IsDone());
  EXPECT_EQ(ReadFace(frame), kDark);
  EXPECT_TRUE(IsDarkBehindTheFace(frame));
}

// Tests 7 steps past the 13 that end it, in which it neither starts again nor
// lights a voxel.
TEST(ScrollingTextTest, StaysDoneAndDarkOnceTheTextHasLeft) {
  ScrollingText text{F("A"), kStep};
  Frame frame;
  StepTimes(text, 20u);

  text.Draw(frame);

  EXPECT_TRUE(text.IsDone());
  EXPECT_EQ(ReadFace(frame), kDark);
}

// Tests an empty text, of no column, which is done once the face's 8 steps
// have passed.
TEST(ScrollingTextTest, IsDoneOnceAnEmptyTextHasCrossedTheFace) {
  ScrollingText text{F(""), kStep};

  StepTimes(text, 8u);

  EXPECT_TRUE(text.IsDone());
}

// Tests the time of a step, which the Player waits, handed back as given.
TEST(ScrollingTextTest, StepsInTheTimeItIsGiven) {
  ScrollingText const text{F("A"), kStep};

  EXPECT_EQ(text.GetMillisecondsPerStep(), kStep);
}

// Tests the a with umlaut, two bytes in UTF-8, drawn whole after 4 steps as
// one glyph.
TEST(ScrollingTextTest, DrawsAnUmlautWrittenInUtf8) {
  ScrollingText text{F("\xC3\xA4"), kStep};
  Frame frame;
  StepTimes(text, 4u);

  text.Draw(frame);

  EXPECT_EQ(ReadFace(frame),
            (Face{{0u, 0u, 0u, 0u, 0x04u, 0x6Au, 0x6Au, 0x1Eu}}));
}

// Tests the euro sign before 'A', which the font has no glyph for and which
// takes no column: 'A' lies as it would alone.
TEST(ScrollingTextTest, SkipsACharacterTheFontHasNoGlyphFor) {
  ScrollingText text{F("\xE2\x82\xAC"
                       "A"),
                     kStep};
  Frame frame;
  StepTimes(text, 4u);

  text.Draw(frame);

  EXPECT_EQ(ReadFace(frame), kAInFull);
}

// Tests a continuation byte alone before 'A', which takes no column: 'A'
// lies as it would alone.
TEST(ScrollingTextTest, SkipsAByteThatIsNoUtf8) {
  ScrollingText text{F("\x80"
                       "A"),
                     kStep};
  Frame frame;
  StepTimes(text, 4u);

  text.Draw(frame);

  EXPECT_EQ(ReadFace(frame), kAInFull);
}

// Tests a lit frame, which Draw() darkens behind the front face too, where
// the text never runs.
TEST(ScrollingTextTest, DarkensTheFrameBehindTheFace) {
  ScrollingText text{F("A"), kStep};
  Frame frame;
  frame.SetVoxels();
  StepTimes(text, 4u);

  text.Draw(frame);

  EXPECT_EQ(ReadFace(frame), kAInFull);
  EXPECT_TRUE(IsDarkBehindTheFace(frame));
}

// Tests a text of the euro sign alone, of no column, drawn on a lit frame
// after 3 steps.
TEST(ScrollingTextTest, ShowsNothingOfATextWithoutAGlyph) {
  ScrollingText text{F("\xE2\x82\xAC"), kStep};
  Frame frame;
  frame.SetVoxels();
  StepTimes(text, 3u);

  text.Draw(frame);

  EXPECT_EQ(ReadFace(frame), kDark);
  EXPECT_TRUE(IsDarkBehindTheFace(frame));
}

/*
 * Tests "AAA", an 'A' at the columns 0, 5 and 10, each with its dark column
 * after it: the first has run out at step 13 and is no longer read at 14.
 */
TEST(ScrollingTextTest, DrawsTheSameOnceItsFirstGlyphHasRunOut) {
  ScrollingText text{F("AAA"), kStep};
  Frame frame;
  StepTimes(text, 14u);

  text.Draw(frame);

  EXPECT_EQ(ReadFace(frame), (Face{{kAInner, kAInner, kAOuter, 0u, kAOuter,
                                    kAInner, kAInner, kAOuter}}));
}

// Tests 0x01 between two 'A': a character without a glyph takes no column,
// and runs out with the glyph before it.
TEST(ScrollingTextTest, PassesACharacterWithoutAGlyphThatHasRunOut) {
  ScrollingText text{F("A\x01"
                       "A"),
                     kStep};
  Frame frame;
  StepTimes(text, 13u);

  text.Draw(frame);

  EXPECT_EQ(ReadFace(frame),
            (Face{{kAOuter, kAInner, kAInner, kAOuter, 0u, 0u, 0u, 0u}}));
}

// Tests an empty text drawn on a lit frame after 3 steps.
TEST(ScrollingTextTest, ShowsNothingOfAnEmptyText) {
  ScrollingText text{F(""), kStep};
  Frame frame;
  frame.SetVoxels();
  StepTimes(text, 3u);

  text.Draw(frame);

  EXPECT_EQ(ReadFace(frame), kDark);
  EXPECT_TRUE(IsDarkBehindTheFace(frame));
}

// Tests the text as a sketch plays it, in a Player on a cube: the Player
// refuses, when compiling, a type that breaks the contract of Animation.h.
TEST_F(ScrollingTextOnTheCubeTest, PlaysInAPlayer) {
  LedCube<11, 13, 10> cube;
  cube.Begin();
  ASSERT_EQ(cube.Start(), utl::Status::Ok());
  Player<ScrollingText> player;
  player.Start<ScrollingText>(F("Hi"), kStep);

  EXPECT_EQ(player.Update(cube, 400u), utl::Status::Ok());

  EXPECT_TRUE(cube.next_frame_ready());
}

// A text of its own that a Playlist can make, as the header's block shows.
class Greeting {
 public:
  Greeting() : text_{F("Hi"), kStep} {}
  void Step() { text_.Step(); }
  void Draw(Frame& frame) const { text_.Draw(frame); }
  [[nodiscard]] bool IsDone() const { return text_.IsDone(); }
  [[nodiscard]] uint16_t GetMillisecondsPerStep() const {
    return text_.GetMillisecondsPerStep();
  }

 private:
  ScrollingText text_;
};

/*
 * Tests a text of the sketch's own, a class that holds a ScrollingText and is
 * made by its default constructor, as a Playlist makes it: started by its
 * index, it plays.
 */
TEST_F(ScrollingTextOnTheCubeTest, PlaysAsATextOfItsOwnByIndex) {
  LedCube<11, 13, 10> cube;
  cube.Begin();
  ASSERT_EQ(cube.Start(), utl::Status::Ok());
  Player<Greeting> player;
  ASSERT_EQ(player.StartAt(0u), utl::Status::Ok());

  EXPECT_EQ(player.Update(cube, 400u), utl::Status::Ok());

  EXPECT_TRUE(cube.next_frame_ready());
}

}  // namespace
}  // namespace ledcube
