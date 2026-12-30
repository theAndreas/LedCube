// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/ShadowLetters.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/ShadowLettersFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that ShadowLetters has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST_F(ShadowLettersTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<ShadowLetters>::value,
                "ShadowLetters is an animation a Player can play");
}

/*!
 * Test that it shows a C from the front at the start, each of its voxels lit by
 * the solid somewhere behind it.
 */
TEST_F(ShadowLettersTest, ShowsACAtFirst) {
  FacePicture const letter{".#######", "########", "##......", "##......",
                           "##......", "##......", "########", ".#######"};

  EXPECT_EQ(ShadowAlong(Axis::kX, SeenAfter<ShadowLetters>(0u)), letter);
}

/*!
 * Test that it shows a U from the front, upright, after the 72 steps of the C.
 */
TEST_F(ShadowLettersTest, ShowsAUNext) {
  FacePicture const letter{"##....##", "##....##", "##....##", "##....##",
                           "##....##", "##....##", "########", ".######."};

  EXPECT_EQ(ShadowAlong(Axis::kX, SeenAfter<ShadowLetters>(72u)), letter);
}

/*!
 * Test that it shows a B from the front, upright, after the 144 steps of the C
 * and the U.
 */
TEST_F(ShadowLettersTest, ShowsABLast) {
  FacePicture const letter{"#######.", "########", "##....##", "#######.",
                           "#######.", "##....##", "########", "#######."};

  EXPECT_EQ(ShadowAlong(Axis::kX, SeenAfter<ShadowLetters>(144u)), letter);
}

/*!
 * Test that the solid that shows the C from the front shows the other letters
 * from its other sides at the same time: the U along y and the B along z.
 */
TEST_F(ShadowLettersTest, ShowsAnotherLetterFromEachSide) {
  Frame const solid{SeenAfter<ShadowLetters>(0u)};
  FacePicture const letter_along_y{"##....##", "##....##", "##....##",
                                   "##....##", "##....##", "##....##",
                                   "########", ".######."};
  FacePicture const letter_along_z{"#######.", "########", "##....##",
                                   "#######.", "#######.", "##....##",
                                   "########", "#######."};

  EXPECT_EQ(ShadowAlong(Axis::kY, solid), letter_along_y);
  EXPECT_EQ(ShadowAlong(Axis::kZ, solid), letter_along_z);
}

/*!
 * Test that a letter stays for 40 steps and gives way to the next then: the
 * solid has turned far enough to show it at step 45, and has yet to reach the
 * next letter at step 68, which stays for 40 steps as well.
 */
TEST_F(ShadowLettersTest, TurnsAfterALetterHasStayed) {
  Frame const letter{SeenAfter<ShadowLetters>(0u)};
  Frame const next{SeenAfter<ShadowLetters>(72u)};

  EXPECT_EQ(CountDiffering(letter, SeenAfter<ShadowLetters>(40u)), 0u);
  EXPECT_NE(CountDiffering(letter, SeenAfter<ShadowLetters>(45u)), 0u);
  EXPECT_NE(CountDiffering(next, SeenAfter<ShadowLetters>(68u)), 0u);
  EXPECT_EQ(CountDiffering(next, SeenAfter<ShadowLetters>(112u)), 0u);
}

/*!
 * Test that the diagonal it turns about stays as it is, halfway through the
 * turn at step 56 as before: the four voxels at 0, 1, 6 and 7 on it.
 */
TEST_F(ShadowLettersTest, TurnsAboutTheDiagonal) {
  Frame const letter{SeenAfter<ShadowLetters>(0u)};
  Frame const turning{SeenAfter<ShadowLetters>(56u)};

  EXPECT_EQ(turning.GetVoxel(0u, 0u, 0u), letter.GetVoxel(0u, 0u, 0u));
  EXPECT_EQ(turning.GetVoxel(1u, 1u, 1u), letter.GetVoxel(1u, 1u, 1u));
  EXPECT_EQ(turning.GetVoxel(6u, 6u, 6u), letter.GetVoxel(6u, 6u, 6u));
  EXPECT_EQ(turning.GetVoxel(7u, 7u, 7u), letter.GetVoxel(7u, 7u, 7u));
}

/*!
 * Test that the C is back after the three letters, 216 steps.
 */
TEST_F(ShadowLettersTest, StartsAnew) {
  EXPECT_EQ(CountDiffering(SeenAfter<ShadowLetters>(0u),
                           SeenAfter<ShadowLetters>(216u)),
            0u);
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST_F(ShadowLettersTest, IsNeverDone) {
  ShadowLetters effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 60 steps in it draws the same on a frame with every voxel lit as
 * on a dark one.
 */
TEST_F(ShadowLettersTest, DarkensWhatTheFrameHeld) {
  ShadowLetters effect;
  StepBy(effect, 60u);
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
TEST_F(ShadowLettersTest, StepsEach50Milliseconds) {
  ShadowLetters const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 50u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(ShadowLettersTest, StepsEachTimeItIsMadeWith) {
  ShadowLetters const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
