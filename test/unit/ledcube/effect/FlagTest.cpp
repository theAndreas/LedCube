// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Flag.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/FlagFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that Flag has the members a Player calls, of the types Animation.h
 * names, as the compiler checks.
 */
TEST_F(FlagTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Flag>::value,
                "Flag is an animation a Player can play");
}

/*!
 * Test that on each step of a round it has a pole as high as the cube, and a
 * cloth of 4 layers from the pole to the other side, one voxel thick.
 */
TEST_F(FlagTest, HangsOnItsPole) {
  Flag effect;

  for (uint16_t step{0u}; step < 256u; step++) {
    Frame frame;
    effect.Draw(frame);
    EXPECT_EQ(GlyphColumnAt(frame, 0u, 3u), 0xFFu) << "step " << step;
    EXPECT_EQ(CountLitAtX(frame, 0u), 8u) << "step " << step;
    for (uint8_t x{1u}; x < kLedsPerSide; x++) {
      EXPECT_EQ(CountLitAtX(frame, x), 4u) << "step " << step;
      EXPECT_EQ(ColumnsLitWhole(frame, x), 1u) << "step " << step;
    }
    effect.Step();
  }
}

/*!
 * Test that its free end swings wide and its other end hardly: over a round the
 * end at x 7 is seen at 5 places at least, that at x 1 at 2 at most.
 */
TEST_F(FlagTest, SwingsTheWiderTheFurtherFromThePole) {
  Flag effect;
  Frame seen;

  for (uint16_t step{0u}; step < 256u; step++) {
    Frame frame;
    effect.Draw(frame);
    AddLit(seen, frame);
    effect.Step();
  }

  EXPECT_LE(ColumnsLitWhole(seen, 1u), 2u);
  EXPECT_GE(ColumnsLitWhole(seen, 7u), 5u);
}

/*!
 * Test that the cloth bends to both sides, and its waves run away from the
 * pole: a crest, where the cloth swings furthest to y 7, is at x 4 after 17
 * steps, with the end at x 7 on the other side, and at x 7 after 39.
 */
TEST_F(FlagTest, RunsItsWavesAwayFromThePole) {
  Frame const earlier{SeenAfter<Flag>(17u)};
  Frame const later{SeenAfter<Flag>(39u)};

  EXPECT_EQ(GlyphColumnAt(earlier, 4u, 5u), 0x0Fu);
  EXPECT_EQ(GlyphColumnAt(earlier, 7u, 2u), 0x0Fu);
  EXPECT_EQ(GlyphColumnAt(later, 4u, 2u), 0x0Fu);
  EXPECT_EQ(GlyphColumnAt(later, 7u, 6u), 0x0Fu);
}

/*!
 * Test that the waves run on: the picture has changed after 10 steps, and is
 * that of the start after 256.
 */
TEST_F(FlagTest, RunsWavesAlongTheCloth) {
  Frame const start{SeenAfter<Flag>(0u)};

  EXPECT_NE(CountDiffering(start, SeenAfter<Flag>(10u)), 0u);
  EXPECT_EQ(CountDiffering(start, SeenAfter<Flag>(256u)), 0u);
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST_F(FlagTest, IsNeverDone) {
  Flag effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 20 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST_F(FlagTest, DarkensWhatTheFrameHeld) {
  Flag effect;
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
 * Test that a step takes 30 ms where it is made with no time of its own.
 */
TEST_F(FlagTest, StepsEach30Milliseconds) {
  Flag const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 30u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(FlagTest, StepsEachTimeItIsMadeWith) {
  Flag const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
