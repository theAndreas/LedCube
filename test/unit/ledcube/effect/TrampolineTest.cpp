// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Trampoline.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/TrampolineFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that Trampoline has the members a Player calls, of the types Animation.h
 * names, as the compiler checks.
 */
TEST_F(TrampolineTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Trampoline>::value,
                "Trampoline is an animation a Player can play");
}

/*!
 * Test that the ball rises from the sheet to the ceiling and falls again as it
 * rose, and is pressed down by two layers: its upper layer is 4 at the start, 6
 * after 6 steps, 7 after 12, 6 after 18, 4 after 24 and 2 after 28.
 */
TEST_F(TrampolineTest, ThrowsTheBallUp) {
  EXPECT_EQ(HighestLayerOfTheBall(SeenAfter<Trampoline>(0u)), 4u);
  EXPECT_EQ(HighestLayerOfTheBall(SeenAfter<Trampoline>(6u)), 6u);
  EXPECT_EQ(HighestLayerOfTheBall(SeenAfter<Trampoline>(12u)), 7u);
  EXPECT_EQ(HighestLayerOfTheBall(SeenAfter<Trampoline>(18u)), 6u);
  EXPECT_EQ(HighestLayerOfTheBall(SeenAfter<Trampoline>(24u)), 4u);
  EXPECT_EQ(HighestLayerOfTheBall(SeenAfter<Trampoline>(28u)), 2u);
}

/*!
 * Test that the sheet is flat in layer 2 while the ball flies, on legs of two
 * voxels at the corners.
 */
TEST_F(TrampolineTest, StandsFlatWhileTheBallFlies) {
  Trampoline effect;

  for (uint8_t step{0u}; step < 24u; step++) {
    Frame frame;
    effect.Draw(frame);
    EXPECT_EQ(CountLitInLayer(frame, 2u), 64u) << "step " << int{step};
    EXPECT_EQ(CountLitInLayer(frame, 1u), 4u) << "step " << int{step};
    EXPECT_EQ(GlyphColumnAt(frame, 0u, 0u), 0xE0u) << "step " << int{step};
    EXPECT_EQ(GlyphColumnAt(frame, 7u, 0u), 0xE0u) << "step " << int{step};
    EXPECT_EQ(GlyphColumnAt(frame, 0u, 7u), 0xE0u) << "step " << int{step};
    EXPECT_EQ(GlyphColumnAt(frame, 7u, 7u), 0xE0u) << "step " << int{step};
    effect.Step();
  }
}

/*!
 * Test that the sheet gives way under the ball: after 28 steps its edge of 28
 * voxels stays in layer 2, the 32 next to it are in layer 1 and the 4 in the
 * middle on the floor, with the ball in the layers 1 and 2 on them.
 */
TEST_F(TrampolineTest, GivesWayUnderTheBall) {
  Frame const pressed{SeenAfter<Trampoline>(28u)};

  EXPECT_EQ(CountLitInLayer(pressed, 2u), 28u + 4u);
  EXPECT_EQ(CountLitInLayer(pressed, 1u), 32u + 4u + 4u);
  EXPECT_EQ(CountLitInLayer(pressed, 0u), 4u + 4u);
  EXPECT_EQ(GlyphColumnAt(pressed, 3u, 3u), 0xE0u);
}

/*!
 * Test that the ball of 8 voxels never sinks into the sheet of 64 on its legs
 * of 8, on each step of a jump, and that a jump is over after 32 steps.
 */
TEST_F(TrampolineTest, KeepsTheBallOnTheSheet) {
  Trampoline effect;

  for (uint8_t step{0u}; step < 32u; step++) {
    Frame frame;
    effect.Draw(frame);
    EXPECT_EQ(CountLit(frame), 80u) << "step " << int{step};
    effect.Step();
  }

  Frame again;
  effect.Draw(again);
  EXPECT_EQ(CountDiffering(again, SeenAfter<Trampoline>(0u)), 0u);
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST_F(TrampolineTest, IsNeverDone) {
  Trampoline effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 10 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST_F(TrampolineTest, DarkensWhatTheFrameHeld) {
  Trampoline effect;
  StepBy(effect, 10u);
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
TEST_F(TrampolineTest, StepsEach30Milliseconds) {
  Trampoline const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 30u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(TrampolineTest, StepsEachTimeItIsMadeWith) {
  Trampoline const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube
